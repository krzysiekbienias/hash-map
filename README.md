### Description
Design a `HashMap` without using any built-in hash table libraries.

Implement the `MyHashMap` class:

MyHashMap() initializes the object with an empty map.
- `void put(int key, int value)` inserts a (key, value) pair into the HashMap. If the key already exists in the map, update the corresponding value.
- `int get(int key)` returns the value to which the specified key is mapped, or -1 if this map contains no mapping for the key.
- `void remove(key)` removes the key and its corresponding value if the map contains the mapping for the key.


## 🇵🇱 Opis Algorytmu
Implementacja opiera się na statycznej tablicy `m_n` list (`std::list`), gdzie każda lista przechowuje pary klucz-wartość.
1.  **Mapowanie:** Klucz jest mapowany na indeks tablicy za pomocą operacji modulo: $index = key \pmod{m\_n}$.
2.  **Obsługa kolizji:** Jeśli wiele kluczy trafi pod ten sam indeks, są one przechowywane w liście (łańcuchowanie).
3.  **Operacje:** Każda metoda przeszukuje listę liniowo pod wyliczonym indeksem. W przypadku `put`, jeśli klucz istnieje, aktualizujemy wartość; w przeciwnym razie dodajemy nową parę na koniec listy.

## 🇬🇧 Algorithm Overview
The implementation utilizes **Separate Chaining** with a fixed-size array of `m_n` doubly linked lists.
1.  **Hashing:** The key is mapped to an array bucket using the modulo operator: $index = key \pmod{m\_n}$.
2.  **Collision Handling:** Multiple keys mapping to the same index are stored sequentially within a `std::list`.
3.  **Operations:** Each method performs a linear search within the specific bucket. For `put`, we either update the existing key's value or append a new key-value pair to the list.


---


> **Notatka:** W optymalnym scenariuszu, przy dobrym rozkładzie funkcji skrótu, operacje dążą do czasu stałego $O(1)$. W najgorszym (wszystkie klucze w jednym koszyku), degradują do $O(N)$.

---

### 🛠️ Analiza metod i stanu klasy

* **`put(key, value)`**: Przeszukuje listę w poszukiwaniu istniejącego klucza w celu aktualizacji. Jeśli pętla dojdzie do końca bez trafienia, następuje zmiana stanu obiektu poprzez alokację nowego węzła w liście (`push_back`).
* **`get(key)`**: Operacja tylko do odczytu. Przeszukuje dedykowany "koszyk" (bucket). Zwraca wartość lub `-1` przy braku dopasowania.
* **`remove(key)`**: Zmienia stan klasy poprzez usunięcie elementu z listy, co zwalnia pamięć zajmowaną przez daną parę.
* **Cachowanie i Stan**: Klasa nie implementuje zaawansowanego cachowania (np. LRU). Stan jest reprezentowany przez `m_hm`, czyli wektor/tablicę list. Rozmiar `m_n` jest krytyczny – im większy, tym mniej kolizji, ale większy narzut pamięciowy.

---

