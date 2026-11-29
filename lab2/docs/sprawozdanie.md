# Sprawozdanie PSI LAB 1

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

## Napotkane problemy

Nie natrafiliśmy na żadne problemy podczas wykonywania zadania

## Opis konfiguracji testowej

- Serwer nasłuchuje na 172.21.31.2:8080
- Interfejs sieciowy dla dockera: z31_network

## Opis testowania

### Opis testów
