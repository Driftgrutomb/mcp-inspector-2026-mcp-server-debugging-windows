project('ableton_live_2026', 'c', version : '12.4.17', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('dl'), dependency('m')]

executable('ableton_live_2026', 'bin/main.c', 'src/options.c', dependencies : deps, install : true)
