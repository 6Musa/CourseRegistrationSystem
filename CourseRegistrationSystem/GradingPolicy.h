/*
 * Dosya: GradingPolicy.h
 * Aciklama: Sayisal ortalamayi harf notuna ceviren notlandirma politikalari
 *           icin soyut ust sinifi (GradingPolicy) tanimlar.
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

 // Notlandirma politikalari icin soyut ust sinif (Strategy Pattern arayuzu).
class GradingPolicy {
public:
    virtual ~GradingPolicy();

    // Ortalamayi ve gecme durumunu kullanarak harf notunu dondurur.
    virtual std::string letterFor(double average, bool passed) const = 0;

    // Politikanin adini ekranda gostermek icin dondurur.
    virtual std::string getName() const = 0;
};

#endif // GRADING_POLICY_H
