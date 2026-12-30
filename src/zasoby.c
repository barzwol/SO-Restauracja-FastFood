/* zasoby.c - tworzenie, dolaczanie i usuwanie zasobow IPC */
#include <errno.h>
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>

#include "bledy.h"
#include "sygnaly.h"
#include "zasoby.h"

#define PRAWA 0600

/* numery do ftok, kazdy zasob musi miec inny */
#define KLUCZ_PAMIEC   1
#define KLUCZ_SEMAFORY 2
#define KLUCZ_KOLEJKI  3   /* kolejki maja numery od 3 do 7 */

/* w Linuksie trzeba to zdefiniowac samemu (man semctl) */
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

/* -1 = jeszcze nie utworzone */
static int id_pamieci = -1;
static int id_semaforow = -1;

static int id_kolejek[LICZBA_KOLEJEK];
static int ile_kolejek = 0;   /* ile juz utworzono */

static key_t zrob_klucz(int numer)
{
    key_t klucz = ftok(".", numer);

    if (klucz == -1)
        blad_systemowy("ftok");
    return klucz;
}

static Restauracja *podlacz_pamiec(void)
{
    Restauracja *r = shmat(id_pamieci, NULL, 0);

    if (r == (void *)-1)
        blad_systemowy("shmat");
    return r;
}

static Restauracja *utworz_pamiec(const Parametry *p)
{
    Restauracja *r;
    int i;

    /* IPC_EXCL - blad jesli segment juz jest, zeby nie wejsc w cudza symulacje */
    id_pamieci = shmget(zrob_klucz(KLUCZ_PAMIEC), sizeof(Restauracja),
                        IPC_CREAT | IPC_EXCL | PRAWA);
    if (id_pamieci == -1)
        blad_systemowy("shmget");

    r = podlacz_pamiec();

    /* nowy segment jest wyzerowany, wiec ustawiam tylko to co nie jest zerem */
    r->parametry = *p;
    for (i = 0; i < MIN_KAS; i++)
        r->kasa_czynna[i] = 1;

    return r;
}

static void utworz_semafory(const Parametry *p)
{
    unsigned short wartosci[LICZBA_SEMAFOROW];
    union semun arg;
    int i;

    id_semaforow = semget(zrob_klucz(KLUCZ_SEMAFORY), LICZBA_SEMAFOROW,
                          IPC_CREAT | IPC_EXCL | PRAWA);
    if (id_semaforow == -1)
        blad_systemowy("semget");

    wartosci[SEM_PAMIEC] = 1;
    wartosci[SEM_MIEJSCA] = p->k;
    wartosci[SEM_DRZWI] = 1;
    wartosci[SEM_WC_DAMSKA] = 3;
    wartosci[SEM_WC_MESKA] = 4;
    wartosci[SEM_WC_NIEPELNOSPRAWNI] = 1;
    wartosci[SEM_POJEMNIKI] = 0;
    for (i = 0; i < LICZBA_PRODUKTOW; i++)
        wartosci[SEM_POJEMNIKI] += p->pojemnosc[i];

    arg.array = wartosci;
    if (semctl(id_semaforow, 0, SETALL, arg) == -1)
        blad_systemowy("semctl SETALL");
}

static void utworz_kolejki(void)
{
    int i;

    for (i = 0; i < LICZBA_KOLEJEK; i++) {
        id_kolejek[i] = msgget(zrob_klucz(KLUCZ_KOLEJKI + i),
                               IPC_CREAT | IPC_EXCL | PRAWA);
        if (id_kolejek[i] == -1)
            blad_systemowy("msgget");
        ile_kolejek++;
    }
}

Restauracja *utworz_zasoby(const Parametry *p)
{
    Restauracja *r = utworz_pamiec(p);

    utworz_semafory(p);
    utworz_kolejki();
    return r;
}

Restauracja *dolacz_zasoby(void)
{
    /* bez IPC_CREAT - jak kierownik nie dziala, to ma byc blad */
    id_pamieci = shmget(zrob_klucz(KLUCZ_PAMIEC), sizeof(Restauracja), 0);
    if (id_pamieci == -1)
        blad_systemowy("shmget");

    id_semaforow = semget(zrob_klucz(KLUCZ_SEMAFORY), LICZBA_SEMAFOROW, 0);
    if (id_semaforow == -1)
        blad_systemowy("semget");

    return podlacz_pamiec();
}

void odlacz_zasoby(Restauracja *r)
{
    if (shmdt(r) == -1)
        blad_systemowy("shmdt");
}

int zmien_semafor(int numer, int zmiana)
{
    struct sembuf operacja;

    operacja.sem_num = numer;
    operacja.sem_op = zmiana;
    operacja.sem_flg = 0;

    while (semop(id_semaforow, &operacja, 1) == -1) {
        /* kierownik usunal semafory, czyli restauracja zamknieta */
        if (errno == EIDRM || errno == EINVAL)
            return -1;
        if (errno != EINTR)
            blad_systemowy("semop");
        if (koniec)
            return -1;
        /* EINTR bez konca (np. po Ctrl+Z i fg) - czekam dalej */
    }
    return 0;
}

void usun_zasoby(void)
{
    int i;

    /* tu tylko perror, bo reszte i tak trzeba sprobowac usunac */
    if (id_pamieci != -1 && shmctl(id_pamieci, IPC_RMID, NULL) == -1)
        perror("shmctl IPC_RMID");
    if (id_semaforow != -1 && semctl(id_semaforow, 0, IPC_RMID) == -1)
        perror("semctl IPC_RMID");
    for (i = 0; i < ile_kolejek; i++) {
        if (msgctl(id_kolejek[i], IPC_RMID, NULL) == -1)
            perror("msgctl IPC_RMID");
    }

    id_pamieci = -1;
    id_semaforow = -1;
    ile_kolejek = 0;
}
