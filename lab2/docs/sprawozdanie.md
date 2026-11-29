# Sprawozdanie PSI LAB 2

## Skład zespołu

- **Szymon Mucha**
- Norbert Drabiński
- Wiktoria Parzych

## Wersja i data ostatniej edycji

- Wersja: 1.0.2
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

Ze wzgledu na potrzebę przedstawienia zarówno wyników działania stopniowego zwiększania wielkości datagramu jak i zbadania dokładnie największego pakietu, zdecydowaliśmy się na wprowadzenie dwóch trybów działania programu. Poza możliwością uruchomienia pętli, chcieliśmy mieć możliwość testowania programu dla pojedynczych pakietów.

#### Tryb loop

Tryb `loop` uruchamia pętle zwiększającą wysłany bufor o wielkość zadaną przez parametr `INCR`, zaczynając od wielkości zadanej przez parametr wywołania kontenera `BUF`. Po poprawnym wysłaniu datagramu i odebraniu odpowiedzi od serwera, klient loguje czas zmierzony od wysłania do odebrania wiadomości w formacie csv. Pojedynczy wpis wygląda w następujący sposób: `wielkość bufora;wielkość datagramu;czas`. Wielkość bufora jest wielkością wysyłanego po stronie klienta bufora danych, a wielkość datagramu bierze pod uwagę wielkość nagłówka UDP i jest równa wielkość bufora + 8.

#### Tryb single

Tryb `single` wysyła pojedynczy datagram używający wielkości bufora zadanej przez parametr wywołania kontenera `BUF`. Program informuje o poprawnym odebraniu odpowiedzi od serwera i podaje czas od wysłania wiadomości do otrzymania odpowiedzi.

---

Detale dotyczące uruchomienia programu z różnymi opcjami znajdują się w [README.md](../../README.md#laboratorium-2-1).

## Napotkane problemy

Trudnością w zadaniu było skonfigurowanie dockera, aby przy wywolaniu komendy docker compose up --build można było bezproblemowo podawać różne arumenty podczas wywołania programu i przyjmować input użytkownika z konsoli.

## Opis konfiguracji testowej

- Serwer nasłuchuje na 172.21.31.2:8080
- Interfejs sieciowy dla dockera: z31_network

## Testowanie

### Wysyłanie datagramów z przyrastającą wielkością

Test został przeprowadzany poprzez uruchomienie serwera i klienta poprzez polecenie `TASK=loop docker compose up --build --no-log-prefix > data.txt 2>&1`. Wynik działania został przekierowany do pliku `data.txt` w celu ułatwienia stworzenia wykresu na podstawie danych. Opcja `--no-log-prefix` została użyta aby ograniczyć logi przeszkadzające w wydobyciu danych do wykresu.

W przeprowadzonym teście zaczynając od wielkości bufora 100B zwiększamy go o 100B w każdej iteracji, aż do momentu gdzie nie powiedzie się wysłanie wiadomości i odebranie odpowiedzi.

Wykres uzyskany na podstawie testu na serwerze bigubu:
![wykres](wykres.png)

Maksymalny rozmiar wysłanego i otrzymanego pakietu to 65500B

```bash
65500;65508;2412.000000
Error in send and recieve
Ending client...
Error sending data: Message too long
Error when sending message: Invalid argument
```

### Eksperymentalne sprawdzenie maksymalnego rozmiaru datagramu

Test został przeprowadzony uruchamiając klient i serwer przez polecenie `TASK=loop BUF=65500 INCR=1 docker compose up --build`, przy zmienianiu parametru BUF. Program został uruchomiony zaczynając od wielkości bufora = 65500, gdyż był to największy poprawnie odebrany datagram przy testowaniu w pętli. Parametr incr = 1 sprawia, że będzie wielkość bufora będzie się zwiększala o 1B w każdej iteracji.

Wynik uzyskany testując lokalnie:

```bash
z31_client  | Connected to server 172.21.31.2:8080
z31_client  | Payload size;Datagram size;Delta time
z31_client  | 65500;65508;1531.000000
z31_client  | 65501;65509;1320.000000
z31_client  | 65502;65510;1862.000000
z31_client  | 65503;65511;1596.000000
z31_client  | 65504;65512;1547.000000
z31_client  | 65505;65513;1746.000000
z31_client  | 65506;65514;1835.000000
z31_client  | 65507;65515;2126.000000
z31_client  | Error in send and recieve
z31_client  | Ending client...
z31_client  | Error sending data: Message too long
z31_client  | Error when sending message: Invalid argument
```

Największy rozmiar bufora, dla którego otrzymano poprawną odpowiedź od serwera to: 65507 (rozmiar datagramu: 65515). Ta wielkość wynika z maksymalnej wielkości pakietu IPv4, która jest ograniczona wielkością pola `Total Length` pakietu IPv4. Pole to ma 16 bitów, przez to największy rozmiar pakietu to 65535. Nagłówek pakietu IPv4 sam w sobie zajmuje conajmniej 20B, co pozostawia maksymalnie 65515 na datagram UDP. Nagłówek datagramu UDP zajmuje z kolei 8B, co pozostawia 65507 na wiadomość.

Wynik uzyskany testując na bigubu:

```bash
z31_client  | Connected to server 172.21.31.2:8080
z31_client  | Payload size;Datagram size;Delta time
z31_client  | 65500;65508;2648.000000
z31_client  | 65501;65509;2375.000000
z31_client  | 65502;65510;2542.000000
z31_client  | 65503;65511;2414.000000
z31_client  | 65504;65512;2310.000000
z31_client  | 65505;65513;2547.000000
z31_client  | 65506;65514;2164.000000
z31_client  | 65507;65515;2121.000000
z31_client  | Error in send and recieve
z31_client  | Ending client...
z31_client  | Error sending data: Message too long
z31_client  | Error when sending message: Invalid argument
```

Otrzymane wyniki na serwerze bigubu, dotyczące maksymalnego rozmiaru bufora są takie same jak przy testowaniu lokalnym.

Wynik został zweryfikowany ponownie wysyłając pakiety o wielkościach bufora 65507B i 65508B przy użyciu polecenia `TASK=single BUF=65500 docker compose up --build`

```bash
TASK=single BUF=65507 docker compose up --build
```

```bash
z31_client  | Connected to server 172.21.31.2:8080
z31_client  | Received valid response for payload: 65507 B, datagram 65515 B
z31_client  | Response time: 3450.000000
z31_client  | Ending client...
```

```bash
TASK=single BUF=65508 docker compose up --build
```

```bash
z31_client  | Connected to server 172.21.31.2:8080
z31_client  | Error in send and recieve
z31_client  | Ending client...
z31_client  | Error sending data: Message too long
z31_client  | Error when sending message: Invalid argument
```
