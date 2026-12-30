/*
 * Dosya: Enrollment.h
 * Aciklama: Bir ogrencinin bir derse kaydini, degerlendirme notlarini,
 *           ortalama hesabini ve harf notunu yoneten Enrollment sinifini tanimlar.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <map>
#include <string>

class Assessment;
class Course;
class Student;

// Bir ogrenci ile bir ders arasindaki kayit ve not iliskisini temsil eder.
class Enrollment {
private:
    Student* student;
    Course* course;
    std::map<const Assessment*, double> scores;
    std::string finalGrade;

public:
    Enrollment(Student* student, Course* course);

    Student* getStudent() const;
    Course* getCourse() const;

    void setScore(const Assessment* assessment, double score);
    bool hasScore(const Assessment* assessment) const;
    double getScore(const Assessment* assessment) const;

    bool hasAllScores() const;
    double calculateAverage() const;
    bool isPassing() const;
    std::string calculateLetterGrade() const;

    void setFinalGrade(const std::string& grade);
    std::string getFinalGrade() const;
};

#endif // ENROLLMENT_H