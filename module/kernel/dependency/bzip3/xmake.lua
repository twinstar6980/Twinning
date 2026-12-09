target('dependency.bzip3', function()
	set_group('source/dependency')
	set_kind('static')
	add_headerfiles(
		'origin/include/libbz3.h',
		{ install = false }
	)
	add_files(
		'origin/src/libbz3.c',
		{}
	)
	add_includedirs(
		'origin/include',
		{ public = true }
	)
	add_defines(
		{ public = true }
	)
	add_defines(
		'VERSION="1.5.5"',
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
