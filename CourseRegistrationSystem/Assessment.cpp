/*
 * Dosya: Assessment.cpp
 * Aciklama: Assessment soyut sinifinin temel metot gerceklemelerini icerir.
 */

#include "Assessment.h"
#include "SystemException.h"

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if (name.empty()) {
        throw SystemException("Degerlendirme adi bos olamaz.");
    }
    if (weight <= 0.0 || weight > 100.0) {
        throw SystemException("Degerlendirme agirligi 0'dan buyuk ve en fazla 100 olmalidir.");
    }
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

// Notun 0 ile alt sinifin belirledigi en yuksek not araliginda olmasini denetler.
void Assessment::validateScore(double score) const {
    double maxScore = getMaxScore();
    if (score < 0.0 || score > maxScore) {
        throw SystemException("Gecersiz not: Not 0 ile " + std::to_string(maxScore) + " arasinda olmalidir.");
    }
}

// Alt sinif aksini belirtmedikce gecme kosulu varsayilan olarak saglanir.
bool Assessment::isPassing(double) const {
    return true;
}