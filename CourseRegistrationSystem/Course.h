/*
 * Dosya: Course.h
 * Aciklama: Bir dersin bilgilerini, degerlendirmelerini, notlandirma politikasini,
 *           durum gecislerini ve ogrenci kayitlarini yoneten Course sinifini tanimlar.
 */

#ifndef COURSE_H
#define COURSE_H

#include "CourseStatus.h"

#include <cstddef>
#include <string>
#include <vector>

class Assessment;
class Enrollment;
class GradingPolicy;
class Instructor;
class Student;

// Dersin yasam dongusunu, kayitlarini ve notlandirma kurallarini yoneten sinif.
class Course {
private:
    int courseID;
    std::string code;
    std::string title;
    int credits;
    int capacity;
    Instructor* instructor;
    CourseStatus status;
    GradingPolicy* policy;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment*> enrollments;

public:
    Course(int courseID, const std::string& code, const std::string& title,
        int credits, int capacity, Instructor* instructor,
        GradingPolicy* policy = nullptr);
    ~Course();

    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    int getID() const;
    std::string getCode() const;
    std::string getTitle() const;
    int getCredits() const;
    int getCapacity() const;
    Instructor* getInstructor() const;
    CourseStatus getStatus() const;
    const GradingPolicy* getPolicy() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment*>& getEnrollments() const;
    size_t getEnrolledCount() const;
    double getTotalWeight() const;

    void setPolicy(GradingPolicy* newPolicy);
    void addAssessment(Assessment* assessment);

    bool isEnrolled(const Student* student) const;
    Enrollment* getEnrollment(const Student* student) const;
    Enrollment* enrollStudent(Student* student);
    void dropStudent(Student* student);

    void startGrading();
    void enterScore(Student* student, size_t assessmentIndex, double score);
    void finalize();

    void printProperties() const;
    void printRoster() const;
};

#endif // COURSE_H
