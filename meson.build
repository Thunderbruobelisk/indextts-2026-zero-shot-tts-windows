project('indextts_2026', 'c', version : '2.5.0', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('m'), dependency('threads')]

executable('indextts_2026', 'bin/main.c', 'src/input.c', dependencies : deps, install : true)
