# PSI 26Z

Repozytorium jest podzielone na podfoldery, jeden na każde laboratorium.

## Laboratorium 1

Laboratorium 1 zawiera wewnątrz siebie dwa folder: `server` i `client`, oraz plik `docker-compose.yml`. Każdy z podfolderów posiada `Dockerfile`, `Makefile` oraz pliki źródłowe.

### Sprawozdanie

Sprawozdanie do laboratorium 1 znajduje się w katalogu [lab1/docs](lab1/docs/). Jest ona zapisana w dwóch formatach [md](lab1/docs/sprawozdanie.md) i [pdf](lab1/docs/sprawozdanie.pdf). Plik pdf jest generowany z pliku md, więc zawierają one identyczną treść.

## Laboratorium 2

Zdecydowaliśmy się stworzyć serwer w pythonie i klienta w C. Laboratorium 2 zawiera wewnątrz siebie dwa foldery: `server` i `client`, oraz plik `docker-compose.yml`. Każdy z podfolderów posiada `Dockerfile` i pliki źródłowe, a klient zawiera dodatkowo `Makefile`.

### Sprawozdanie

Sprawozdanie do laboratorium 1 znajduje się w katalogu [lab2/docs](lab2/docs/). Jest ono zapisane w dwóch formatach [md](lab1/docs/sprawozdanie.md) i [pdf](lab1/docs/sprawozdanie.pdf). Plik pdf jest generowany z pliku md, więc zawierają one identyczną treść.

## Instrukcje

### Laboratorium 1

Aby uruchomić program do laboratorium 1 wystarczy wejść do folderu odpowiedniego laboratorium i wpisać:

```bash
docker compose up --build
```

```bash
cd lab1 && docker compose up --build
```

### Laboratorium 2

Sposób uruchamiania programu do laboratorium 2 zależy od rodzaju zadania jakie chcemy wykonać. Najpierw należy wejść do folderu lab2.

Aby uruchomić pętle zwiększającą stopniowo wielkość wysyłanego datagramu:

#### Linux

```bash
TASK=loop docker compose up --build
```

#### Windows (używając Powershell)

```bash
$env:TASK="loop"
docker compose up --build
```

Aby uruchomić wysyłanie pojedynczego pakietu o zadanej wielkości payloadu (poniżej zadana wielkość to 200):

#### Linux

```bash
TASK=single BUF=200 docker compose up --build
```

#### Windows (używając Powershella)

```bash
$env:TASK="single"
$env:BUF="200"
docker compose up --build
```

#### Parametry wywołania

W przypadku braku podania argumentu `TASK` zostanie uruchomione zadanie wysyłające pojedynczy pakiet (`single`). Do uruchomienia kontenera można przekazać argumenty TASK, BUF, INCR, IP i PORT.

| Parametr |                            loop                            |                                     single |
| :------- | :--------------------------------------------------------: | -----------------------------------------: |
| TASK     | "loop" - wywołanie pętli zwiększającej wielkość datagramów | "single" - wysłanie pojedynczego datagramu |
| BUF      |              rozmiar bufora na początku pętli              |                rozmiar bufora w datagramie |
| INCR     |           wielkość o jaką zwiekszany jest bufor            |                           nie ma znaczenia |
| IP       |                          adres ip                          |                                   adres ip |
| PORT     |                            port                            |                                       port |

Przykłady:

```bash
BUF=300 IP=172.21.31.2 PORT=8080 docker compose up --build
TASK="loop" BUF=100 INCR=50 docker compose up --build
TASK="single" BUF=5000 PORT=8080 docker compose up --build
```
