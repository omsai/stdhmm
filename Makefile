# Common flags.

CFLAGS = -g3 -O3 -fPIC -Wall -march=native -DSILENT
LDFLAGS = -lviterbi -L. -Wl,-rpath,.

# Standard build.

SHARED_OBJECT = libviterbi.so
OBJECTS = model.o ptr.o viterbi.o
OBJECT_MAIN = main.o
OBJECTS_ALL = $(OBJECT_MAIN) $(OBJECTS)
PREDICT = predict
ARTIFACTS_NORMAL = $(PREDICT) $(OBJECTS_ALL) $(SHARED_OBJECT)

# Valgrind build.

ifeq "$(MAKECMDGOALS)" "valgrind"
CFLAGS += -DDEBUG -USILENT
endif
VALGRIND = valgrind --leak-check=full

# Test suite using libcheck.

ifeq "$(MAKECMDGOALS)" "check"
CFLAGS_COVERAGE = -fprofile-arcs -ftest-coverage
LDFLAGS_COVERAGE = -lgcov -fprofile-arcs
CFLAGS += -DHIDE_ERRORS $(CFLAGS_COVERAGE)
LDFLAGS += $(LDFLAGS_COVERAGE)
endif
TESTS = tests
SOURCES_TEST = tests.c
OBJECTS_TEST = tests.o
CFLAGS_CHECK = $(shell pkg-config --cflags check) -g -Og -Wall
LDFLAGS_CHECK = $(shell pkg-config --libs check) -lm
RPATH_CHECK = -Wl,-rpath,$(shell pkg-config --variable=libdir check)
ARTIFACTS_TEST = $(TESTS) $(OBJECTS_TEST)
COVERAGE_SOURCES = $(OBJECTS:.o=)
COVERAGE = $(COVERAGE_SOURCES:=.gcda)
COVERAGE_REPORTS = $(COVERAGE_SOURCES:=.c.gcov)
ARTIFACTS_COVERAGE = \
	$(COVERAGE_SOURCES:=.gcno) \
	$(COVERAGE) \
	$(COVERAGE_REPORTS)

# Automatic header dependencies.

HEADER_DEPS = $(OBJECTS_ALL:.o=.d) $(OBJECTS_TEST:.o=.d)

# Build libviterbi.so shared library.

$(SHARED_OBJECT) : $(OBJECTS)
	$(CC) -shared -lm $(LDFLAGS_COVERAGE) -o $@ $^

# Build predict test program.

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
	$(VALGRIND) --show-leak-kinds=all --error-exitcode=1 ./$<

# Test suite.

.PHONY : check
check : $(TESTS)
	./$<

.PHONY : check-valgrind
check-valgrind : $(TESTS)
	$(VALGRIND) --suppressions=check.supp ./$< || true

$(TESTS) : $(SOURCES_TEST) | $(SHARED_OBJECT)
	$(CC) $(CFLAGS_CHECK) $(LDFLAGS) $(LDFLAGS_CHECK) $(RPATH_CHECK) -o $@ $^

# Coverage.

.PHONY : coverage
coverage : $(COVERAGE_REPORTS)
$(COVERAGE_REPORTS) : %.c.gcov : %.gcda
	gcovr --keep --print-summary

# Clean.

.PHONY : clean
clean :
	rm -f $(ARTIFACTS_NORMAL) $(ARTIFACTS_TEST) $(ARTIFACTS_COVERAGE)
