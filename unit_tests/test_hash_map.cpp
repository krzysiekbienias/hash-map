#include <gtest/gtest.h>


#include "hash_map.hpp"

// Test podstawowych operacji: put oraz get
TEST(MyHashMapTest, BasicPutAndGet) {
    MyHashMap hashMap;
    hashMap.put(1, 10);
    hashMap.put(2, 20);

    EXPECT_EQ(hashMap.get(1), 10);
    EXPECT_EQ(hashMap.get(2), 20);
}

// Test aktualizacji istniejącego klucza
TEST(MyHashMapTest, UpdateExistingKey) {
    MyHashMap hashMap;
    hashMap.put(1, 10);
    EXPECT_EQ(hashMap.get(1), 10);

    // Nadpisujemy wartość dla klucza 1
    hashMap.put(1, 50);
    EXPECT_EQ(hashMap.get(1), 50);
}

// Test pobierania nieistniejącego klucza
TEST(MyHashMapTest, GetNonExistentKey) {
    MyHashMap hashMap;
    hashMap.put(1, 10);

    // Klucz 5 nie istnieje, powinien zwrócić -1
    EXPECT_EQ(hashMap.get(5), -1);
}

// Test usuwania elementu
TEST(MyHashMapTest, RemoveKey) {
    MyHashMap hashMap;
    hashMap.put(1, 10);
    hashMap.put(2, 20);

    hashMap.remove(1);

    EXPECT_EQ(hashMap.get(1), -1); // Już go nie ma
    EXPECT_EQ(hashMap.get(2), 20); // Ten powinien zostać
}

// Test usuwania klucza, który nie istnieje (nie powinno wybuchnąć)
TEST(MyHashMapTest, RemoveNonExistentKey) {
    MyHashMap hashMap;
    hashMap.put(1, 10);

    // Próba usunięcia klucza, którego nie ma
    hashMap.remove(99);

    EXPECT_EQ(hashMap.get(1), 10);
}

// Test kolizji (klucze k1 i k2 takie, że k1 % m_n == k2 % m_n)
TEST(MyHashMapTest, HandleCollisions) {
    MyHashMap hashMap;
    int m_n = 1009; // Zgodnie z Twoją implementacją

    int key1 = 1;
    int key2 = 1 + m_n; // Ten sam index w m_hm

    hashMap.put(key1, 100);
    hashMap.put(key2, 200);

    // Sprawdzamy czy obie wartości żyją w tej samej liście poprawnie
    EXPECT_EQ(hashMap.get(key1), 100);
    EXPECT_EQ(hashMap.get(key2), 200);

    // Usuwamy jeden z kolidujących elementów
    hashMap.remove(key1);
    EXPECT_EQ(hashMap.get(key1), -1);
    EXPECT_EQ(hashMap.get(key2), 200);
}

// Test dużej liczby danych (Smoke Test)
TEST(MyHashMapTest, LargeScaleTest) {
    MyHashMap hashMap;
    for (int i = 0; i < 1000; ++i) {
        hashMap.put(i, i * 2);
    }

    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(hashMap.get(i), i * 2);
    }
}