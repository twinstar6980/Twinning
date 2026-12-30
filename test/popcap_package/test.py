"""Black-box tests for the PopCap Package methods. Only synthetic data is used."""

import json
import random
import re
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

here = Path(__file__).resolve().parent
timestamp = 0x01C8000000000001
ps3 = [
	('files/stored.bin', b'\x78\x9cRAW', False),
	('files/packed.txt', b'example\n' * 32, True),
	('empty', b'', False),
]
xbox = [
	('notice.txt', b'hello', False),
	('tiles/GRID.PTX', b'not a texture', False),
]


def flat(entries, is_ps3):
	"""Construct an independent directory, followed by length-prefixed padding."""
	result = bytearray(struct.pack('<II', 0xBAC04AC0, 0))
	payloads = []
	for index, (name, data, compress) in enumerate(entries):
		path = name.replace('/', '\\').encode()
		stored = zlib.compress(data, 0) if compress else data
		result += bytes([0, len(path)]) + path + struct.pack('<I', len(stored))
		if is_ps3:
			result += struct.pack('<I', len(data) if compress else 0)
		result += struct.pack('<Q', timestamp + index)
		payloads.append((stored, 4096 if not is_ps3 and name.lower().endswith('.ptx') else 8))
	result.append(0x80)
	for data, boundary in payloads:
		padding = boundary - (len(result) + 2) % boundary
		result += struct.pack('<H', padding) + bytes(padding) + data
	return bytes(result)


def stored_block(data, first):
	# LZX type 3, no x86 translation. The first block has an extra flag bit.
	header = (3 << 24 | len(data)) << (4 if first else 5)
	return struct.pack('<HHIII', header >> 16, header & 65535, 1, 1, 1) + data


def xctd(data):
	header = struct.pack('>5I', 0x0FF512ED, 0x01000000, 0x12345678, 0xA0400062, len(data))
	if len(data) <= 32768:
		frames = [stored_block(data, True)]
	else:
		# The odd final block in frame 1 has no physical alignment byte.
		assert len(data) <= 65536
		frames = [stored_block(data[:1], True) + b'\0' + stored_block(data[1:32768], False), stored_block(data[32768:], False)]
	return header + b''.join(struct.pack('>H', len(frame)) + frame for frame in frames)


def run(home, work):
	def invoke(method, path, ok=True, **arguments):
		command = [home / 'shell', home / 'kernel', home / 'script/main.js', home,
			path, '-method', 'popcap.package.' + method, '-argument', json.dumps(arguments)]
		result = subprocess.run(command, capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=30)
		# Shell can return zero even when Script reports a failed command.
		assert result.returncode == 0 and result.stdout.splitlines()[-1] == ('s' if ok else 'f'), result.stdout + result.stderr

	def unpack(path, **options):
		bundle = path.with_suffix('.pak.bundle')
		invoke('unpack', path, **options)
		text = (bundle / 'definition.json').read_text(encoding='utf-8')
		return bundle, json.loads(re.sub(r',\s*([}\]])', r'\1', text))

	for name, data, entries, platform in [
		('ps3', flat(ps3, True), ps3, 'ps3'),
		('xbox_flat', flat(xbox, False), xbox, 'xbox_360'),
		('xbox_360', xctd(flat(xbox, False)), xbox, 'xbox_360'),
		('xbox_empty', flat([], False), [], 'xbox_360'),
	]:
		path = work / (name + '.pak')
		if name in ('ps3', 'xbox_360'):
			assert (here / path.name).read_bytes() == data
		path.write_bytes(data)
		bundle, definition = unpack(path, version_platform=platform)
		assert len(definition['resource']) == len(entries)
		for index, (file, content, compress) in enumerate(entries):
			entry = definition['resource'][index]
			assert entry['path'] == file and entry['time'] == timestamp + index
			assert (bundle / 'resource' / file).read_bytes() == content
			if platform == 'ps3':
				assert entry['compress'] == compress
		if platform == 'xbox_360':
			assert definition['xctd'] == ({'header_word': 0x12345678, 'config_high': 0xA0} if name == 'xbox_360' else None)
		# A changed resource should update the payload but keep its metadata.
		if name in ('ps3', 'xbox_360'):
			edited = bundle / 'resource' / entries[1][0]
			edited.write_bytes(edited.read_bytes() + b'changed')
		output = work / (name + '.new.pak')
		invoke('pack', bundle, version_platform=platform, data_file=output.as_posix(), buffer_size='1.0m')
		if name in ('xbox_empty', 'xbox_flat'):
			assert output.read_bytes() == data
		rebuilt, metadata = unpack(output, version_platform=platform)
		assert definition == metadata
		for file, _, _ in entries:
			assert (rebuilt / 'resource' / file).read_bytes() == (bundle / 'resource' / file).read_bytes()

	odd = work / 'odd.pak'
	odd.write_bytes(xctd(flat([('odd.bin', b'a' * 41000, False)], False)))
	bundle, _ = unpack(odd, version_platform='xbox_360')
	assert (bundle / 'resource/odd.bin').read_bytes() == b'a' * 41000

	# Exercise stored and compressed groups, a group crossing an entry,
	# generic calls without a platform, and zero-length files.
	folder = work / 'source'
	folder.mkdir()
	files = {'empty': b'', 'test.PTX': random.Random(1).randbytes(300000) + bytes(350000)}
	for file, content in files.items():
		(folder / file).write_bytes(content)
	for platform in ('generic', 'ps3', 'xbox_360'):
		for compress in (False, True):
			path = work / f'{platform}-{compress}.pak'
			options = {'version_compress_resource_data': compress}
			if platform != 'generic':
				options['version_platform'] = platform
			invoke('pack_automatic', folder, data_file=path.as_posix(), **options)
			if platform == 'xbox_360' and compress:
				data = path.read_bytes()
				assert data[:4] == bytes.fromhex('0ff512ed') and len(data) < len(files['test.PTX'])
				assert data[131072:131074] == b'\0\0'
			bundle, metadata = unpack(path, **options)
			for file, content in files.items():
				assert (bundle / 'resource' / file).read_bytes() == content
			if platform == 'ps3':
				assert {v['path']: v['compress'] for v in metadata['resource']} == {'empty': False, 'test.PTX': compress}

	# Only bit 7 terminates the directory on consoles.
	flagged = work / 'flags.pak'
	data = flat([('file', b'ok', False)], False)
	flagged.write_bytes(data[:8] + b'\x01' + data[9:26] + b'\xff' + data[27:])
	bundle, _ = unpack(flagged, version_platform='xbox_360')
	assert (bundle / 'resource/file').read_bytes() == b'ok'

	wrapped = xctd(flat(xbox, False))
	for name, platform, data in [
		('short', 'ps3', flat(ps3, True)[:-1]),
		('padding', 'xbox_360', flat(xbox, False)[:4095] + b'!' + flat(xbox, False)[4096:]),
		('frame', 'xbox_360', wrapped[:-1]),
		('directory', 'xbox_360', wrapped[:16] + b'\xff' * 4 + wrapped[20:]),
	]:
		path = work / (name + '.pak')
		path.write_bytes(data)
		invoke('unpack', path, ok=False, version_platform=platform)


if __name__ == '__main__':
	if len(sys.argv) != 2:
		sys.exit('Usage: python3 test/popcap_package/test.py <Twinning home>')
	with tempfile.TemporaryDirectory() as directory:
		run(Path(sys.argv[1]).resolve(), Path(directory).resolve())
	print('PopCap Package checks passed.')
