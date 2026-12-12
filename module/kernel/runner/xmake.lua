target('runner', function()
	set_group('source')
	set_kind('binary')
	add_headerfiles(
		'**.hpp',
		{ install = false }
	)
	add_files(
		'**.cpp',
		manifest.root .. '/../shell/shell/**.cppm',
		manifest.root .. '/../../common/cpp/std.cppm',
		{}
	)
	add_includedirs(
		manifest.root .. '',
		manifest.root .. '/../shell',
		{}
	)
	add_defines(
		{ public = true }
	)
	add_deps(
		'kernel',
		{}
	)
	if list_contain(manifest.runtime, 'web') then
		add_ldflags(
			'-sMAIN_MODULE=1',
			'-sALLOW_MEMORY_GROWTH=1',
			'-sGROWABLE_ARRAYBUFFERS=2',
			'-sSTACK_SIZE=32MB',
			'-sINITIAL_MEMORY=64MB',
			'-sMAXIMUM_MEMORY=4096MB',
			'-sFORCE_FILESYSTEM=1',
			'-sWASMFS=1',
			'--emrun',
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
