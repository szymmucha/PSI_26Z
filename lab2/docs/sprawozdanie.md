# Sprawozdanie PSI LAB 2

## Skład zespołu

- **Szymon Mucha**
- Norbert Drabiński
- Wiktoria Parzych

## Wersja i data ostatniej edycji

- Wersja: 1.0.0
- Data ostatniej edycji: 29.11.2026

## Treść zadania

Klient wysyła, a serwer odbiera datagramy. Datagramy powinny zawierać znacznik czasowy i numer sekwencyjny
zapisany tekstowo lub binarnie. Odbiorca powinien weryfikować odebrany datagram i odsyłać odpowiedź o ustalonym
formacie. Po udanej wymianie danych klient powinien wysyłać kolejny datagram, tak aby kolejne datagramy miały
przyrastającą wielkości np. 100, 200, 1000, 2000… bajtów. Sprawdzić, jaki był maksymalny rozmiar wysłanego
(przyjętego) datagramu. Ustalić eksperymentalnie z dokładnością do jednego bajta jak duży datagram jest obsługiwany.
Wyjaśnić. Zmierzyć czas pomiędzy wysłaniem wiadomości a odebraniem odpowiedzi po stronie klienta i zestawić
wyniki na wykresie.

## Opis rozwiązania

### Klient

Klient wysyła wiadomość w formacie: `timestamp|numer_sekwencji|FILL_CHAR`, gdzie FILL_CHAR to stała zdefiniowana w pliku `udp_client.c`. FILL_CHAR dopełnia bufor do końca jego długości.

Po odebraniu wiadomości od serwera klient weryfikuje, czy uzyskany w niej numer sekwencji zgadza się z wyslanym przedtem numerem.

### Serwer

Serwer odbiera i parsuje wiadomości od klienta, weryfikując poprawność danych. Sprawdzane jest czy timestamp i numer sekwencji są poprawnymi intami i czy pozostałe znaki zgadzają się z symbolem `RECV_CHAR` zdefiniowanym jako stała w `udp_server.py`. Serwer wysyła odpowiedź w formacie `OK|numer_sekwencji`, gdzie numer sekwencji pochodzi z wiadomości otrzymanej przez klienta.

### Podjete decyzje

Ze wzgledu na potrzebę przedstawienia zarówno wyników działania pętli jak i zbadania dokładnie największego pakietu, istnieją dwa tryby działania naszego zadania.

#### Tryb loop

Tryb `loop` uruchamia pętle zwiększającą wielkość wysyłanego bufora o 100 zaczynając od wielkości zadanej przez parametr wywołania kontenera `BUF`. Po poprawnym wysłaniu datagramu i odebraniu odpowiedzi od serwera, klient loguje czas zmierzony od wysłania do odebrania wiadomości w formacie csv. Pojedynczy wpis wygląda w następujący sposób: `wielkość bufora;wielkość datagramu;czas`. Wielkość bufora jest wielkością wysyłanego po stronie klienta bufora danych, a wielkość datagramu bierze pod uwagę wielkość nagłówka UDP i jest równa wielkość bufora + 8.

#### Tryb single

Tryb `single` wysyła pojedynczy datagram używający wielkości bufora zadanej przez parametr wywołania kontenera `BUF`. Program informuje o poprawnym odebraniu odpowiedzi od serwera i podaje czas od wysłania wiadomości do otrzymania odpowiedzi.

Detale dotyczące uruchomienia programu z różnymi opcjami znajdują się w [README.md](../../README.md#laboratorium-2-1).

## Napotkane problemy

Trudnością w zadaniu było skonfigurowanie dockera, aby przy wywolaniu komendy docker compose up --build można było bezproblemowo podawać różne arumenty podczas wywołania programu i przyjmować input użytkownika z konsoli.

## Opis konfiguracji testowej

- Serwer nasłuchuje na 172.21.31.2:8080
- Interfejs sieciowy dla dockera: z31_network

## Testowanie

### Wysyłanie datagramów z przyrastającą wielkością

Test został przeprowadzany poprzez uruchomienie serwera i klienta poprzez polecenie `TASK=loop docker compose up --build --no-log-prefix > data.txt 2>&1`. Wynik dziania został przekierowany do pliku `data.txt` w celu ułatwienia stworzenia wykresu na podstawie danych. Opcja `--no-log-prefix` została użyta aby ograniczyć logi przeszkadzające w wydobyciu danych do wykresu.

Wykres uzyskany na podstawie testu na serwerze bigubu:

### Eksperymentalne sprawdzenie maksymalnego rozmiaru datagramu

Test został przeprowadzony uruchamiając klient i serwer przez polecenie `TASK=loop BUF=65500 docker compose up --build`, przy zmienianiu parametru BUF. Program został uruchomiony zaczynając od wielkości bufora = 65500, gdyż był to największy poprawnie odebrany datagram przy testowaniu w pętli.
