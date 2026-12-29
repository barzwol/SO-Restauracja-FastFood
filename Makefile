CC = gcc
CFLAGS = -Wall -Wextra -pthread

PROGRAMY = bin/kierownik
NAGLOWKI = src/wspolne.h src/bledy.h src/parametry.h src/zasoby.h

all: $(PROGRAMY)

bin/kierownik: src/kierownik.o src/parametry.o src/zasoby.o src/bledy.o
	mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $^

src/%.o: src/%.c $(NAGLOWKI)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf bin src/*.o

.PHONY: all clean
