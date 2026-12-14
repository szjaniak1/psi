# Sprawozdanie: Strategia ewolucyjna $(1 + 1)$ dla problemu otwartego komiwojażera (Open TSP / Najkrótsza ścieżka Hamiltona)

> **Repozytorium projektu:** Kod źródłowy oraz zestawy danych testowych znajdują się w repozytorium [https://github.com/szjaniak1/psi](https://github.com/szjaniak1/psi) (katalog [`prob3/`](https://github.com/szjaniak1/psi/tree/main/prob3)).

## 1. Cel ćwiczenia
Celem ćwiczenia była implementacja oraz analiza działania prostego algorytmu ewolucyjnego opartego na **strategii ewolucyjnej $(1 + 1)$** (ang. *(1+1) Evolutionary Algorithm / Strategy*) zastosowanego do problemu optymalizacji kombinatorycznej – wyznaczenia najkrótszej otwartej ścieżki odwiedzającej każde z $n$ miast dokładnie raz (wariant problemu komiwojażera bez krawędzi powrotnej, ang. *Open Traveling Salesperson Problem / Shortest Hamiltonian Path*).

---

## 2. Opis zaimplementowanego algorytmu

Zaimplementowany w pliku [`main.cpp`](https://github.com/szjaniak1/psi/blob/main/prob3/main.cpp) algorytm rozwiązuje problem dla pełnego grafu nieskierowanego o $n$ wierzchołkach (`NO_CITIES`) i symetrycznej macierzy odległości `distances[a][b]` (statyczna tablica `2005 x 2005`).

### 2.1. Reprezentacja osobnika
Osobnik (rozwiązanie kandydujące) jest reprezentowany jako permutacja indeksów miast w postaci wektora `std::vector<uint32_t>` o długości $n$, gdzie kolejne elementy $[c_0, c_1, \dots, c_{n-1}]$ określają kolejność odwiedzania miast.

Funkcja celu (przystosowania), minimalizowana przez algorytm, odpowiada sumie długości kolejnych odcinków trasy (`calculate_dist`):
$$f(c) = \sum_{i=1}^{n-1} d(c_{i-1}, c_i)$$
gdzie $d(u, v)$ oznacza odległość między miastem $u$ a miastem $v$.

### 2.2. Schemat działania (wielokrotny start + strategia $(1+1)$)
Dla każdego zestawu testowego algorytm wykonuje **$X$ niezależnych uruchomień (restartów)** (`MAX_NEW_GENERATIONS`), a w każdym z nich przeprowadza **$T = 10^6 \cdot n$ iteracji** (`MUTATION_LIMIT * NO_CITIES`) strategii $(1+1)$:

1. **Inicjalizacja (`generate_random_generation`)**:
   Wektor jest wypełniany wartościami $0, 1, \dots, n-1$ za pomocą `std::iota`, a następnie losowo tasowany (`std::shuffle`) z użyciem 64-bitowego generatora Mersenne Twister (`std::mt19937_64`). Po wygenerowaniu permutacji obliczana jest jej długość początkowa `curr_dist`.
2. **Mutacja przez zamianę dwóch miast (2-swap)**:
   W każdej z $T$ iteracji losowane są dwa różne indeksy pozycji w permutacji: `mutation_from` oraz `mutation_to` ($\text{mutation\_from} < \text{mutation\_to}$).
3. **Inkrementalna ewaluacja i selekcja $(1 + 1)$**:
   Nowa długość trasy `new_dist` jest wyliczana w czasie stałym $O(1)$ poprzez odjęcie usuniętych krawędzi i dodanie nowych krawędzi incydentnych z zamienianymi miastami:
   - lewy sąsiad pozycji `mutation_from` (jeśli `mutation_from > 0`),
   - prawy sąsiad pozycji `mutation_to` (jeśli `mutation_to < n - 1`),
   - krawędzie wewnętrzne przy `mutation_from + 1` oraz `mutation_to - 1` wyłącznie wtedy, gdy pozycje nie sąsiadują bezpośrednio (`mutation_to > mutation_from + 1`) – zapobiega to podwójnemu odjęciu wspólnej krawędzi łączącej sąsiednie miasta.

   Zamiana elementów `swap(curr_generation[mutation_from], curr_generation[mutation_to])` oraz aktualizacja `curr_dist = new_dist` następuje tylko wtedy, gdy rozwiązanie nie ulega pogorszeniu (`new_dist <= curr_dist`).
4. **Aktualizacja wyniku globalnego**:
   Po zakończeniu $T$ iteracji długość końcowej trasy jest ponownie wyliczana dokładnie przez `calculate_dist(curr_generation)` (eliminacja ewentualnego dryfu zmiennoprzecinkowego) i służy do aktualizacji najlepszego wyniku `shortest_dist` spośród $X$ restartów.

---

## 3. Zestawy danych testowych

W katalogu [`data/`](https://github.com/szjaniak1/psi/tree/main/prob3/data) znajduje się 5 zestawów testowych o rosnącej liczbie miast i zróżnicowanej geometrii. Format każdego pliku wejściowego to:
```
n X
a_0 b_0 d_0
...
```
gdzie podawane są wszystkie $\frac{n(n-1)}{2}$ par miast wraz z odległościami.

| Plik testowy | Liczba miast ($n$) | Liczba krawędzi | Liczba restartów ($X$) | Liczba iteracji ($T = 10^6 \cdot n$) | Zakres odległości $[d_{\min}, d_{\max}]$ | Optimum dokładne |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| [`data/1.in`](https://github.com/szjaniak1/psi/blob/main/prob3/data/1.in) | 5 | 10 | 5 | $5 \times 10^6$ | $[2{,}62,\; 17{,}00]$ | 22.11 |
| [`data/2.in`](https://github.com/szjaniak1/psi/blob/main/prob3/data/2.in) | 10 | 45 | 5 | $10 \times 10^6$ | $[2{,}00,\; 18{,}00]$ | 18.00 |
| [`data/3.in`](https://github.com/szjaniak1/psi/blob/main/prob3/data/3.in) | 15 | 105 | 5 | $15 \times 10^6$ | $[4{,}16,\; 19{,}89]$ | 58.21 |
| [`data/4.in`](https://github.com/szjaniak1/psi/blob/main/prob3/data/4.in) | 30 | 435 | 3 | $30 \times 10^6$ | $[4{,}84,\; 104{,}48]$ | — |
| [`data/5.in`](https://github.com/szjaniak1/psi/blob/main/prob3/data/5.in) | 50 | 1225 | 2 | $50 \times 10^6$ | $[1{,}03,\; 99{,}99]$ | — |

Charakterystyka zbiorów:

- **`1.in`** – bardzo mała instancja (5 losowych punktów w 2D, $5! = 120$ permutacji), umożliwiająca łatwe porównanie z dokładnym rozwiązaniem (algorytm Held–Karpa: `22.11`).
- **`2.in`** – 10 miast leżących na prostej w punktach $0, 2, 4, \dots, 18$ z przetasowanymi indeksami; optymalna trasa prowadzi monotonicznie przez wszystkie punkty i ma długość dokładnie `18.00`.
- **`3.in`** – 15 miast rozmieszczonych równomiernie na okręgu o promieniu $R = 10$ (przetasowane indeksy); optymalna ścieżka otwarta omija jeden łuk okręgu i ma długość $14 \cdot 2 R \sin(\pi/15) \approx 58{,}21$.
- **`4.in`** – średnia instancja euklidesowa (30 losowych punktów w kwadracie $[0, 100]^2$, przestrzeń $30! \approx 2{,}65 \times 10^{32}$ permutacji).
- **`5.in`** – duża instancja niemetryczna (50 miast, losowe symetryczne wagi krawędzi z przedziału $[1, 100]$, przestrzeń $50! \approx 3{,}04 \times 10^{64}$ stanów).

---

## 4. Wyniki eksperymentów

Ze względu na stochastyczny charakter algorytmu wykonano 5 niezależnych uruchomień programu. Poniższa tabela przedstawia uzyskane najkrótsze trasy (`shortest_dist`) w poszczególnych próbach:

| Plik testowy | Próba 1 | Próba 2 | Próba 3 | Próba 4 | Próba 5 | Średnia | Najlepsza próba | Optimum dokładne |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `data/1.in` | 22.11 | 22.11 | 22.11 | 22.11 | 22.11 | **22.11** | 22.11 | 22.11 |
| `data/2.in` | 18.00 | 18.00 | 18.00 | 18.00 | 18.00 | **18.00** | 18.00 | 18.00 |
| `data/3.in` | 71.38 | 58.21 | 58.21 | 58.21 | 58.21 | **60.84** | 58.21 | 58.21 |
| `data/4.in` | 491.09 | 559.11 | 544.68 | 522.50 | 563.30 | **536.14** | 491.09 | — |
| `data/5.in` | 531.50 | 628.64 | 530.81 | 529.58 | 545.01 | **553.11** | 529.58 | — |

Przykładowe wyjście programu z pojedynczego uruchomienia (Próba 2):
```text
shortest found dist for data/2.in: 18.00
shortest found dist for data/1.in: 22.11
shortest found dist for data/4.in: 559.11
shortest found dist for data/3.in: 58.21
shortest found dist for data/5.in: 628.64
```

---

## 5. Analiza wyników i obserwacje

1. **Zbieżność do optimum na małych i ustrukturyzowanych instancjach (`1.in`–`3.in`)**:
   - Dla `1.in` ($n=5$) i `2.in` ($n=10$) algorytm znalazł dokładne optimum globalne (`22.11` i `18.00`) w **5 na 5** uruchomień.
   - Dla `3.in` ($n=15$) dokładne optimum (`58.21`) zostało osiągnięte w **4 na 5** uruchomień, natomiast w Próbie 1 wszystkie 5 restartów utknęło w słabszym optimum lokalnym (`71.38`).

2. **Ograniczenia operatora zamiany dwóch miast (2-swap) i utykanie w minimach lokalnych**:
   W zaimplementowanym algorytmie jedyną operacją mutacji jest zamiana miejscami dwóch pojedynczych miast (`swap`), bez możliwości odwrócenia całego podciągu (tzw. **2-opt**).
   - Na instancji `3.in` (miasta na okręgu) oraz `4.in` (płaszczyzna 2D) pojedyncza zamiana dwóch punktów w sytuacji, gdy fragment trasy jest „przekrzyżowany” lub odwrócony, często **tymczasowo wydłuża** trasę, zanim kolejne zamiany mogłyby ją rozplątać. Ponieważ strategia $(1+1)$ odrzuca ruchy pogarszające wynik (`new_dist <= curr_dist`), algorytm zatrzymuje się w minimach lokalnych.
   - Skutkuje to dużym rozrzutem wyników dla większych instancji: dla `4.in` ($n=30, X=3$) wyniki wahają się od `491.09` do `563.30`, a dla `5.in` ($n=50, X=2$) od `529.58` do `628.64`.

3. **Poprawność inkrementalnej aktualizacji dystansu i złożoność obliczeniowa**:
   - Inicjalizacja losowej permutacji i obliczenie jej początkowej długości zajmuje $O(n)$.
   - Każda mutacja jest oceniana w czasie stałym **$O(1)$** (poprzez korektę maksymalnie 4 krawędzi dla indeksów niebędących w bezpośrednim sąsiedztwie oraz 2 krawędzi zewnętrznych dla indeksów sąsiednich), bez konieczności przeliczania całej ścieżki w czasie $O(n)$.
   - Całkowita złożoność czasowa dla zestawu danych wynosi $O(X \cdot T) = O(X \cdot n \cdot 10^6)$, natomiast złożoność pamięciowa wynika głównie ze statycznej macierzy sąsiedztwa `distances[2005][2005]` ($\approx 32\text{ MB}$).

---

## 6. Wnioski

1. Strategia ewolucyjna $(1 + 1)$ z wielokrotnym startem i operatorem 2-swap dobrze radzi sobie z małymi instancjami problemu otwartego komiwojażera ($n \le 15$), osiągając dokładne optimum w większości uruchomień.
2. Inkrementalna aktualizacja funkcji celu w czasie $O(1)$ pozwala wykonać dziesiątki milionów mutacji w kilka sekund, jednak wymaga osobnego traktowania zamian sąsiednich elementów (`mutation_to == mutation_from + 1`) oraz końcowej weryfikacji funkcją `calculate_dist` dla uniknięcia błędów zaokrągleń.
3. Dla większych instancji ($n \ge 30$) sama zamiana par miast w schemacie czysto zachłannym $(1+1)$ jest niewystarczająca ze względu na liczne minima lokalne. Znaczną poprawę jakości rozwiązań przyniosłoby zastosowanie operatora **2-opt** (odwracanie fragmentu permutacji), zwiększenie liczby restartów $X$ lub wprowadzenie mechanizmów dopuszczających chwilowe pogorszenie trasy (np. symulowane wyżarzanie).
