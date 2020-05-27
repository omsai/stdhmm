# Common flags.

CFLAGS = -g -O3 -fPIC -Wall -march=native -DSILENT
LDFLAGS = -lviterbi -L. -Wl,-rpath,.

# Standard build.

SHARED_OBJECT = libviterbi.so
OBJECTS = model.o ptr.o viterbi.o
OBJECT_MAIN = main.o
OBJECTS_ALL = $(OBJECT_MAIN) $(OBJECTS)
HEADER_DEPS = $(OBJECTS_ALL:.o=.d)
PREDICT = predict
ARTIFACTS_NORMAL = $(PREDICT) $(OBJECTS_ALL) $(SHARED_OBJECT)

# Valgrind build.

ifeq "$(MAKECMDGOALS)" "valgrind"
CFLAGS += -DDEBUG -USILENT
endif
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

# Test suite using libcheck.

ifeq "$(MAKECMDGOALS)" "check"
CFLAGS += -DHIDE_ERRORS
endif
TESTS = tests
TEST_OBJECTS = test_main.o test_model.o test_ptr.o test_viterbi.o
CFLAGS_CHECK = $(shell pkg-config --cflags check)
LDFLAGS_CHECK = $(shell pkg-config --libs check)
RPATH_CHECK = -Wl,-rpath,$(shell pkg-config --variable=libdir check)
ARTIFACTS_TEST = $(TESTS) $(TEST_OBJECTS)

$(SHARED_OBJECT) : $(OBJECTS)
	$(CC) -shared -lm -o $@ $^

$(PREDICT) : $(OBJECT_MAIN) | $(SHARED_OBJECT)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJECTS_ALL) : %.o :  %.c


# Automatic headers dependencies.

.PHONY : header-deps
header-deps : $(HEADER_DEPS)
$(HEADER_DEPS) : %.d : %.c
	$(CC) -MM $< > $@

ifneq "$(MAKECMDGOALS)" "clean"
-include $(HEADER_DEPS)
endif

# Valgrind.

.PHONY : valgrind
valgrind : $(PREDICT)
	$(VALGRIND) ./$<

# Test suite.

.PHONY : check
check : $(TESTS)
	./$<

$(TESTS) : $(TEST_OBJECTS) | $(SHARED_OBJECT)
	$(CC) $(LDFLAGS) $(LDFLAGS_CHECK) $(RPATH_CHECK) -o $@ $^

$(TEST_OBJECTS) : test_%.o : test_%.c
	$(CC) $(CFLAGS_CHECK) -c -o $@ $^

# Clean.

.PHONY : clean
clean :
	rm -f $(ARTIFACTS_NORMAL) $(ARTIFACTS_TEST)
