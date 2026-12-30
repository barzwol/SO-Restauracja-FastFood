/* sygnaly.h - konczenie programu po sygnale */
#ifndef SYGNALY_H
#define SYGNALY_H

#include <signal.h>

/* 1 = przyszedl sygnal i trzeba konczyc */
extern volatile sig_atomic_t koniec;

/* SIGINT, SIGTERM i SIGHUP beda ustawiac zmienna koniec. */
void ustaw_sygnaly(void);

#endif
