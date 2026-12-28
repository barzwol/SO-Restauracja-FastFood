/* kierownik.c - glowny program, od niego zaczyna sie symulacja */
#include "parametry.h"

int main(int argc, char *argv[])
{
    Parametry p;

    wczytaj_parametry(argc, argv, &p);
    sprawdz_limit_procesow();
    wypisz_parametry(&p);

    return 0;
}
