CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -fstack-protector-all

all: ted

ted:
	$(CC) $(CFLAGS) hash_ext.c tst/test_hash.c -o ted

run:
	./ted

clean:
	rm -f ted *.o