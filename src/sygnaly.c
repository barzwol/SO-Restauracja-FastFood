/* sygnaly.c - konczenie programu po sygnale */
#include <stddef.h>

#include "bledy.h"
#include "sygnaly.h"

volatile sig_atomic_t koniec = 0;

static void obsluz_koniec(int sygnal)
{
    (void)sygnal;
    koniec = 1;
}

/* SIGINT to Ctrl+C, SIGHUP przychodzi po zamknieciu okna terminala */
void ustaw_sygnaly(void)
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
