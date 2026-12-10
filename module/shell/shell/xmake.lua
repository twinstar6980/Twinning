target('shell', function()
	set_group('source')
	set_kind('binary')
	add_headerfiles(
		'**.hpp',
		{ install = false }
	)
	add_files(
		'**.cpp',
		'**.cppm',
		manifest.root .. '/../../common/cpp/std.cppm',
		{}
	)
	add_includedirs(
		manifest.root .. '',
		{}
	)
	add_defines(
		{ public = true }
	)
	add_deps(
		{}
	)
	if list_contain(manifest.runtime, 'web') then
		add_ldflags(
			'-sMAIN_MODULE=1',
			'-sFORCE_FILESYSTEM=1',
			'-sALLOW_MEMORY_GROWTH=1',
			'-sINITIAL_MEMORY=128MB',
			'-sMAXIMUM_MEMORY=512MB',
			'-sSTACK_SIZE=32MB',
			-- '-sPTHREAD_POOL_SIZE=4',
			-- '-pthread',
			-- '-sWASMFS',
			-- '--emrun',
			{ private = true }
		)
	end
	on_load(function(target)
		import('common.xmake.utility')
		utility.apply_condition_definition_basic(target)
		utility.apply_compiler_option_basic(target)
		utility.apply_compiler_option_warning_regular(target)
		return
	end)
	set_runargs(
		manifest.root .. '/../../.local/test/kernel',
		manifest.root .. '/../../.local/test/script/main.js',
		manifest.root .. '/../../.local/test',
		{ private = true }
	)
end)
