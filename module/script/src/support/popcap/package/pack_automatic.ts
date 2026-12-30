namespace Twinning.Script.Support.Popcap.Package.PackAutomatic {

	// #region utility

	export function pack(
		resource_directory: StoragePath,
		version_number: KernelX.Tool.Popcap.Package.VersionNumber,
		version_compress_resource_data: boolean,
		version_platform: KernelX.Tool.Popcap.Package.VersionPlatform = 'generic',
	): [Kernel.Binary, Kernel.Size] {
		let version_c = KernelX.Tool.Popcap.Package.make_version({number: version_number, compress_resource_data: version_compress_resource_data, platform: version_platform});
		let resource_list = StorageHelper.list_directory(resource_directory, null, true, false, true, false);
		let definition_js: Kernel.Tool.Popcap.Package.Definition.JS_N.Package = {
			resource: [],
		};
		let has_original_size = version_c.value.compress_resource_data;
		let data_size_bound = 9n; // magic, version, end marker
		for (let resource of resource_list) {
			let path = resource.emit_windows();
			let size = StorageHelper.size_file(resource_directory.push(resource));
			let entry: Kernel.Tool.Popcap.Package.Definition.JS_N.Resource = {path: resource.emit(), time: 0n};
			if (version_platform === 'ps3') {
				entry.compress = version_compress_resource_data && size !== 0n;
			}
			definition_js.resource.push(entry);
			data_size_bound += 14n + BigInt(path.length) * 4n + size;
			if (version_platform !== 'generic') {
				data_size_bound += 2n + (version_platform === 'xbox_360' && /\.ptx$/i.test(path) ? 4096n : 8n);
			}
			if (has_original_size) {
				// Original size field and a conservative deflate bound for incompressible input.
				data_size_bound += 4n + (size >> 3n) + (size >> 6n) + 32n;
			}
		}
		if (version_platform === 'xbox_360') {
			definition_js.xctd = version_compress_resource_data ? {header_word: 0n, config_high: 0n} : null;
			if (definition_js.xctd !== null) {
				// Each 128 KiB group needs a length and a stored-group marker.
				data_size_bound += 16n + 6n * (1n + (data_size_bound + 15n) / (131072n - 6n));
			}
		}
		Console.information(los('support.popcap.package.pack_automatic:start'), [
			los('support.popcap.package.pack_automatic:total', resource_list.length),
		]);
		let data = Kernel.Binary.build(Kernel.Size.value(data_size_bound));
		let stream = Kernel.BinaryStreamView.build(data.view());
		let definition = Kernel.Tool.Popcap.Package.Definition.Package.json(Kernel.Notation.Json.Value.value(definition_js), version_c);
		Kernel.Tool.Popcap.Package.Pack.process(stream, definition, Kernel.Path.value(resource_directory.emit()), version_c);
		Console.success(los('support.popcap.package.pack_automatic:finish'), [
		]);
		return [data, stream.position()];
	}

	// #endregion

}
