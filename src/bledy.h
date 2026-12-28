/* bledy.h - zglaszanie bledow */
#ifndef BLEDY_H
#define BLEDY_H

/* Blad funkcji systemowej: wypisuje perror() i konczy program. */
void blad_systemowy(const char *funkcja);

/* Blad w danych od uzytkownika: wypisuje co jest zle i konczy program. */
void blad_danych(const char *nazwa, const char *wartosc, const char *opis);

#endif
