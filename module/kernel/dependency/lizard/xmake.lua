target('dependency.lizard', function()
	set_group('source/dependency')
	set_kind('static')
	add_headerfiles(
		'origin/lib/lizard_compress.h',
		'origin/lib/lizard_decompress.h',
		'origin/lib/lizard_common.h',
		'origin/lib/lizard_frame.h',
		{ install = false }
	)
	add_files(
		'origin/lib/lizard_compress.c',
		'origin/lib/lizard_decompress.c',
		'origin/lib/lizard_frame.c',
		'origin/lib/entropy/entropy_common.c',
		'origin/lib/entropy/fse_compress.c',
		'origin/lib/entropy/fse_decompress.c',
		'origin/lib/entropy/huf_compress.c',
		'origin/lib/entropy/huf_decompress.c',
		'origin/lib/entropy/hist.c',
		'origin/lib/xxhash/xxhash.c',
		{}
	)
	add_includedirs(
		'origin/lib',
		'origin/lib/entropy',
		'origin/lib/xxhash',
		{ public = true }
	)
	add_defines(
		{ public = true }
	)
	add_defines(
		'XXH_NAMESPACE=Lizard_',
		{ public = false }
	)
	add_deps(
		{}
	)
	on_load(function(target)
		import('common.xmake.utility')
		utility.apply_compiler_option_basic(target)
		utility.apply_compiler_option_warning_disable(target)
		return
	end)
end)
