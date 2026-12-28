/* bledy.c - zglaszanie bledow */
#include <stdio.h>
#include <stdlib.h>

#include "bledy.h"

void blad_systemowy(const char *funkcja)
{
    perror(funkcja);
    exit(EXIT_FAILURE);
}

void blad_danych(const char *nazwa, const char *wartosc, const char *opis)
{
    fprintf(stderr, "Blad: %s = \"%s\" - %s\n", nazwa, wartosc, opis);
    exit(EXIT_FAILURE);
}
