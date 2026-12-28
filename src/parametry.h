/* parametry.h - parametry symulacji podawane przy uruchomieniu */
#ifndef PARAMETRY_H
#define PARAMETRY_H

#include "wspolne.h"

typedef struct {
    int k;                            /* ile osob miesci lokal */
    int tp;                           /* godzina otwarcia */
    int tk;                           /* godzina zamkniecia */
    int liczba_klientow;              /* ilu klientow przyjdzie */
    int pojemnosc[LICZBA_PRODUKTOW];  /* pojemniki P1-P9 */
} Parametry;

/* Wczytuje i sprawdza argumenty, przy bledzie konczy program. */
void wczytaj_parametry(int argc, char *argv[], Parametry *p);

/* Sprawdza czy limit procesow uzytkownika wystarczy na symulacje. */
void sprawdz_limit_procesow(void);

void wypisz_parametry(const Parametry *p);

#endif
