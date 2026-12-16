# Sprawozdanie Wstępne PSI Projekt

## Skład zespołu

- **Szymon Mucha**
- Norbert Drabiński
- Wiktoria Parzych

## Wersja i data ostatniej edycji

- Wersja: 1.1.0
- Data ostatniej edycji: 16.12.2026

## Treść zadania

Celem projektu jest zaprojektowanie oraz implementacja szyfrowanego
protokołu opartego na protokole TCP, tzw. mini TLS w języku C.

Realizujemy wariant W2 – wykorzystanie mechanizmu mac-then-encrypt dla wysyłanych
szyfrowanych wiadomości jako mechanizm integralności i autentyczności.

## Struktura wiadomości

Wszystkie wiadomości będą miały następującą strukturę:
- Na początku wiadomości będzie pole message_id (int_8) informujące o typie wiadomości która jest wysyłana.
- Następnie będzie zawartość wiadomość w zależności od rodzaju wiadomości, która jest wysyłana.
- W przypadku wiadomości szyfrowanej na koniec wiaodmości zostanie wstawiony skrót SHA256 policzony z message_id i zawartości wiadomości.

### ClientHello
Pole message_id dla tej wiadomości jest równe 1.
W wiadomości będą wysłane informację dotyczące wymiany klucza przy użyciu algorytmu Diffiego-Hellmana:
- p - liczba pierwsza
- g - liczba całkowita w zakresie (1; p - 1)
- X - klucz publiczny klienta obliczony za pomocą X = g^x mod p. Gdzie x to liczba wygenerowana przez klienta z zakresu (1; p - 1).

### ServerHello
Pole message_id dla tej wiadomości jest równe 2.
- Y - klucz publiczny serwera obliczony analogiczne do klucza publicznego klienta, czyli Y = g^y mod p, gdzie y to liczba wygenerowana przez klienta z zakresu (1; p - 1).
- inactive_timeout - czas w milisekundach nieaktywności klienta(braku otrzymanych wiadomości) po których serwer zakończy tą sesję.

### EndSession
Pole message_id dla tej wiadomości jest równe 3.
- reason - powód zakończenia sesji wysłany jako int. Opis możliwych wartości:
    0 - przekroczono maksymalny czas nieaktywności.
    1 - nastąpiło zakończenie połączenia przez wiersze poleceń serwera.
    2 - nieznany powód.

### Wiadomość tekstowa od klienta
Pole message_id dla tej wiadomości jest równe 4.
W wiadomości, która będzie wysyłana przez klienta do serwera, będzie zawarty komunikat tekstowy. Struktura wiadomości: 
- text_length - długość wysłanej wiadomości. Długość zawiera również znak końca tekstu '\0'.
- text - treść wiadomości.

## Wymiana kluczy
Wymiana kluczy następuje po połączeniu się klienta z serwer. Pierwszy wiadomość wysyła klient z informacjami do ustalenia kluczy poprzez algorytm Diffiego-Hellmana, czyli wysyła on p, g i X opisane wyżej. Serwer powinnień poprawność otrzymanych wartości, a następnie odesłać w odpowiedzi Y. Klient po otrzymaniu odpowiedzi oblicza sekret, który będzie użyty następnie do szyfrowania wiadomości poprzez s=Y^x mod p. Serwer po wysłaniu wiadomości oblicza w analogiczny sposób sekret po swojej stronie s=X^y mod p. 

## Przykład wymiany kluczy z użyciem wiadomości
1. Klient tworzy połączenie z serwerem generuje wartości p=23 i g=5. Następnie generuje x=6 i liczy X=5^6 mod 23=8, po czym wysyła p=23, g=5 i X=5^6 na serwer
2. Serwer odczytuje wiadomość. Generuje y=15 i oblicza Y=5^15 mod 23=19.
3. Serwer oblicza sekret s=8^15 mod 23 = 2
4. Serwer wysyła klientowy Y
5. Klient oblicza sekret s=19^6 mod 23 = 2

## Szyfrowanie
Wiadomości będą szyfrowane poprzez funkcję XOR z sekretem. Gdy wiadomość będzie dłuższa niż sekret, sekret będzie cyklicznie powtarzany (używany ponownie) do momentu zaszyfrowania całej wiadomości.

## Realizacja integralności i autentyczności
Przy każdej wiadomości, która będzie szyfrowana na koniec wiadomości jest doklejany obliczony skrót sha256 z message_id i zawartości wiadomości. Po czym ta wiadomość jest szyfrowany. Przy odbiorze wiadomości odbiorca po odszyfrowaniu wiadomości musi obliczyć skrót wiadomości w identyczny sposób, czyli musi obciąć bajty o długości skrótu z końca wiadomości. Następnie z pozostałej części wiadomości obliczyć skrót. Po obliczeniu go porównać go z otrzymanym skrótem. Jeżeli skróty się nie zgadzają należy nie przetwarzać wiadomości i wypisać stosowną informajcę do konsoli.

## Scenariusze testów
- Zmodyfikowanie informacji wiadomości dotyczących wymiany kluczy. Np.: zmiana X w wysłanej wiadomości przez klienta. Po wymianie kluczy żadnej wiadomości nie powinno się udać poprawnie odszyfrować.
- Zmodyfikować zawartość w zaszyfrowanej wiadomości. Na konsoli strony odbierającej powinnień się pojawić komunikat w konsoli o złym skrócie wiadomości
- Zmodyfikować skrót w zaszyfrowanej wiadomości. Na konsoli strony odbierającej powinnień się pojawić komunikat w konsoli o złym skrócie wiadomości
- Sprawdzenie, czy przy kilku sekundowym opóźnieniu sieci komunikacja dalej działa
- Sprawdzenie, czy przy częściowej utracie pakietów komunikacja dalej działa