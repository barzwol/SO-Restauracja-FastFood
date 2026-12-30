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
        /* TODO: odlozyc porcje do pojemnika */
    }

    printf("Kucharz konczy prace\n");
    odlacz_zasoby(r);
    return 0;
}
