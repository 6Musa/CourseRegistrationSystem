/*
 * Dosya: test_core.cpp
 * Aciklama: Enrollment, Course ve Department siniflari ile 4 temel is kuralini
 *           (durum gecisi, kontenjan, kredi siniri, agirlik/not kurallari) test eder.
 */

#include <cassert>
#include <cmath>
#include <iostream>

#include "Course.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"

 // Kontenjan, kredi siniri ve mukerrer kayit kurallarini test eder.
void testEnrollmentAndCreditRules() {
    Department dept("Matematik ve Bilgisayar Bilimleri");

    Instructor* inst = new Instructor(2001, "Dr. Kaya", "kaya", "1234");
    Student* s1 = new Student(1001, "Ali", "ali", "1234", 8);
    Student* s2 = new Student(1002, "Ayse", "ayse", "1234", 30);

    dept.addUser(inst);
    dept.addUser(s1);
    dept.addUser(s2);

    Course* c1 = new Course(101, "CS101", "Programlama", 5, 1, inst);
    Course* c2 = new Course(102, "CS102", "Veri Yapilari", 5, 2, inst);

    dept.addCourse(c1);
    dept.addCourse(c2);

    dept.enroll(s1, 101);
    assert(dept.getStudentTotalCredits(s1) == 5);
    assert(c1->getEnrolledCount() == 1);

    bool caughtFull = false;
    try {
        dept.enroll(s2, 101);
    }
    catch (const SystemException&) {
        caughtFull = true;
    }
    assert(caughtFull);

    bool caughtCredit = false;
    try {
        dept.enroll(s1, 102);
    }
    catch (const SystemException&) {
        caughtCredit = true;
    }
    assert(caughtCredit);

    dept.drop(s1, 101);
    assert(dept.getStudentTotalCredits(s1) == 0);
    dept.enroll(s2, 101);
    assert(c1->getEnrolledCount() == 1);

    bool caughtDuplicate = false;
    try {
        dept.enroll(s2, 101);
    }
    catch (const SystemException&) {
        caughtDuplicate = true;
    }
    assert(caughtDuplicate);

    std::cout << "[BASARILI] Kontenjan ve kredi siniri testleri" << std::endl;
}

// Durum gecisleri (Open -> Grading -> Finalized) ve notlandirma akisini test eder.
void testCourseLifecycleAndGrading() {
    Department dept("Matematik ve Bilgisayar Bilimleri");

    Instructor* inst = new Instructor(2001, "Dr. Kaya", "kaya", "1234");
    Student* s1 = new Student(1001, "Ali", "ali", "1234", 30);
    Student* s2 = new Student(1002, "Ayse", "ayse", "1234", 30);

    dept.addUser(inst);
    dept.addUser(s1);
    dept.addUser(s2);

    Course* c1 = new Course(101, "CS201", "NTP", 6, 30, inst);
    dept.addCourse(c1);

    dept.enroll(s1, 101);
    dept.enroll(s2, 101);

    c1->addAssessment(new Exam("Midterm", 30.0));
    c1->addAssessment(new Homework("HW1", 20.0, 10.0));

    bool caughtWeightNot100 = false;
    try {
        c1->startGrading();
    }
    catch (const SystemException&) {
        caughtWeightNot100 = true;
    }
    assert(caughtWeightNot100);

    bool caughtWeightOver100 = false;
    try {
        c1->addAssessment(new Exam("TooHeavy", 60.0));
    }
    catch (const SystemException&) {
        caughtWeightOver100 = true;
    }
    assert(caughtWeightOver100);

    bool caughtScoreInOpen = false;
    try {
        c1->enterScore(s1, 0, 70.0);
    }
    catch (const SystemException&) {
        caughtScoreInOpen = true;
    }
    assert(caughtScoreInOpen);

    c1->addAssessment(new Exam("Final", 50.0, 40.0));
    c1->startGrading();
    assert(c1->getStatus() == CourseStatus::Grading);

    bool caughtDropInGrading = false;
    try {
        dept.drop(s1, 101);
    }
    catch (const SystemException&) {
        caughtDropInGrading = true;
    }
    assert(caughtDropInGrading);

    bool caughtPolicyInGrading = false;
    try {
        c1->setPolicy(new PassFailGrading());
    }
    catch (const SystemException&) {
        caughtPolicyInGrading = true;
    }
    assert(caughtPolicyInGrading);

    c1->enterScore(s1, 0, 70.0);
    c1->enterScore(s1, 1, 8.0);
    c1->enterScore(s1, 2, 60.0);

    bool caughtIncompleteFinalize = false;
    try {
        c1->finalize();
    }
    catch (const SystemException&) {
        caughtIncompleteFinalize = true;
    }
    assert(caughtIncompleteFinalize);

    c1->enterScore(s2, 0, 85.0);
    c1->enterScore(s2, 1, 10.0);
    c1->enterScore(s2, 2, 35.0);

    c1->finalize();
    assert(c1->getStatus() == CourseStatus::Finalized);

    Enrollment* e1 = c1->getEnrollment(s1);
    Enrollment* e2 = c1->getEnrollment(s2);
    assert(std::fabs(e1->calculateAverage() - 67.0) < 1e-9);
    assert(e1->getFinalGrade() == "DC");
    assert(e2->getFinalGrade() == "FF");

    bool caughtScoreInFinalized = false;
    try {
        c1->enterScore(s2, 2, 80.0);
    }
    catch (const SystemException&) {
        caughtScoreInFinalized = true;
    }
    assert(caughtScoreInFinalized);

    Course* c2 = new Course(102, "CS202", "Proje", 4, 10, inst, new PassFailGrading());
    dept.addCourse(c2);
    dept.enroll(s1, 102);
    c2->addAssessment(new Project("Bitirme", 100.0, 15.0));
    c2->startGrading();
    c2->enterScore(s1, 0, 115.0);
    c2->finalize();

    Enrollment* eProj = c2->getEnrollment(s1);
    assert(std::fabs(eProj->calculateAverage() - 100.0) < 1e-9);
    assert(eProj->getFinalGrade() == "YT");

    assert(dept.authenticate("ali", "1234") == s1);
    assert(dept.authenticate("ali", "yanlis") == nullptr);

    std::cout << "[BASARILI] Durum gecisi, notlandirma ve finalizasyon testleri" << std::endl;
}

int main() {
    testEnrollmentAndCreditRules();
    testCourseLifecycleAndGrading();
    std::cout << "Tum Faz 4 cekirdek sistem testleri basariyla tamamlandi." << std::endl;
    return 0;
}