/*
 * Dosya: Homework.h
 * Aciklama: Belirlenen maxScore uzerinden notlandirilan odev
 *           degerlendirmesini (Homework) tanimlar.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

 // maxScore uzerinden notlandirilan odev sinifi.
class Homework : public Assessment {
private:
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif // HOMEWORK_H
