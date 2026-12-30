project('mcp_inspector_2026', 'c', version : '2.21.0', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('threads'), dependency('dl')]

executable('mcp_inspector_2026', 'bin/main.c', 'src/options.c', dependencies : deps, install : true)
