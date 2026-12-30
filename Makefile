CC = gcc
CFLAGS = -Wall -Wextra -pthread

PROGRAMY = bin/kierownik bin/kucharz
NAGLOWKI = src/wspolne.h src/bledy.h src/parametry.h src/sygnaly.h src/zasoby.h
# potrzebne w kazdym programie
MODULY = src/zasoby.o src/sygnaly.o src/bledy.o

all: $(PROGRAMY)

bin/kierownik: src/kierownik.o src/parametry.o $(MODULY)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $^

bin/kucharz: src/kucharz.o $(MODULY)
	mkdir -p bin
	$(CC) $(CFLAGS) -o $@ $^

src/%.o: src/%.c $(NAGLOWKI)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf bin src/*.o

.PHONY: all clean
