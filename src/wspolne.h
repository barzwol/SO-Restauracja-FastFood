/* wspolne.h - stale uzywane przez wszystkie programy */
#ifndef WSPOLNE_H
#define WSPOLNE_H

#define LICZBA_DAN        6
#define LICZBA_NAPOJOW    3
#define LICZBA_PRODUKTOW  (LICZBA_DAN + LICZBA_NAPOJOW)

#define LICZBA_KAS        4
#define MIN_KAS           2   /* tyle kas dziala zawsze */

/* opiekun z trojka dzieci zajmuje 4 miejsca */
#define MIN_K             4
/* zgloszenia wszystkich klientow musza sie zmiescic w jednej kolejce
   komunikatow (na torusie 16 KB) */
#define MAX_K             300

#define MAX_KLIENTOW      100000
#define MAX_POJEMNOSC     100
#define DOMYSLNA_POJEMNOSC 10

/* ile ms kucharz robi jedna porcje */
#define MIN_GOTOWANIE     100
#define MAX_GOTOWANIE     400

/* tylu klientow moze istniec naraz jako procesy, reszta powstaje pozniej */
#define MAX_ZYWYCH        500
/* klienci + kierownik, obsluga, kucharz, generator i ich watki */
#define POTRZEBNE_PROCESY (MAX_ZYWYCH + 20)

#endif
