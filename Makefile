CFLAGS = -g -DDEBUG
LDFLAGS = -lm

TARGET = viterbi
SOURCE = $(TARGET:=.c)
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

.PHONY : leak-check
leak-check : $(TARGET)
	$(VALGRIND) $(VALGRIND_EXTRA) ./$<

.PHONY : run
run : $(TARGET)
	./$<

viterbi : main.o model.o ptr.o viterbi.o

.PHONY : clean
clean :
	rm -f $(TARGET) *.o
