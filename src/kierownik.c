/* kierownik.c - glowny program, od niego zaczyna sie symulacja */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "bledy.h"
#include "parametry.h"
#include "sygnaly.h"
#include "zasoby.h"

/* fork robi kopie kierownika, a exec zamienia ja w podany program */
static pid_t uruchom(const char *program)
{
    pid_t pid = fork();

    if (pid == -1)
        blad_systemowy("fork");

    if (pid == 0) {
        execl(program, program, (char *)NULL);
        /* tu dochodzi tylko gdy exec sie nie udal
           _exit, bo exit wywolalby usun_zasoby i skasowal je kierownikowi */
        perror(program);
        _exit(EXIT_FAILURE);
    }

    return pid;
}

static void poczekaj(pid_t pid)
{
    int status;

    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR)
            blad_systemowy("waitpid");
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        fprintf(stderr, "Proces %d zakonczyl sie bledem\n", (int)pid);
}

int main(int argc, char *argv[])
{
    Parametry p;
    Restauracja *r;
    pid_t kucharz;

    wczytaj_parametry(argc, argv, &p);
    sprawdz_limit_procesow();

    /* przed tworzeniem zasobow, zeby Ctrl+C nigdy ich nie zostawilo */
    ustaw_sygnaly();

    /* dzieki atexit zasoby znikna tez wtedy, gdy program skonczy sie bledem */
    if (atexit(usun_zasoby) != 0)
        blad_systemowy("atexit");

    r = utworz_zasoby(&p);
    wypisz_parametry(&r->parametry);

    kucharz = uruchom("./bin/kucharz");

    printf("Restauracja gotowa, Enter albo Ctrl+C konczy program\n");
    if (!koniec)
        getchar();
    if (koniec)
        printf("\nDostalem sygnal, sprzatam i koncze\n");

    if (kill(kucharz, SIGTERM) == -1)
        blad_systemowy("kill");
    /* usuwam przed czekaniem: jak sygnal nie dotrze, to kucharz
       skonczy przez blad, a nie bedzie dzialal bez konca */
    usun_zasoby();
    poczekaj(kucharz);

    odlacz_zasoby(r);
    return 0;
}
