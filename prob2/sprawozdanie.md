# Sprawozdanie: Strategia ewolucyjna $(1 + 1)$ dla problemu przydziału zadań do procesorów (Job Scheduling)

> **Repozytorium projektu:** Kod źródłowy oraz zestawy danych testowych znajdują się w repozytorium [https://github.com/szjaniak1/psi](https://github.com/szjaniak1/psi) (katalog [`prob2/`](https://github.com/szjaniak1/psi/tree/main/prob2)).

## 1. Cel ćwiczenia
Celem ćwiczenia była implementacja oraz analiza działania prostego algorytmu ewolucyjnego opartego na **strategii ewolucyjnej $(1 + 1)$** (ang. *(1+1) Evolutionary Algorithm / Strategy*) zastosowanego do problemu optymalizacji kombinatorycznej – minimalizacji łącznego czasu wykonania $n$ niezależnych zadań przydzielonych do $m$ równoległych procesorów o różnych współczynnikach wydajności.

---

## 2. Opis zaimplementowanego algorytmu

Zaimplementowany w pliku [`main.cpp`](https://github.com/szjaniak1/psi/blob/main/prob2/main.cpp) algorytm rozwiązuje problem dla $n$ zadań (`NO_JOBS`) o bazowych czasach trwania $t = [t_0, t_1, \dots, t_{n-1}]$ (`job_times`) oraz $m$ procesorów (`NO_PROC`) o współczynnikach czasu wykonania $c = [c_0, c_1, \dots, c_{m-1}]$ (`proc_coef`).

### 2.1. Reprezentacja osobnika
Osobnik (rozwiązanie kandydujące) jest reprezentowany za pomocą wektora `std::vector<uint32_t>` o długości $n$, gdzie $i$-ty element $p_i \in \{0, \dots, m-1\}$ określa indeks procesora przypisanego do $i$-tego zadania.

Funkcja celu (przystosowania), minimalizowana przez algorytm, odpowiada sumie ważonych czasów wykonania wszystkich zadań (`calculate_time`):
$$f(p) = \sum_{i=0}^{n-1} c_{p_i} \cdot t_i$$

Ponieważ zadania są od siebie niezależne i nie ma ograniczeń na pojemność procesorów, dokładne optimum globalne ma postać analityczną:
$$f_{\text{opt}} = \left(\min_{0 \le j < m} c_j\right) \cdot \sum_{i=0}^{n-1} t_i$$

### 2.2. Schemat działania (wielokrotny start + strategia $(1+1)$)
Dla każdego zestawu testowego algorytm wykonuje **$X$ niezależnych uruchomień (restartów)** (`MAX_NEW_GENERATIONS`), a w każdym z nich przeprowadza **$T = 10^6 \cdot n$ iteracji** (`MUTATION_LIMIT * NO_JOBS`) strategii $(1+1)$:

1. **Inicjalizacja (`generate_random_generation`)**:
   Dla każdego zadania losowany jest równomiernie indeks procesora z zakresu $[0, m-1]$ przy użyciu `std::uniform_int_distribution<uint32_t>` oraz 64-bitowego generatora pseudolosowego Mersenne Twister (`std::mt19937_64`), po czym obliczany jest początkowy czas `curr_time`.
2. **Mutacja punktowa (zmiana procesora dla jednego zadania)**:
   W każdej z $T$ iteracji losowany jest indeks zadania $\text{mutation} \in \{0, \dots, n-1\}$ oraz nowy indeks procesora $\text{new\_proc} \in \{0, \dots, m-1\}$.
3. **Inkrementalna ewaluacja i selekcja $(1 + 1)$**:
   Jeśli wylosowany procesor różni się od aktualnego (`curr_generation[mutation] != new_proc`), nowy czas wyliczany jest w czasie stałym $O(1)$:
   $$\text{new\_time} = \text{curr\_time} + c_{\text{new\_proc}} \cdot t_{\text{mutation}} - c_{p_{\text{mutation}}} \cdot t_{\text{mutation}}$$
   Potomek zastępuje rodzica wtedy i tylko wtedy, gdy rozwiązanie nie jest gorsze (`new_time <= curr_time`).
4. **Aktualizacja wyniku globalnego**:
   Po zakończeniu $T$ iteracji aktualizowany jest najlepszy znaleziony czas `shortest_time` spośród wszystkich $X$ prób.

---

## 3. Zestawy danych testowych

W katalogu [`data/`](https://github.com/szjaniak1/psi/tree/main/prob2/data) znajduje się 11 zestawów testowych o zróżnicowanej liczbie zadań, liczbie procesorów oraz rozkładzie współczynników i czasów wykonania. Format każdego pliku wejściowego to:
```
n m X
c_0 c_1 ... c_{m-1}
t_0 t_1 ... t_{n-1}
```

| Plik testowy | Liczba zadań ($n$) | Liczba procesorów ($m$) | Liczba restartów ($X$) | Zakres współczynników $[c_{\min}, c_{\max}]$ | Suma czasów zadań $\sum t_i$ | Optimum dokładne |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| [`data/1.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/1.in) | 20 | 5 | 10 | $[0{,}8000,\; 1{,}5000]$ | 245.10 | 196.08 |
| [`data/2.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/2.in) | 10 | 3 | 5 | $[0{,}5375,\; 1{,}4591]$ | 82.53 | 44.36 |
| [`data/3.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/3.in) | 50 | 8 | 10 | $[0{,}6123,\; 2{,}1379]$ | 1251.06 | 766.02 |
| [`data/4.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/4.in) | 30 | 50 | 10 | $[0{,}4299,\; 2{,}9936]$ | 671.25 | 288.57 |
| [`data/5.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/5.in) | 500 | 10 | 5 | $[0{,}6065,\; 1{,}4748]$ | 25382.73 | 15394.63 |
| [`data/6.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/6.in) | 2000 | 50 | 3 | $[0{,}5067,\; 2{,}9848]$ | 102065.70 | 51716.69 |
| [`data/7.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/7.in) | 5000 | 100 | 2 | $[0{,}5037,\; 2{,}9924]$ | 251503.49 | 126682.31 |
| [`data/8.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/8.in) | 10000 | 4 | 2 | $[1{,}1206,\; 1{,}4047]$ | 253431.67 | 283995.53 |
| [`data/9.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/9.in) | 100 | 20 | 5 | $[0{,}9533,\; 1{,}0423]$ | 2005.51 | 1911.85 |
| [`data/10.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/10.in) | 200 | 15 | 5 | $[0{,}6625,\; 4{,}6516]$ | 102662.63 | 68013.99 |
| [`data/11.in`](https://github.com/szjaniak1/psi/blob/main/prob2/data/11.in) | 25 | 1 | 3 | $[1{,}3500,\; 1{,}3500]$ | 741.58 | 1001.13 |

Charakterystyka zbiorów:

- **`1.in`–`3.in`** – małe zestawy testowe do podstawowej weryfikacji poprawności działania algorytmu.
- **`4.in`** – przypadek z większą liczbą procesorów niż zadań ($n = 30 < m = 50$), sprawdzający brak błędów indeksowania.
- **`5.in`–`7.in`** – zestawy o rosnącej skali aż do $n = 5000$ i $m = 100$ (przestrzeń stanów $100^{5000} = 10^{10000}$), wymagające dużej liczby mutacji do trafienia w najszybszy procesor dla każdego zadania.
- **`8.in`** – bardzo duża liczba zadań ($n = 10\,000$) przy małej liczbie procesorów ($m = 4$).
- **`9.in`** – bliskie sobie współczynniki procesorów ($c_j \in [0{,}9533,\; 1{,}0423]$), co zmniejsza różnice między rozwiązaniami podoptymalnymi a optimum.
- **`10.in`** – szeroki rozrzut zarówno współczynników ($[0{,}6625,\; 4{,}6516]$), jak i czasów zadań ($[0{,}1,\; 1000{,}0]$).
- **`11.in`** – przypadek brzegowy z jednym procesorem ($m = 1$), gdzie każda mutacja jest pomijana, a wynik zależy wyłącznie od początkowej ewaluacji.

---

## 4. Wyniki eksperymentów

Ze względu na stochastyczny charakter algorytmu wykonano 5 niezależnych uruchomień programu. Poniższa tabela przedstawia uzyskane czasy (`shortest_time`) w poszczególnych próbach:

| Plik testowy | Próba 1 | Próba 2 | Próba 3 | Próba 4 | Próba 5 | Średnia | Optimum dokładne |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `data/1.in` | 196.08 | 196.08 | 196.08 | 196.08 | 196.08 | **196.08** | 196.08 |
| `data/2.in` | 44.36 | 44.36 | 44.36 | 44.36 | 44.36 | **44.36** | 44.36 |
| `data/3.in` | 766.02 | 766.02 | 766.02 | 766.02 | 766.02 | **766.02** | 766.02 |
| `data/4.in` | 288.57 | 288.57 | 288.57 | 288.57 | 288.57 | **288.57** | 288.57 |
| `data/5.in` | 15394.63 | 15394.63 | 15394.63 | 15394.63 | 15394.63 | **15394.63** | 15394.63 |
| `data/6.in` | 51716.69 | 51716.69 | 51716.69 | 51716.69 | 51716.69 | **51716.69** | 51716.69 |
| `data/7.in` | 126682.31 | 126682.31 | 126682.31 | 126682.31 | 126682.31 | **126682.31** | 126682.31 |
| `data/8.in` | 283995.53 | 283995.53 | 283995.53 | 283995.53 | 283995.53 | **283995.53** | 283995.53 |
| `data/9.in` | 1911.85 | 1911.85 | 1911.85 | 1911.85 | 1911.85 | **1911.85** | 1911.85 |
| `data/10.in` | 68013.99 | 68013.99 | 68013.99 | 68013.99 | 68013.99 | **68013.99** | 68013.99 |
| `data/11.in` | 1001.13 | 1001.13 | 1001.13 | 1001.13 | 1001.13 | **1001.13** | 1001.13 |

Przykładowe wyjście programu z pojedynczego uruchomienia:
```text
shortest found time for data/2.in: 44.36
shortest found time for data/1.in: 196.08
shortest found time for data/9.in: 1911.85
shortest found time for data/4.in: 288.57
shortest found time for data/7.in: 126682.31
shortest found time for data/10.in: 68013.99
shortest found time for data/8.in: 283995.53
shortest found time for data/3.in: 766.02
shortest found time for data/6.in: 51716.69
shortest found time for data/11.in: 1001.13
shortest found time for data/5.in: 15394.63
```

---

## 5. Analiza wyników i obserwacje

1. **100% skuteczności dla wszystkich 11 zestawów danych**:
   W każdej z 5 prób i dla każdego pliku testowego algorytm osiągnął dokładne optimum globalne (z dokładnością do dwóch miejsc po przecinku), mimo że przestrzeń rozwiązań dla największych przypadków wynosi $100^{5000}$ (`7.in`) oraz $4^{10000}$ (`8.in`). Wynika to z separowalności funkcji celu: zmiana procesora dla jednego zadania jest całkowicie niezależna od pozostałych zadań, więc funkcja celu jest unimodalna (brak pułapek w postaci minimów lokalnych przy zmianie pojedynczego genu).

2. **Wpływ liczby iteracji $T$ na zbieżność (porównanie z wersją o stałym $T = 10^6$)**:
   Prawdopodobieństwo, że w trakcie $T$ losowych mutacji dane zadanie nigdy nie trafi na najlepszy procesor $j^*$, wynosi w przybliżeniu $\left(1 - \frac{1}{n \cdot m}\right)^T \approx e^{-T / (n \cdot m)}$.
   - Przy stałej liczbie iteracji $T = 10^6$ dla zestawu `data/7.in` ($n = 5000, m = 100 \implies n \cdot m = 500\,000$) algorytm osiągał średnio ok. 2 próby na zadanie dla najszybszego procesora, co skutkowało wynikiem `127202.96` (błąd $+0{,}41\%$ względem optimum `126682.31`).
   - Po przeskalowaniu liczby iteracji do $T = 10^6 \cdot n$ wskaźnik $T / (n \cdot m) = 10^6 / m \ge 10\,000$, dzięki czemu prawdopodobieństwo pominięcia optymalnego procesora jest pomijalnie bliskie zera i `data/7.in` zbiega do dokładnego `126682.31` w każdej próbie.

3. **Złożoność obliczeniowa i koszt czasowy**:
   - Inicjalizacja losowego przydziału i obliczenie jego początkowego czasu zajmuje $O(n)$.
   - Pojedyncza mutacja wykonywana jest w czasie stałym $O(1)$ dzięki aktualizacji różnicowej (`curr_time + ... - ...`).
   - Całkowita złożoność czasowa wynosi $O(X \cdot n \cdot 10^6)$. Dla dużych plików (`7.in` z $5 \times 10^9$ iteracjami na restart i `8.in` z $2 \times 10^{10}$ iteracjami łącznie) pojedyncze uruchomienie całego zestawu testów zajmuje ok. 20–25 minut, ponieważ większość czasu po osiągnięciu optimum stanowią zbędne iteracje przy `m = 4` lub `m = 100`.

---

## 6. Wnioski

1. Strategia ewolucyjna $(1 + 1)$ osiąga dokładne optimum globalne dla problemu niezależnego przydziału zadań do procesorów, ponieważ funkcja przystosowania rozkłada się na sumę niezależnych składników i nie posiada właściwych minimów lokalnych.
2. Skalowanie liczby iteracji proporcjonalnie do liczby zadań ($T = 10^6 \cdot n$) gwarantuje zbieżność nawet przy $n = 5000, m = 100$, jednak stały współczynnik $10^6$ powoduje nadmiarowe obliczenia dla małych $m$ (np. $m = 4, n = 10\,000$). Rozsądnym usprawnieniem byłoby uzależnienie limitu iteracji od iloczynu $n \cdot m$ (np. $T = c \cdot n \cdot m \ln n$) lub przerwanie pętli przy braku poprawy przez określoną liczbę iteracji.
3. W badanym modelu bez ograniczeń na obciążenie procesorów wszystkie zadania trafiają na jeden najszybszy procesor; naturalnym rozwinięciem problemu byłaby minimalizacja czasu maksymalnego obciążenia (*makespan*, $\max_j \sum_{p_i = j} c_j t_i$), gdzie zadania zaczynają ze sobą konkurować o zasoby.
