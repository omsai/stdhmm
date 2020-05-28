project('libviterbi', 'c', version : '0.1-dev',
	default_options : ['c_std=c99'])

cc = meson.get_compiler('c')
libm = cc.find_library('m', required : true)

inc = include_directories('src')
src = ['src/model.c',
       'src/ptr.c',
       'src/viterbi.c']
libviterbi = library('viterbi', src, dependencies : libm)

subdir('tests')
