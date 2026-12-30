/*
 * Dosya: Assessment.h
 * Aciklama: Bir dersin notlandirilan bilesenleri icin soyut ust sinifi
 *           (abstract base class) tanimlar.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

 // Bir dersin notlandirilan bilesenleri icin soyut ust sinif.
class Assessment {
private:
    std::string name;
    double weight;

public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment() = default;

    std::string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;
    void validateScore(double score) const;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score) const;
};

#endif // ASSESSMENT_H
