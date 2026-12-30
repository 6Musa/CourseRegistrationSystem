/*
 * Dosya: LetterGrading.cpp
 * Aciklama: LetterGrading sinifinin harf notu donusum kurallarini gercekler.
 */

#include "LetterGrading.h"
#include "Utils.h"

 // Gecme kosulu saglanmadiysa FF, saglandiysa yuvarlanmis ortalamaya gore harf notu dondurur.
std::string LetterGrading::letterFor(double average, bool passed) const {
    if (!passed) {
        return "FF";
    }

    double rounded = roundToTwoDecimals(average);

    if (rounded >= 90.0) {
        return "AA";
    }
    if (rounded >= 85.0) {
        return "BA";
    }
    if (rounded >= 80.0) {
        return "BB";
    }
    if (rounded >= 75.0) {
        return "CB";
    }
    if (rounded >= 70.0) {
        return "CC";
    }
    if (rounded >= 65.0) {
        return "DC";
    }
    if (rounded >= 60.0) {
        return "DD";
    }
    if (rounded >= 50.0) {
        return "FD";
    }
    return "FF";
}

std::string LetterGrading::getName() const {
    return "Letter Grading";
}