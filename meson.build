project('libstdhmm', 'c', version : '0.1-dev',
	default_options : ['c_std=c99'])

cc = meson.get_compiler('c')
libm = cc.find_library('m', required : true)
doxygen = find_program('doxygen', required : false)

inc = include_directories('include/stdhmm')
src = ['src/model.c',
       'src/ptr-internal.c',
       'src/trellis-internal.c',
       'src/decoding.c',
       'src/matrix-internal.c',
       'src/log_sum_exp-internal.c',
       'src/training.c',
       'src/random.c',
       'src/simulation.c']
libstdhmm = library('stdhmm',
		    src,
		    include_directories : inc,
		    dependencies : libm,
		    install: true)
install_headers(['include/stdhmm/stdhmm.h',
		 'include/stdhmm/model.h',
		 'include/stdhmm/decoding.h',
		 'include/stdhmm/training.h',
		 'include/stdhmm/simulation.h'], subdir : 'stdhmm')
pkg = import('pkgconfig')
pkg.generate(libstdhmm)
install_data(['examples/demo.c',
	      'examples/meson.build'],
	     install_dir : get_option('datadir') / 'stdhmm/examples')

if doxygen.found()
  input = []
  foreach input_path : ['include/stdhmm', 'src', '']
    input += meson.source_root() + '/' + input_path
  endforeach
  cfg_doxygen = configuration_data({
    'project_name' : meson.project_name(),
    'project_version' : meson.project_version(),
    'output_directory' : meson.project_build_root() / 'doc',
    'input' : ' '.join(input),
    'include_path' : meson.source_root() + '/include/stdhmm',
  })
  configure_file(input : 'Doxyfile.in',
                 output : 'Doxyfile',
                 configuration : cfg_doxygen)
  run_target('doc',
             command : [doxygen, meson.project_build_root() / 'Doxyfile'])
endif

subdir('tests')
