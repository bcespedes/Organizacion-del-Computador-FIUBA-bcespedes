CC=gcc
CFLAGS=-Wall -Wextra -pedantic -std=c11 -O0 -ggdb -no-pie
LIBS:=-lm

all: cachesim

cachesim: cachesim.o main_logic.o cache_logic.o validations.o prints.o Cache.o CacheMetrics.o CacheResult.o 
	$(CC) $(CFLAGS) $^ -o $@ $(LIBS)

%.o: main_logic/%.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: main_logic/structs/%.c
	$(CC) $(CFLAGS) -c $^ -o $@

%.o: main_logic/utils/%.c
	$(CC) $(CFLAGS) -c $^ -o $@

clean:
	rm -f *.o
	rm -f cachesim
	

