/*
 * Dosya: PassFailGrading.h
 * Aciklama: Sayisal ortalamayi YT (yeterli) veya YZ (yetersiz) sonucuna
 *           donusturen PassFailGrading sinifini tanimlar.
 */

#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"

 // Yeterli (YT) / Yetersiz (YZ) notlandirma politikasi.
class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override;
};

#endif // PASS_FAIL_GRADING_H
