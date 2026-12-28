/* parametry.c - wczytywanie i sprawdzanie parametrow symulacji */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>

#include "bledy.h"
#include "parametry.h"

static void wypisz_uzycie(const char *program)
{
    fprintf(stderr, "Uzycie: %s K Tp Tk KLIENCI [P1 ... P9]\n", program);
    fprintf(stderr, "  K        miejsca w lokalu (%d-%d)\n", MIN_K, MAX_K);
    fprintf(stderr, "  Tp Tk    godziny otwarcia i zamkniecia (0-24, Tp < Tk)\n");
    fprintf(stderr, "  KLIENCI  liczba klientow (1-%d)\n", MAX_KLIENTOW);
    fprintf(stderr, "  P1-P9    pojemniki na dania i napoje (1-%d), domyslnie %d\n",
            MAX_POJEMNOSC, DOMYSLNA_POJEMNOSC);
}

/* strtol zamiast atoi, bo atoi("abc") daje 0 i nie widac bledu */

static int wczytaj_liczbe(const char *nazwa, const char *tekst, int min, int max)
{
    char *koniec;
    long liczba;

    errno = 0;
    liczba = strtol(tekst, &koniec, 10);

    /* koniec pokazuje pierwszy znak, ktory nie jest czescia liczby */
    if (koniec == tekst || *koniec != '\0')
        blad_danych(nazwa, tekst, "to nie jest liczba calkowita");

    if (errno == ERANGE || liczba < min || liczba > max) {
        char opis[64];

        snprintf(opis, sizeof(opis), "dozwolony zakres to %d-%d", min, max);
        blad_danych(nazwa, tekst, opis);
    }

    return (int)liczba;
}

void wczytaj_parametry(int argc, char *argv[], Parametry *p)
{
    int i;

    /* albo same 4 parametry, albo 4 i wszystkie pojemniki */
    if (argc != 5 && argc != 5 + LICZBA_PRODUKTOW) {
        fprintf(stderr, "Blad: zla liczba argumentow\n");
        wypisz_uzycie(argv[0]);
        exit(EXIT_FAILURE);
    }

    p->k = wczytaj_liczbe("K", argv[1], MIN_K, MAX_K);
    p->tp = wczytaj_liczbe("Tp", argv[2], 0, 23);
    p->tk = wczytaj_liczbe("Tk", argv[3], 1, 24);
    if (p->tp >= p->tk)
        blad_danych("Tk", argv[3], "zamkniecie musi byc pozniej niz otwarcie");

    p->liczba_klientow = wczytaj_liczbe("KLIENCI", argv[4], 1, MAX_KLIENTOW);

    for (i = 0; i < LICZBA_PRODUKTOW; i++) {
        p->pojemnosc[i] = DOMYSLNA_POJEMNOSC;
        if (argc > 5) {
            char nazwa[16];

            snprintf(nazwa, sizeof(nazwa), "P%d", i + 1);
            p->pojemnosc[i] = wczytaj_liczbe(nazwa, argv[5 + i], 1, MAX_POJEMNOSC);
        }
    }
}

void sprawdz_limit_procesow(void)
{
    struct rlimit limit;

    if (getrlimit(RLIMIT_NPROC, &limit) == -1)
        blad_systemowy("getrlimit");

    if (limit.rlim_cur != RLIM_INFINITY && limit.rlim_cur < POTRZEBNE_PROCESY) {
        fprintf(stderr, "Blad: limit procesow to %lu, a potrzeba %d\n",
                (unsigned long)limit.rlim_cur, POTRZEBNE_PROCESY);
        exit(EXIT_FAILURE);
    }
}

void wypisz_parametry(const Parametry *p)
{
    int i;

    printf("Miejsca w lokalu: %d\n", p->k);
    printf("Godziny otwarcia: %d-%d\n", p->tp, p->tk);
    printf("Liczba klientow:  %d\n", p->liczba_klientow);
    printf("Pojemniki P1-P%d: ", LICZBA_PRODUKTOW);
    for (i = 0; i < LICZBA_PRODUKTOW; i++)
        printf(" %d", p->pojemnosc[i]);
    printf("\n");
}
