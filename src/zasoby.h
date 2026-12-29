/* zasoby.h - pamiec dzielona i semafory */
#ifndef ZASOBY_H
#define ZASOBY_H

#include "parametry.h"

/* numery semaforow w zestawie */
enum {
    SEM_PAMIEC,       /* dostep do pamieci dzielonej */
    SEM_MIEJSCA,      /* wolne miejsca w lokalu */
    SEM_DRZWI,        /* przy drzwiach czeka jedna osoba, reszta za nia */
    SEM_WC_DAMSKA,
    SEM_WC_MESKA,
    SEM_WC_NIEPELNOSPRAWNI,
    SEM_POJEMNIKI,    /* wolne miejsca we wszystkich pojemnikach razem */
    LICZBA_SEMAFOROW
};

/* to co lezy w pamieci dzielonej */
typedef struct {
    Parametry parametry;
    int pojemnik[LICZBA_PRODUKTOW];  /* ile porcji jest gotowych */
    int kasa_czynna[LICZBA_KAS];
    int w_kolejce[LICZBA_KAS];
} Restauracja;

/* Tworzy pamiec i semafory, ustawia wartosci poczatkowe. */
Restauracja *utworz_zasoby(const Parametry *p);

/* Usuwa to, co udalo sie utworzyc. */
void usun_zasoby(void);

#endif
