/*
 * Dosya: Project.h
 * Aciklama: 100 uzerinden notlandirilan ve istege bagli ek puan (bonusLimit)
 *           iceren proje degerlendirmesini (Project) tanimlar.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

 // 100 uzerinden notlandirilan ve ek puan siniri bulunan proje sinifi.
class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimit = 0.0);

    double getBonusLimit() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif // PROJECT_H
