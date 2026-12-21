# Kacper – mechanika i logika gry

## Zakres obowiązków

Odpowiedzialność za mechanikę rozgrywki, działanie poszczególnych funkcji oraz zasady gry Football Clicker.

## Zadania do wykonania

- Przygotowanie klas odpowiedzialnych za logikę gry.
- Implementacja zdobywania trawy poprzez klikanie piłki.
- Zarządzanie ilością posiadanej trawy.
- Stworzenie systemu kupowania i otwierania paczek.
- Implementacja losowania kart piłkarzy.
- Wprowadzenie różnych poziomów rzadkości kart.
- Zarządzanie kolekcją zdobytych kart.
- Obsługa powtarzających się kart.
- Sprawdzanie warunku zakończenia gry.
- Implementacja resetowania rozgrywki.
- Integracja mechaniki z interfejsem graficznym i bazą danych.
- Testowanie logiki gry oraz poprawianie błędów.

## Planowane pliki

- `src/Game.cpp`
- `src/Card.cpp`
- `../include/Game.hpp`
- `include/Card.h`

## Branch

`feature/game`

## Integracja mechaniki

Utwórz `Game game(cards)`, przekazując katalog kart pobrany z bazy jako
`std::vector<Card>`. Każda karta musi mieć unikalne ID. Ten sam katalog
powinien być dostępny podczas przywracania zapisu.

### Dla Stanleya

- Kliknięcie piłki wywołuje `clickBall()`. Saldo zwraca `getGrass()`.
- Cena paczki to `Game::packPrice`. `buyPack()` zwraca `true` po zakupie, a `getUnopenedPacks()` zwraca liczbę zamkniętych paczek.
- `openPack()` zwraca opcjonalny `PackResult`. Jeśli wynik istnieje, zawiera kartę i flagę `isDuplicate`. Pusty wynik oznacza, że paczka nie została otwarta.
- `getCards()` zwraca katalog, a `getProgress().collectedCardIds` podaje ID zdobytych kart. `isWon()` pozwala pokazać ekran zwycięstwa, a `reset()` rozpoczyna nową grę.

### Dla Jakuba

- `getProgress()` zwraca ilość trawy, liczbę zamkniętych paczek i listę unikalnych ID zdobytych kart.
- Po wczytaniu katalogu wywołaj `restoreProgress(savedProgress)`. Metoda zwraca `false` dla ujemnych liczników oraz nieznanych lub powtórzonych ID. W takim przypadku bieżący postęp pozostaje bez zmian.
- Po `reset()` można zapisać świeży stan zwrócony przez `getProgress()`. Stan zwycięstwa wynika z kolekcji.

Paczka kosztuje 10 jednostek trawy i daje jedną kartę. Robocze wagi
rzadkości to 70 dla Common, 25 dla Rare i 5 dla Legendary. Losowanie
uwzględnia tylko rzadkości obecne w katalogu. Duplikat zużywa paczkę
i nie zwiększa liczby kart w kolekcji.
