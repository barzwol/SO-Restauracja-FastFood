# Restauracja „fast food” - Temat 5

> **Przedmiot:** Systemy Operacyjne  
> **Autor:** Bartosz Zwolenik (album 158260)  
> **Repozytorium:** https://github.com/barzwol/SO-Restauracja-FastFood

---

## Część I. Założenia i zasady działania symulacji

Projekt polega na opracowaniu wieloprocesowej symulacji lokalu gastronomicznego typu „fast food” w języku C/C++ dla systemu Linux (docelowo uruchamianej na serwerze torus.uck.pk.edu.pl). Architektura programu opiera się na osobnych procesach tworzonych za pomocą funkcji systemowych fork oraz exec, które odwzorowują role **Kierownika**, **Kucharza**, **Obsługi** (kasjerów) oraz **Klientów**. Cały przebieg działania programu jest na bieżąco rejestrowany w tekstowym pliku raportu.

### 1. Czas pracy lokalu i zasady wstępu

Restauracja przyjmuje gości w godzinach od Tp do Tk, a wewnątrz może jednocześnie przebywać maksymalnie K klientów. Nowe osoby pojawiają się w losowych odstępach czasu. Około 2% odwiedzających nie składa żadnego zamówienia - mogą oni skorzystać z toalety dopiero po uiszczeniu w kasie opłaty wynoszącej 5,00 zł, podczas gdy dla klientów kupujących posiłek wstęp do sanitariatów jest bezpłatny.

Osoby z niepełnosprawnościami, stanowiące poniżej 1% wszystkich odwiedzających, wchodzą do restauracji oraz są obsługiwane przy kasie poza kolejnością. Dzieci w wieku do 6 lat mogą przebywać na terenie lokalu wyłącznie pod opieką osoby dorosłej, przy czym jeden opiekun może mieć pod sobą maksymalnie trójkę dzieci.

### 2. Kuchnia, pojemniki oraz organizacja kas

W menu znajduje się 6 dań (oznaczonych od D1 do D6) oraz 3 napoje (od N1 do N3) w z góry ustalonych cenach. Kucharz w sposób losowy przygotowuje kolejne porcje i odkłada je do pojemników o ograniczonej pojemności, oznaczonych symbolami od P1 do P9.

W strefie obsługi znajdują się 4 stanowiska kasowe, z czego stale działają minimum 2. Klienci zawsze wybierają najkrótszą dostępną kolejkę. Jeżeli w kolejce ustawi się ponad 7 osób, uruchamiana jest kolejna kasa. Zamknięcie jednej z czynnych kas następuje po spadku obciążenia zgodnie ze wzorem:

> Osoby w kolejce / (N - 1) < 7 *(gdzie N oznacza liczbę aktualnie czynnych kas)*

W sytuacji, gdy w pojemniku zabraknie wybranego przez klienta produktu, kasjer proponuje zmianę zamówienia na inną pozycję albo rezygnację z zakupu.

### 3. Toalety

W restauracji udostępniono trzy rodzaje toalet o ściśle określonych limitach miejsc:
- toaleta damska mieszcząca maksymalnie 3 osoby,
- toaleta męska mieszcząca maksymalnie 4 osoby,
- toaleta dla osób z niepełnosprawnościami mieszcząca maksymalnie 1 osobę (mogą z niej korzystać również kobiety oraz dorośli opiekunowie z dziećmi do 6 lat).

### 4. Sygnały sterujące Kierownika

Kierownik zarządza pracą restauracji za pomocą trzech sygnałów:

> **Sygnał 1** - otwarcie dodatkowego stanowiska kasowego.  
> **Sygnał 2** - zamknięcie kasy z najkrótszą kolejką (dopiero po obsłużeniu klientów, którzy już w niej stoją).  
> **Sygnał 3** - natychmiastowe opuszczenie lokalu przez wszystkich klientów oraz pracowników.

---

## Część II. Planowane scenariusze testowe

Przygotowane testy mają zweryfikować stabilność aplikacji pod dużym obciążeniem, brak zakleszczeń, pilnowanie limitów miejsc oraz poprawne zwalnianie zasobów przy kończeniu pracy.

### Test I - Tłum 50 000 klientów przed wejściem

W jednej chwili przed wejściem do restauracji o pojemności K = 50 pojawia się 50 000 klientów próbujących dostać się do środka.

> **Oczekiwany rezultat:** Do lokalu wchodzi dokładnie K osób, a pozostali klienci oczekują na swoją kolej przed drzwiami. Program nie zawiesza się i nie przekracza dopuszczalnego limitu procesów w systemie.

### Test II - Zmiana zamówienia i obsługa priorytetowa w dużym ruchu

Kasjer prowadzi rozmowę z klientem, ponieważ zabrakło wybranego dania i konieczna jest zmiana zamówienia lub rezygnacja. W tym samym momencie do strefy kas podchodzi 15 nowych osób (co wymusza otwarcie kolejnej kasy po przekroczeniu progu 7 osób w kolejce), a dodatkowo pojawia się osoba z niepełnosprawnością omijająca kolejkę.

> **Oczekiwany rezultat:** Rozmowa przy aktualnej kasie nie zostaje przerwana ani pomylona z innym klientem, nowa kasa otwiera się prawidłowo, a osoba z niepełnosprawnością zostaje obsłużona od razu bez blokowania działania reszty systemu.

### Test III - Wzmożony ruch w toaletach (opiekunowie z dziećmi i osoby bez zamówienia)

Do sanitariatów próbuje wejść jednocześnie wiele osób: 20 kobiet, 20 mężczyzn, 5 osób z niepełnosprawnościami oraz 10 dorosłych z dziećmi (po 3 dzieci do 6 lat na jednego opiekuna). Część tych osób nie złożyła zamówienia, więc musi wcześniej opłacić wstęp w kasie (5,00 zł).

> **Oczekiwany rezultat:** W każdej toalecie przebywa maksymalnie tyle osób, na ile pozwalają limity (3 w damskiej, 4 w męskiej oraz 1 w toalecie dla osób z niepełnosprawnościami i rodziców z dziećmi). Dorosły wchodzi z dziećmi razem, natomiast osoby bez zamówienia nie zostają wpuszczone do toalety bez uprzedniego opłacenia wejścia w kasie.

### Test IV - Zamknięcie kasy (Sygnał 2) i ewakuacja lokalu (Sygnał 3) w szczycie ruchu

Restauracja jest w pełni zapełniona (K klientów), przy kasach stoją długie kolejki, a kucharz nieprzerwanie dokłada jedzenie. Kierownik wysyła Sygnał 2 w celu zamknięcia kasy z najmniejszą kolejką, a chwilę później - gdy kasa ta jeszcze obsługuje stojących już tam ludzi - wysyła Sygnał 3 zarządzający ewakuację.

> **Oczekiwany rezultat:** Po odebraniu Sygnału 2 do zamykanej kasy nikt nowy już nie podchodzi, ale klienci stojący tam wcześniej zostają normalnie obsłużeni. Po nadejściu Sygnału 3 wszyscy klienci i pracownicy natychmiast opuszczają lokal, zapisuje się końcowy raport, a wszystkie procesy i zasoby programu zostają poprawnie zamknięte.