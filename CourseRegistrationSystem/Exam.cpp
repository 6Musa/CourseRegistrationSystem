/*
 * Dosya: Exam.cpp
 * Aciklama: Exam sinifinin metot gerceklemelerini icerir.
 */

#include "Exam.h"
#include "SystemException.h"

 // Ust sinif olan Assessment'i baslatir ve minScore sinirini denetler.
Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw SystemException("Sinav gecme alt siniri 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

// Notun gecerliligini kontrol eder ve ortalamaya olan katkisini hesaplar.
double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}

// Yalnizca alinan not minScore degerinden buyuk veya esitse true dondurur.
bool Exam::isPassing(double score) const {
    return score >= minScore;
}