CFLAGS = -g3 -O3 -fPIC -Wall -march=native -DSILENT
LDFLAGS = -shared -lm

SHARED_OBJECT = libviterbi.so
OBJECTS = src/model.o src/ptr.o src/viterbi.o
ARTIFACTS = $(OBJECTS) $(SHARED_OBJECT)

$(SHARED_OBJECT) : $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

.PHONY : clean
clean :
	rm -f $(ARTIFACTS)
