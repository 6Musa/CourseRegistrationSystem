/*
 * Dosya: Course.cpp
 * Aciklama: Course sinifinin durum gecisi, kayit, notlandirma ve raporlama
 *           metotlarinin gerceklemelerini icerir.
 */

#include "Course.h"
#include "Assessment.h"
#include "Enrollment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Student.h"
#include "SystemException.h"

#include <cmath>
#include <iomanip>
#include <iostream>

Course::Course(int courseID, const std::string& code, const std::string& title,
    int credits, int capacity, Instructor* instructor,
    GradingPolicy* policy)
    : courseID(courseID), code(code), title(title),
    credits(credits), capacity(capacity), instructor(instructor),
    status(CourseStatus::Open), policy(policy) {
    if (courseID <= 0 || code.empty() || title.empty()) {
        delete this->policy;
        throw SystemException("Gecersiz ders kimligi, kodu veya adi.");
    }
    if (credits <= 0 || capacity <= 0) {
        delete this->policy;
        throw SystemException("Ders kredisi ve kontenjani pozitif olmalidir.");
    }
    if (instructor == nullptr) {
        delete this->policy;
        throw SystemException("Ders icin gecerli bir ogretim elemani atanmalidir.");
    }
    if (this->policy == nullptr) {
        this->policy = new LetterGrading();
    }
}

Course::~Course() {
    for (Enrollment* e : enrollments) {
        delete e;
    }
    for (Assessment* a : assessments) {
        delete a;
    }
    delete policy;
}

int Course::getID() const {
    return courseID;
}

std::string Course::getCode() const {
    return code;
}

std::string Course::getTitle() const {
    return title;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

CourseStatus Course::getStatus() const {
    return status;
}

const GradingPolicy* Course::getPolicy() const {
    return policy;
}

const std::vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

const std::vector<Enrollment*>& Course::getEnrollments() const {
    return enrollments;
}

size_t Course::getEnrolledCount() const {
    return enrollments.size();
}

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments) {
        total += a->getWeight();
    }
    return total;
}

// Notlandirma politikasi yalnizca ders Open durumundayken degistirilebilir.
void Course::setPolicy(GradingPolicy* newPolicy) {
    if (newPolicy == nullptr) {
        throw SystemException("Notlandirma politikasi bos olamaz.");
    }
    if (status != CourseStatus::Open) {
        delete newPolicy;
        throw SystemException("Notlandirma politikasi yalnizca ders Open durumundayken degistirilebilir.");
    }
    if (newPolicy == policy) {
        return;
    }
    delete policy;
    policy = newPolicy;
}

// Degerlendirme yalnizca Open durumundayken ve toplam agirlik 100'u asmadan eklenebilir.
void Course::addAssessment(Assessment* assessment) {
    if (assessment == nullptr) {
        throw SystemException("Gecersiz degerlendirme.");
    }
    if (status != CourseStatus::Open) {
        delete assessment;
        throw SystemException("Degerlendirme yalnizca ders Open durumundayken eklenebilir.");
    }
    if (getTotalWeight() + assessment->getWeight() > 100.0 + 1e-9) {
        delete assessment;
        throw SystemException("Toplam degerlendirme agirligi 100'u asamaz.");
    }
    assessments.push_back(assessment);
}

bool Course::isEnrolled(const Student* student) const {
    return getEnrollment(student) != nullptr;
}

Enrollment* Course::getEnrollment(const Student* student) const {
    if (student == nullptr) {
        return nullptr;
    }
    for (Enrollment* e : enrollments) {
        if (e->getStudent() == student) {
            return e;
        }
    }
    return nullptr;
}

