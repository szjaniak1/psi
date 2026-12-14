# Sprawozdanie: Strategia ewolucyjna (1 + 1) dla problemu podzbioru o zadanej sumie wag (Subset Sum / 0-1 Knapsack)

> **Repozytorium projektu:** Kod źródłowy oraz zestawy danych testowych znajdują się w repozytorium [https://github.com/szjaniak1/psi](https://github.com/szjaniak1/psi) (katalog [`prob1/`](https://github.com/szjaniak1/psi/tree/main/prob1)).

## 1. Cel ćwiczenia
Celem ćwiczenia była implementacja oraz analiza działania prostego algorytmu ewolucyjnego opartego na **strategii ewolucyjnej $(1 + 1)$** (ang. *(1+1) Evolutionary Algorithm / Strategy*) zastosowanego do problemu optymalizacji kombinatorycznej – wyboru podzbioru elementów o sumarycznej wadze jak najbliższej zadanej pojemności maksymalnej $W_{\max}$ (wariant problemu plecakowego / problemu sumy podzbioru – *Subset Sum Problem*).

---

## 2. Opis zaimplementowanego algorytmu

Zaimplementowany w pliku [`main.cpp`](https://github.com/szjaniak1/psi/blob/main/prob1/main.cpp) algorytm rozwiązuje problem dla zbioru $n$ elementów o wagach $w = [w_0, w_1, \dots, w_{n-1}]$ oraz dopuszczalnej wagi maksymalnej `MAX_WEIGHT`.

### 2.1. Reprezentacja osobnika
Osobnik (rozwiązanie kandydujące) jest reprezentowany binarnie za pomocą struktury `std::bitset<10000>`, gdzie $i$-ty bit ($i \in \{0, \dots, n-1\}$) określa przynależność elementu do wybranego podzbioru:

- `1` – element $i$-ty znajduje się w podzbiorze,
- `0` – element $i$-ty nie znajduje się w podzbiorze.

Funkcja celu (przystosowania) odpowiada sumie wag wybranych elementów:
$$f(x) = \sum_{i=0}^{n-1} x_i \cdot w_i$$
przy ograniczeniu $f(x) \le W_{\max}$.

### 2.2. Schemat działania (wielokrotny start + strategia $(1+1)$)
Dla każdego zestawu testowego algorytm wykonuje **$X$ niezależnych uruchomień (restartów)**, a w każdym z nich przeprowadza **$T$ iteracji (pokoleń)** strategii $(1+1)$:

1. **Inicjalizacja (`generate_random_generation`)**:
   Losowany jest początkowy wektor bitowy o długości $n$ przy użyciu 64-bitowego generatora pseudolosowego Mersenne Twister (`std::mt19937_64`), po czym obliczana jest jego łączna waga `curr_weight`.
2. **Mutacja punktowa (1-bit flip)**:
   W każdej z $T$ iteracji losowany jest pojedynczy indeks bitu $\text{mutation} \in \{0, \dots, n-1\}$.
3. **Selekcja $(1 + 1)$**:
   Potomek powstaje przez zanegowanie wylosowanego bitu i zastępuje rodzica wyłącznie wtedy, gdy poprawia stan rozwiązania:
   - **Gdy bit ma wartość `0` (próba dodania przedmiotu)**: przedmiot jest dodawany, jeśli nowa waga nie przekracza dopuszczalnego limitu (`new_weight <= MAX_WEIGHT`). Zwiększa to sumaryczną wagę i przybliża rozwiązanie do optimum.
   - **Gdy bit ma wartość `1` (próba usunięcia przedmiotu)**: przedmiot jest usuwany tylko wtedy, gdy aktualne rozwiązanie jest niedopuszczalne (`curr_weight > MAX_WEIGHT`). Pozwala to „naprawić" osobnika wylosowanego na starcie, którego początkowa waga przekraczała limit.
4. **Aktualizacja wyniku globalnego**:
   Po zakończeniu $T$ iteracji sprawdzany jest warunek dopuszczalności (`curr_weight <= MAX_WEIGHT`) i aktualizowana jest najlepsza znaleziona waga `closest_weight` ze wszystkich $X$ prób.

---

## 3. Zestawy danych testowych

W katalogu [`data/`](https://github.com/szjaniak1/psi/tree/main/prob1/data) znajduje się 5 zestawów testowych o rosnącej złożoności i różnej charakterystyce rozkładu wag. Format każdego pliku wejściowego to:
```
n X T MAX_WEIGHT
w_0 w_1 ... w_{n-1}
```

| Plik testowy | Liczba elementów ($n$) | Liczba restartów ($X$) | Liczba iteracji ($T$) | Limit wagi (`MAX_WEIGHT`) | Suma wszystkich wag | Optimum dokładne ($\le W_{\max}$) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| [`data/1.in`](https://github.com/szjaniak1/psi/blob/main/prob1/data/1.in) | 5 | 10 | 20 | 20.00 | 31.31 | 18.76 |
| [`data/2_exact_fit.in`](https://github.com/szjaniak1/psi/blob/main/prob1/data/2_exact_fit.in) | 10 | 50 | 100 | 50.00 | 81.00 | 50.00 |
| [`data/3_medium.in`](https://github.com/szjaniak1/psi/blob/main/prob1/data/3_medium.in) | 25 | 100 | 500 | 100.00 | 232.46 | 100.00 |
| [`data/4_heavy_and_light.in`](https://github.com/szjaniak1/psi/blob/main/prob1/data/4_heavy_and_light.in) | 15 | 80 | 300 | 45.00 | 239.90 | 45.00 |
| [`data/5_large.in`](https://github.com/szjaniak1/psi/blob/main/prob1/data/5_large.in) | 50 | 200 | 1500 | 250.00 | 652.10 | 250.00 |

Charakterystyka zbiorów:

- **`1.in`** – bardzo mały zbiór testowy ($2^5 = 32$ podzbiory), w którym nie istnieje podzbiór dający dokładnie 20.00 (najlepszy możliwy wynik to $3.22 + 15.22 + 0.32 = 18.76$).
- **`2_exact_fit.in`** – mały zbiór (10 elementów), zaprojektowany tak, aby możliwe było idealne dopasowanie do limitu 50.00.
- **`3_medium.in`** – średni zbiór (25 elementów, ponad $3{,}3 \times 10^7$ możliwych podzbiorów) z wagami podanymi z dokładnością do części setnych.
- **`4_heavy_and_light.in`** – zbiór o silnie bimodalnym rozkładzie wag: zawiera kilka bardzo ciężkich elementów (np. $42.10, 38.75, 35.20$) oraz zestaw bardzo lekkich elementów ($0.40 - 4.85$), które pozwalają dopełnić wagę po wybraniu dużego elementu.
- **`5_large.in`** – duży zbiór ($n = 50$, przestrzeń poszukiwań liczy $2^{50} \approx 1{,}12 \times 10^{15}$ stanów).

---

## 4. Wyniki eksperymentów

Ze względu na stochastyczny charakter algorytmu wykonano 5 niezależnych uruchomień programu. Poniższa tabela przedstawia uzyskane przybliżenia (`closest_weight`) w poszczególnych próbach:

| Plik testowy | Limit `MAX_WEIGHT` | Próba 1 | Próba 2 | Próba 3 | Próba 4 | Próba 5 | Średnia | Optimum dokładne |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `data/1.in` | 20.00 | 18.76 | 18.76 | 18.76 | 17.66 | 18.76 | **18.54** | 18.76 |
| `data/2_exact_fit.in` | 50.00 | 49.80 | 50.00 | 50.00 | 50.00 | 50.00 | **49.96** | 50.00 |
| `data/3_medium.in` | 100.00 | 99.98 | 100.00 | 100.00 | 100.00 | 100.00 | **100.00** | 100.00 |
| `data/4_heavy_and_light.in` | 45.00 | 45.00 | 45.00 | 45.00 | 44.95 | 45.00 | **44.99** | 45.00 |
| `data/5_large.in` | 250.00 | 250.00 | 250.00 | 250.00 | 250.00 | 250.00 | **250.00** | 250.00 |

Przykładowe wyjście programu z pojedynczego uruchomienia:
```text
best aproximation for data/2_exact_fit.in: 50.00
best aproximation for data/1.in: 18.76
best aproximation for data/4_heavy_and_light.in: 45.00
best aproximation for data/3_medium.in: 100.00
best aproximation for data/5_large.in: 250.00
```

---

## 5. Analiza wyników i obserwacje

1. **Wysoka skuteczność i zbieżność do optimum globalnego**:
   W zdecydowanej większości uruchomień algorytm znajduje dokładne optimum globalne dla wszystkich pięciu zestawów danych (`18.76`, `50.00`, `100.00`, `45.00` oraz `250.00`). Nawet dla największej instancji (`5_large.in`, gdzie pełny przegląd wymagałby sprawdzenia $2^{50} \approx 1{,}12 \times 10^{15}$ kombinacji), wykonanie $X \cdot T = 200 \times 1500 = 300\,000$ prostych operacji mutacji pozwala w ułamku sekundy znaleźć rozwiązanie o maksymalnej możliwej wadze `250.00`.

2. **Problem utknięcia w optimum lokalnym i rola wielokrotnego startu ($X$)**:
   W zaimplementowanej strategii $(1+1)$, gdy waga osobnika spełnia już warunek `curr_weight <= MAX_WEIGHT`, algorytm **nigdy nie usuwa** już wybranych elementów (warunek w linii 65: `if (curr_weight > MAX_WEIGHT)` blokuje wyłączanie bitów w dopuszczalnych rozwiązaniach). Oznacza to, że po zejściu poniżej `MAX_WEIGHT` algorytm działa zachłannie – może jedynie dokładać brakujące elementy.
   - Z tego powodu pojedynczy przebieg ($T$ iteracji) łatwo utyka w **optimum lokalnym**, z którego nie da się wyjść pojedynczą mutacją bez wcześniejszego usunięcia innego przedmiotu (widać to np. w Próbie 4 dla `1.in`, gdzie przy małej liczbie restartów $X=10$ najlepszym wylosowanym optimum lokalnym okazało się `17.66` zamiast `18.76`).
   - Zastosowanie odpowiednio dużej liczby niezależnych restartów $X$ z losowych punktów początkowych skutecznie kompensuje brak możliwości wyjścia z optimum lokalnego w pojedynczym przebiegu.

3. **Złożoność obliczeniowa i pamięciowa**:
   - Inicjalizacja losowego osobnika oraz obliczenie jego początkowej wagi dla $n$ elementów zajmuje $O(n)$.
   - Pojedyncza iteracja mutacji wykonywana jest w czasie stałym $O(1)$ dzięki inkrementalnej aktualizacji wagi (`curr_weight + weights[mutation]` lub `curr_weight - weights[mutation]`) oraz operacjom bitowym na `std::bitset`.
   - Całkowita złożoność czasowa dla jednego zestawu danych wynosi $O(X \cdot (n + T))$, co jest wykładniczo szybsze od dokładnego przeglądu zupełnego $O(2^n)$.

---

## 6. Wnioski

1. Strategia ewolucyjna $(1 + 1)$ z wielokrotnym startem jest prostą w implementacji i bardzo wydajną heurystyką dla problemu sumy podzbioru (Subset Sum), pozwalającą błyskawicznie uzyskiwać rozwiązania optymalne lub bardzo bliskie optymalnym nawet dla przestrzeni rzędu $2^{50}$.
2. Ograniczenie mutacji wyłącznie do zmiany jednego bitu (1-bit flip) bez możliwości pogorszenia funkcji celu sprawia, że pojedyncza trajektoria szybko zbiega do optimum lokalnego. Kluczowe dla jakości wyniku jest wówczas powtarzanie procesu dla wielu losowych populacji początkowych ($X$) lub ewentualne rozszerzenie algorytmu o mutacje wielobitowe (np. z prawdopodobieństwem $p = 1/n$ dla każdego bitu), które pozwalają na jednoczesną wymianę elementów w podzbiorze.
