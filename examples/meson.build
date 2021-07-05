project('demo', 'c',
	default_options : ['c_std=c99'])

cc = meson.get_compiler('c')
libstdhmm = dependency('stdhmm')

executable('demo',
	   'demo.c',
	   dependencies : libstdhmm)
