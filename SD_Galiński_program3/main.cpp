#include "structures.hpp"
#include <iostream>
#include <vector>
#include <chrono>
#include <random>

void runTests(const std::vector<int>& sizes, int copies) {
    // Komentarz z informacją o liczbie powtórzeń (seedów)
    std::cout << "# Liczba wygenerowanych kopii (seedow): " << copies << "\n";
    
    // Nagłówek dla Excela (CSV rozdzielany średnikami)
    std::cout << "N;Insert_Linear;Insert_List;Insert_AVL;Remove_Linear;Remove_List;Remove_AVL\n";

    // Pętla po rozbudowanej liście rozmiarów danych
    for (int size : sizes) {
        std::vector<IDictionary*> linCopies(copies);
        std::vector<IDictionary*> lstCopies(copies);
        std::vector<IDictionary*> avlCopies(copies);

        // Dynamiczna alokacja struktur dopasowana do aktualnego N
        for (int i = 0; i < copies; i++) {
            linCopies[i] = new HashLinear(size * 2);
            lstCopies[i] = new HashList(size / 5);
            avlCopies[i] = new HashAVL(size / 5);
        }

        // Stałe ziarno losowości dla powtarzalności testów
        std::mt19937 mt(42); 
        std::uniform_int_distribution<int> dist(1, 1000000);

        // Wypełnianie struktur danymi wejściowymi
        for (int c = 0; c < copies; ++c) {
            for (int i = 0; i < size; ++i) {
                int r = dist(mt);
                linCopies[c]->insert(r, r);
                lstCopies[c]->insert(r, r);
                avlCopies[c]->insert(r, r);
            }
        }

        // Przygotowanie kluczy do testowych operacji
        std::vector<int> testKeys(copies);
        for(int i = 0; i < copies; i++) testKeys[i] = dist(mt);

        // --- POMIAR 1: INSERT ---
        auto start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) linCopies[c]->insert(testKeys[c], 999);
        std::chrono::duration<double, std::milli> tLinInsert = std::chrono::high_resolution_clock::now() - start;

        start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) lstCopies[c]->insert(testKeys[c], 999);
        std::chrono::duration<double, std::milli> tLstInsert = std::chrono::high_resolution_clock::now() - start;

        start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) avlCopies[c]->insert(testKeys[c], 999);
        std::chrono::duration<double, std::milli> tAvlInsert = std::chrono::high_resolution_clock::now() - start;

        // --- POMIAR 2: REMOVE ---
        start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) linCopies[c]->remove(testKeys[c]);
        std::chrono::duration<double, std::milli> tLinRemove = std::chrono::high_resolution_clock::now() - start;

        start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) lstCopies[c]->remove(testKeys[c]);
        std::chrono::duration<double, std::milli> tLstRemove = std::chrono::high_resolution_clock::now() - start;

        start = std::chrono::high_resolution_clock::now();
        for (int c = 0; c < copies; ++c) avlCopies[c]->remove(testKeys[c]);
        std::chrono::duration<double, std::milli> tAvlRemove = std::chrono::high_resolution_clock::now() - start;

        // Wypisanie surowego wiersza danych do Excela
        std::cout << size << ";"
                  << tLinInsert.count() << ";"
                  << tLstInsert.count() << ";"
                  << tAvlInsert.count() << ";"
                  << tLinRemove.count() << ";"
                  << tLstRemove.count() << ";"
                  << tAvlRemove.count() << "\n";

        // Sprzątanie pamięci podręcznej po każdym kroku
        for (int i = 0; i < copies; i++) {
            delete linCopies[i];
            delete lstCopies[i];
            delete avlCopies[i];
        }
    }
}

int main() {
    // Rozbudowana lista punktów pomiarowych (10 kroków badawczych)
    std::vector<int> testSizes = {
        1000,   5000,   10000,  20000,  30000, 
        40000,  50000,  60000,  80000,  100000
    };
    
    // Liczba powtórzeń (seedów) dla uśrednienia wyników
    int numberOfCopies = 100; 

    // Uruchomienie badań
    runTests(testSizes, numberOfCopies);

    return 0;
}