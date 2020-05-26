CFLAGS = -g -O3 -Wall -march=native -DDEBUG
LDFLAGS = -lviterbi -L. -Wl,-rpath,.

TARGET = viterbi
SHARED_OBJECTS = model.o ptr.o viterbi.o
OBJECTS = main.o $(SHARED_OBJECTS)
HEADER_DEPS = $(OBJECTS:.o=.d)
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

.PHONY : leak-check
leak-check : $(TARGET)
	$(VALGRIND) $(VALGRIND_EXTRA) ./$<

.PHONY : run
run : $(TARGET)
	./$<

viterbi : main.o | libviterbi.so

libviterbi.so : $(SHARED_OBJECTS)
	$(CC) -shared -lm -o $@ $^

%.d : %.c
	$(CC) -MM $< > $@

ifneq "$(MAKECMDGOALS)" "clean"
-include $(HEADER_DEPS)
endif

.PHONY : clean
clean :
	rm -f $(TARGET) *.o *.so *.d
