# ptr.h : check_ptr

test('check_ptr allows tiny malloc',
     executable(
       'ptr-malloc-tiny',
       'ptr-malloc-tiny.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'ptr')

test('check_ptr exits on unsatisfiable malloc',
     executable(
       'ptr-malloc-huge',
       'ptr-malloc-huge.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'ptr',
     should_fail : true)

# model.h : model_init model_destroy

test('model_init validates all probs',
     executable(
       'model-init',
       'model-init.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'model')

# model.h : get_n_states get_prob_trans get_prob_emis get_prob_start

test('model accessor API',
     executable(
       'model-accessors',
       'model-accessors.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'model')

# viterbi.c : internal API

test('trellis calculates fever model probs',
     executable(
       'trellis-fever',
       'trellis-fever.c',
       link_with : libviterbi,
       dependencies : libm,
       include_directories : inc),
     suite : 'viterbi')

# viterbi.h : viterbi

test('viterbi decodes fever model',
     executable(
       'viterbi-fever',
       'viterbi-fever.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'viterbi')

test('viterbi decodes tss model',
     executable(
       'viterbi-tss',
       'viterbi-tss.c',
       link_with : libviterbi,
       dependencies : libm,
       include_directories : inc),
     suite : 'viterbi',
     should_fail : true)

test('viterbi decodes octave model',
     executable(
       'viterbi-octave',
       'viterbi-octave.c',
       link_with : libviterbi,
       include_directories : inc),
     suite : 'viterbi')
