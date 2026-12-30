/* zasoby.h - pamiec dzielona, semafory i kolejki komunikatow */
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

/* kolejki 0-3 naleza do kas, piata sluzy do rozmow kasjera z klientem */
#define KOLEJKA_ROZMOW  LICZBA_KAS
#define LICZBA_KOLEJEK  (LICZBA_KAS + 1)

/* to co lezy w pamieci dzielonej */
typedef struct {
    Parametry parametry;
    int pojemnik[LICZBA_PRODUKTOW];  /* ile porcji jest gotowych */
    int kasa_czynna[LICZBA_KAS];
    int w_kolejce[LICZBA_KAS];
} Restauracja;

/* Tworzy pamiec, semafory i kolejki, ustawia wartosci poczatkowe. */
Restauracja *utworz_zasoby(const Parametry *p);

/* Dla pozostalych programow: podlacza sie do tego, co utworzyl kierownik. */
Restauracja *dolacz_zasoby(void);

void odlacz_zasoby(Restauracja *r);

/* Zmienia semafor o podana wartosc: ujemna zajmuje (i w razie czego czeka),
   dodatnia zwalnia. Zwraca -1, gdy trzeba juz konczyc prace. */
int zmien_semafor(int numer, int zmiana);

/* Usuwa to, co udalo sie utworzyc. */
void usun_zasoby(void);

#endif
