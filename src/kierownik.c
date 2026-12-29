/* kierownik.c - glowny program, od niego zaczyna sie symulacja */
#include <stdio.h>
#include <stdlib.h>

#include "bledy.h"
#include "parametry.h"
#include "zasoby.h"

int main(int argc, char *argv[])
{
    Parametry p;
    Restauracja *r;

    wczytaj_parametry(argc, argv, &p);
    sprawdz_limit_procesow();

    /* dzieki atexit zasoby znikna tez wtedy, gdy program skonczy sie bledem */
    if (atexit(usun_zasoby) != 0)
        blad_systemowy("atexit");

    r = utworz_zasoby(&p);
    wypisz_parametry(&r->parametry);

    printf("Restauracja gotowa, Enter konczy program\n");
    getchar();

    return 0;
}
