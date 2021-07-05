project('libstdhmm', 'c', version : '0.1-dev',
	default_options : ['c_std=c99'])

cc = meson.get_compiler('c')
libm = cc.find_library('m', required : true)

inc = include_directories('src')
src = ['src/model.c',
       'src/ptr.c',
       'src/decoding.c']
libstdhmm = library('stdhmm', src, dependencies : libm)

subdir('tests')
