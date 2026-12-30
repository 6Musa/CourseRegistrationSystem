/*
 * Dosya: Exam.h
 * Aciklama: 100 uzerinden notlandirilan ve asgari gecme notuna (minScore)
 *           sahip sinav degerlendirmesini (Exam) tanimlar.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

 // 100 uzerinden notlandirilan sinav sinifi.
class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScore = 0.0);

    double getMinScore() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif // EXAM_H