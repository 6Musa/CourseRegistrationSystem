/*
 * Dosya: Utils.h
 * Yazar: Musa Balikci
 * Tarih: 29.12.2026
 * Aciklama: ID ile arama yapan ve konsoldan guvenli veri okuyan sablon (template)
 *           fonksiyonlari ile not yuvarlama yardimcisini tanimlar.
 */

#ifndef UTILS_H
#define UTILS_H

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

 // Verilen isaretci (pointer) vektorunde targetID degerine sahip ilk nesneyi bulur.
 // T turu int donduren bir getID() metoduna sahip olmalidir.
template <typename T>
T* findByID(const std::vector<T*>& items, int targetID) {
    for (T* item : items) {
        if (item != nullptr && item->getID() == targetID) {
            return item;
        }
    }
    return nullptr;
}

// Kullanicidan belirtilen T turunde gecerli bir girdi alinana kadar veri okur.
template <typename T>
T readValue(const std::string& prompt) {
    T value{};
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Gecersiz giris. Lutfen uygun turde bir deger giriniz." << std::endl;
    }
}

// Ondalikli not ve ortalama degerlerini iki ondalik basamaga yuvarlar.
inline double roundToTwoDecimals(double value) {
    double rounded = std::round(value * 100.0) / 100.0;
    return (rounded == 0.0) ? 0.0 : rounded;
}

#endif // UTILS_H
