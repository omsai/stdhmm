CFLAGS = -g -DDEBUG

TARGET = viterbi
SOURCE = $(TARGET:=.c)
VALGRIND = valgrind --leak-check=full --error-exitcode=1

.PHONY : leak-check
leak-check : $(TARGET)
	$(VALGRIND) ./$<

.PHONY : clean
clean :
	rm -f $(TARGET)
