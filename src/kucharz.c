/* kucharz.c - gotuje porcje i odklada je do pojemnikow */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "bledy.h"
#include "sygnaly.h"
#include "zasoby.h"

/* Losowa przerwa, tyle trwa zrobienie jednej porcji. */
static void gotuj(void)
{
    int ms = MIN_GOTOWANIE + rand() % (MAX_GOTOWANIE - MIN_GOTOWANIE + 1);

    /* EINTR to nie blad, po prostu sygnal przerwal spanie */
    if (usleep(ms * 1000) == -1 && errno != EINTR)
        blad_systemowy("usleep");
}

/* Zwraca numer (0-8) losowego pojemnika, w ktorym jest miejsce. */
static int losuj_pojemnik(const Restauracja *r)
{
    int wolne[LICZBA_PRODUKTOW];   /* numery niepelnych pojemnikow */
    int ile = 0;                   /* ile ich znalazlem */
    int i;

    for (i = 0; i < LICZBA_PRODUKTOW; i++) {
        if (r->pojemnik[i] < r->parametry.pojemnosc[i]) {
            wolne[ile++] = i;
        }
    }

    if (ile == 0)
        return -1; /* brak wolnych pojemnikow */

    return wolne[rand() % ile];
}

/* Odklada porcje do pojemnika. Zwraca -1, gdy trzeba konczyc. */
static int odloz_porcje(Restauracja *r)
{
    int nr;

    /* najpierw miejsce, potem pamiec. Odwrotnie kucharz moglby zasnac
       z zajeta pamiecia i zablokowac wszystkich */
    if (zmien_semafor(SEM_POJEMNIKI, -1) == -1)
        return -1;
    if (zmien_semafor(SEM_PAMIEC, -1) == -1)
        return -1;

    nr = losuj_pojemnik(r);
    if (nr == -1) {
        /* semafor przepuscil, wiec miejsce powinno byc */
        fprintf(stderr, "Blad: semafor nie zgadza sie z pojemnikami\n");
        zmien_semafor(SEM_PAMIEC, 1);
        return -1;
    }

    r->pojemnik[nr]++;
    printf("Kucharz: produkt %d, w pojemniku %d/%d\n",
           nr + 1, r->pojemnik[nr], r->parametry.pojemnosc[nr]);

    return zmien_semafor(SEM_PAMIEC, 1);
}

int main(void)
{
    Restauracja *r;

    ustaw_sygnaly();
    r = dolacz_zasoby();
    srand(time(NULL) ^ getpid());

    printf("Kucharz %d zaczyna prace, lokal na %d osob\n",
           (int)getpid(), r->parametry.k);

    while (!koniec) {
        gotuj();
        if (odloz_porcje(r) == -1)
            break;
    }

    printf("Kucharz konczy prace\n");
    odlacz_zasoby(r);
    return 0;
}
