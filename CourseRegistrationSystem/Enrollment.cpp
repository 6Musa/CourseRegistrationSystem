/*
 * Dosya: Enrollment.cpp
 * Aciklama: Enrollment sinifinin not kaydi, ortalama ve harf notu hesaplama
 *           metotlarinin gerceklemelerini icerir.
 */

#include "Enrollment.h"
#include "Assessment.h"
#include "Course.h"
#include "GradingPolicy.h"
#include "Student.h"
#include "SystemException.h"
#include "Utils.h"

#include <vector>

Enrollment::Enrollment(Student* student, Course* course)
    : student(student), course(course), finalGrade("") {
    if (student == nullptr || course == nullptr) {
        throw SystemException("Kayit olusturmak icin gecerli bir ogrenci ve ders gereklidir.");
    }
}

Student* Enrollment::getStudent() const {
    return student;
}

Course* Enrollment::getCourse() const {
    return course;
}

// Notu ilgili degerlendirmenin kurallarina gore dogrular ve kaydeder.
void Enrollment::setScore(const Assessment* assessment, double score) {
    if (assessment == nullptr) {
        throw SystemException("Gecersiz degerlendirme.");
    }
    assessment->validateScore(score);
    scores[assessment] = score;
}

bool Enrollment::hasScore(const Assessment* assessment) const {
    return scores.find(assessment) != scores.end();
}

double Enrollment::getScore(const Assessment* assessment) const {
    auto it = scores.find(assessment);
    if (it == scores.end()) {
        throw SystemException("Bu degerlendirme icin henuz not girilmemistir.");
    }
    return it->second;
}

// Dersteki tum degerlendirmeler icin not girilip girilmedigini denetler.
bool Enrollment::hasAllScores() const {
    const std::vector<Assessment*>& assessments = course->getAssessments();
    if (assessments.empty()) {
        return false;
    }
    for (const Assessment* a : assessments) {
        if (a == nullptr || !hasScore(a)) {
            return false;
        }
    }
    return true;
}

// Tum degerlendirmelerin katkilarini toplar, 100 ile sinirlar ve iki ondaliga yuvarlar.
double Enrollment::calculateAverage() const {
    if (!hasAllScores()) {
        throw SystemException("Ortalama hesaplamak icin tum degerlendirme notlari girilmelidir.");
    }

    double total = 0.0;
    for (const Assessment* a : course->getAssessments()) {
        total += a->contribution(getScore(a));
    }

    if (total > 100.0) {
        total = 100.0;
    }
    return roundToTwoDecimals(total);
}

// Tum degerlendirmelerin asgari gecme kosullarini (ornegin sinav baraji) denetler.
bool Enrollment::isPassing() const {
    if (!hasAllScores()) {
        throw SystemException("Gecme durumunu belirlemek icin tum notlar girilmelidir.");
    }

    for (const Assessment* a : course->getAssessments()) {
        if (!a->isPassing(getScore(a))) {
            return false;
        }
    }
    return true;
}

// Hesaplanan ortalama ve gecme durumunu kullanarak aktif politikadan harf notunu alir.
std::string Enrollment::calculateLetterGrade() const {
    const GradingPolicy* policy = course->getPolicy();
    if (policy == nullptr) {
        throw SystemException("Ders icin notlandirma politikasi tanimlanmamis.");
    }

    double average = calculateAverage();
    bool passed = isPassing();
    return policy->letterFor(average, passed);
}

void Enrollment::setFinalGrade(const std::string& grade) {
    finalGrade = grade;
}

std::string Enrollment::getFinalGrade() const {
    return finalGrade;
}