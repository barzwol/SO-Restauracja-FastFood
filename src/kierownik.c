/* kierownik.c - glowny program, od niego zaczyna sie symulacja */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#include "bledy.h"
#include "parametry.h"
#include "zasoby.h"

/* ustawiane w obsludze sygnalu, sprawdzane w main */
static volatile sig_atomic_t koniec = 0;

static void obsluz_koniec(int sygnal)
{
    (void)sygnal;
    koniec = 1;
}

/* SIGINT to Ctrl+C, SIGHUP przychodzi po zamknieciu okna terminala */
static void ustaw_sygnaly(void)
{
    struct sigaction akcja;

    akcja.sa_handler = obsluz_koniec;
    sigemptyset(&akcja.sa_mask);
    akcja.sa_flags = 0;   /* bez SA_RESTART, sygnal ma przerwac czekanie */

    if (sigaction(SIGINT, &akcja, NULL) == -1 ||
        sigaction(SIGTERM, &akcja, NULL) == -1 ||
        sigaction(SIGHUP, &akcja, NULL) == -1)
        blad_systemowy("sigaction");
}

int main(int argc, char *argv[])
{
    Parametry p;
    Restauracja *r;

    wczytaj_parametry(argc, argv, &p);
    sprawdz_limit_procesow();

    /* przed tworzeniem zasobow, zeby Ctrl+C nigdy ich nie zostawilo */
    ustaw_sygnaly();

    /* dzieki atexit zasoby znikna tez wtedy, gdy program skonczy sie bledem */
    if (atexit(usun_zasoby) != 0)
        blad_systemowy("atexit");

    r = utworz_zasoby(&p);
    wypisz_parametry(&r->parametry);

    printf("Restauracja gotowa, Enter albo Ctrl+C konczy program\n");
    if (!koniec)
        getchar();
    if (koniec)
        printf("\nDostalem sygnal, sprzatam i koncze\n");

    return 0;
}