// Ogrenci kaydi yalnizca Open durumunda, kontenjan uygunsa ve mukerrer degilse yapilir.
Enrollment* Course::enrollStudent(Student* student) {
    if (student == nullptr) {
        throw SystemException("Gecersiz ogrenci.");
    }
    if (status != CourseStatus::Open) {
        throw SystemException("Derse kayit yalnizca Open durumundayken yapilabilir.");
    }
    if (isEnrolled(student)) {
        throw SystemException("Ogrenci bu derse zaten kayitli.");
    }
    if (enrollments.size() >= static_cast<size_t>(capacity)) {
        throw SystemException("Ders kontenjani dolu.");
    }

    Enrollment* enrollment = new Enrollment(student, this);
    enrollments.push_back(enrollment);
    return enrollment;
}

// Ders birakma yalnizca Open durumundayken yapilabilir.
void Course::dropStudent(Student* student) {
    if (student == nullptr) {
        throw SystemException("Gecersiz ogrenci.");
    }
    if (status != CourseStatus::Open) {
        throw SystemException("Ders birakma yalnizca Open durumundayken yapilabilir.");
    }

    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if ((*it)->getStudent() == student) {
            delete* it;
            enrollments.erase(it);
            return;
        }
    }
    throw SystemException("Ogrenci bu derse kayitli degil.");
}

// Open -> Grading gecisi icin toplam agirlik tam 100 olmalidir.
void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw SystemException("Notlandirmaya gecis yalnizca Open durumundan yapilabilir.");
    }
    if (policy == nullptr) {
        throw SystemException("Ders icin notlandirma politikasi tanimli degil.");
    }
    if (std::fabs(getTotalWeight() - 100.0) > 1e-9) {
        throw SystemException("Notlandirmaya gecmek icin toplam degerlendirme agirligi tam 100 olmalidir.");
    }
    status = CourseStatus::Grading;
}

// Not girisi yalnizca Grading durumundayken yapilabilir.
void Course::enterScore(Student* student, size_t assessmentIndex, double score) {
    if (status != CourseStatus::Grading) {
        throw SystemException("Not girisi yalnizca ders Grading durumundayken yapilabilir.");
    }
    if (assessmentIndex >= assessments.size()) {
        throw SystemException("Gecersiz degerlendirme indeksi.");
    }

    Enrollment* enrollment = getEnrollment(student);
    if (enrollment == nullptr) {
        throw SystemException("Ogrenci bu derse kayitli degil.");
    }

    enrollment->setScore(assessments[assessmentIndex], score);
}

// Grading -> Finalized gecisi icin tum ogrencilerin tum notlari girilmis olmalidir.
void Course::finalize() {
    if (status != CourseStatus::Grading) {
        throw SystemException("Dersi sonlandirmak icin durum Grading olmalidir.");
    }

    for (const Enrollment* e : enrollments) {
        if (!e->hasAllScores()) {
            throw SystemException("Dersi sonlandirmak icin tum ogrencilerin tum notlari girilmelidir.");
        }
    }

    for (Enrollment* e : enrollments) {
        e->setFinalGrade(e->calculateLetterGrade());
    }

    status = CourseStatus::Finalized;
}

void Course::printProperties() const {
    std::cout << "ID: " << courseID
        << " | Kod: " << code
        << " | Ad: " << title
        << " | Kredi: " << credits
        << " | Kontenjan: " << enrollments.size() << "/" << capacity
        << " | Ogretim Elemani: " << instructor->getName()
        << " | Politika: " << policy->getName()
        << " | Durum: " << courseStatusToString(status) << std::endl;
}

void Course::printRoster() const {
    std::cout << "=== " << code << " - " << title << " Ogrenci Listesi ===" << std::endl;
    if (enrollments.empty()) {
        std::cout << "Kayitli ogrenci bulunmamaktadir." << std::endl;
        return;
    }

    for (const Enrollment* e : enrollments) {
        const Student* s = e->getStudent();
        std::cout << "ID: " << s->getID()
            << " | Ad: " << s->getName();

        if (e->hasAllScores()) {
            std::cout << " | Ortalama: " << std::fixed << std::setprecision(2)
                << e->calculateAverage();
        }
        if (status == CourseStatus::Finalized) {
            std::cout << " | Harf Notu: " << e->getFinalGrade();
        }
        std::cout << std::endl;
    }
}