/*
 * Dosya: LetterGrading.h
 * Aciklama: Sayisal ortalamayi AA-FF harf notu tablosuna gore donusturen
 *           LetterGrading sinifini tanimlar.
 */

#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

 // AA-FF araligini kullanan harf notu politikasi.
class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override;
};

#endif // LETTER_GRADING_H
