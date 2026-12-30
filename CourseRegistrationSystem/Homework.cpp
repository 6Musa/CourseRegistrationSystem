/*
 * Dosya: Homework.cpp
 * Aciklama: Homework sinifinin metot gerceklemelerini icerir.
 */

#include "Homework.h"
#include "SystemException.h"

 // Ust sinif olan Assessment'i baslatir ve maxScore degerinin pozitif olmasini denetler.
Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw SystemException("Odevin en yuksek notu (maxScore) 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;
}

// Notun gecerliligini kontrol eder ve maxScore oranina gore ortalamaya katkisini hesaplar.
double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / maxScore;
}