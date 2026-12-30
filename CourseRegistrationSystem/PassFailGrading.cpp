/*
 * Dosya: PassFailGrading.cpp
 * Aciklama: PassFailGrading sinifinin notlandirma kuralini gercekler.
 */

#include "PassFailGrading.h"
#include "Utils.h"

 // Yuvarlanmis ortalama en az 60 ve gecme kosulu saglandiysa YT, aksi halde YZ dondurur.
std::string PassFailGrading::letterFor(double average, bool passed) const {
    double rounded = roundToTwoDecimals(average);
    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}

std::string PassFailGrading::getName() const {
    return "Pass/Fail Grading";
}