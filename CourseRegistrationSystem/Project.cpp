/*
 * Dosya: Project.cpp
 * Aciklama: Project sinifinin metot gerceklemelerini icerir.
 */

#include "Project.h"
#include "SystemException.h"

 // Ust sinif olan Assessment'i baslatir ve bonusLimit degerinin negatif olmamasini denetler.
Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw SystemException("Proje ek puan siniri (bonusLimit) negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

// Notun gecerliligini kontrol eder ve 100 uzerinden ortalamaya olan katkisini hesaplar.
double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * score / 100.0;
}