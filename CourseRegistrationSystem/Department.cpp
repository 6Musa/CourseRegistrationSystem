/*
 * Dosya: Department.cpp
 * Aciklama: Department sinifinin kullanici, ders, kayit ve transkript
 *           metotlarinin gerceklemelerini icerir.
 */

#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Instructor.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"
#include "Utils.h"

#include <iomanip>
#include <iostream>

Department::Department(const std::string& name) : name(name) {
    if (name.empty()) {
        throw SystemException("Bolum adi bos olamaz.");
    }
}

Department::~Department() {
    for (Course* c : courses) {
        delete c;
    }
    for (User* u : users) {
        delete u;
    }
}

std::string Department::getName() const {
    return name;
}

void Department::addUser(User* user) {
    if (user == nullptr) {
        throw SystemException("Gecersiz kullanici.");
    }
    if (findUserByID(user->getID()) != nullptr) {
        delete user;
        throw SystemException("Bu ID ile kayitli bir kullanici zaten var.");
    }
    for (const User* existing : users) {
        if (existing->getUsername() == user->getUsername()) {
            delete user;
            throw SystemException("Bu kullanici adi zaten kullanilmaktadir.");
        }
    }
    users.push_back(user);
}

void Department::addCourse(Course* course) {
    if (course == nullptr) {
        throw SystemException("Gecersiz ders.");
    }
    if (findCourseByID(course->getID()) != nullptr) {
        delete course;
        throw SystemException("Bu ID ile kayitli bir ders zaten var.");
    }
    for (const Course* existing : courses) {
        if (existing->getCode() == course->getCode()) {
            delete course;
            throw SystemException("Bu ders kodu zaten kullanilmaktadir.");
        }
    }
    courses.push_back(course);
}

User* Department::authenticate(const std::string& username, const std::string& password) const {
    for (User* u : users) {
        if (u->checkAccount(username, password)) {
            return u;
        }
    }
    return nullptr;
}

User* Department::findUserByID(int userID) const {
    return findByID(users, userID);
}

Course* Department::findCourseByID(int courseID) const {
    return findByID(courses, courseID);
}

const std::vector<User*>& Department::getUsers() const {
    return users;
}

const std::vector<Course*>& Department::getCourses() const {
    return courses;
}

int Department::getStudentTotalCredits(const Student* student) const {
    if (student == nullptr) {
        return 0;
    }
    int total = 0;
    for (const Course* c : courses) {
        if (c->isEnrolled(student)) {
            total += c->getCredits();
        }
    }
    return total;
}

std::vector<Course*> Department::getStudentCourses(const Student* student) const {
    std::vector<Course*> result;
    if (student == nullptr) {
        return result;
    }
    for (Course* c : courses) {
        if (c->isEnrolled(student)) {
            result.push_back(c);
        }
    }
    return result;
}

std::vector<Course*> Department::getInstructorCourses(const Instructor* instructor) const {
    std::vector<Course*> result;
    if (instructor == nullptr) {
        return result;
    }
    for (Course* c : courses) {
        if (c->getInstructor() == instructor) {
            result.push_back(c);
        }
    }
    return result;
}

// Kredi sinirini denetler ve uygunsa ogrenciyi ilgili derse kaydeder.
void Department::enroll(Student* student, int courseID) {
    if (student == nullptr) {
        throw SystemException("Gecersiz ogrenci.");
    }
    Course* course = findCourseByID(courseID);
    if (course == nullptr) {
        throw SystemException("Ders bulunamadi.");
    }

    int currentCredits = getStudentTotalCredits(student);
    if (currentCredits + course->getCredits() > student->getMaxCredits()) {
        throw SystemException("Ogrencinin maksimum kredi siniri asiliyor.");
    }

    course->enrollStudent(student);
}

void Department::drop(Student* student, int courseID) {
    if (student == nullptr) {
        throw SystemException("Gecersiz ogrenci.");
    }
    Course* course = findCourseByID(courseID);
    if (course == nullptr) {
        throw SystemException("Ders bulunamadi.");
    }

    course->dropStudent(student);
}

void Department::listAllCourses() const {
    std::cout << "=== " << name << " Ders Listesi ===" << std::endl;
    if (courses.empty()) {
        std::cout << "Kayitli ders bulunmamaktadir." << std::endl;
        return;
    }
    for (const Course* c : courses) {
        c->printProperties();
    }
}

void Department::printStudentTranscript(const Student* student) const {
    if (student == nullptr) {
        throw SystemException("Gecersiz ogrenci.");
    }

    std::cout << "=== Transkript: " << student->getName()
        << " (Toplam Kredi: " << getStudentTotalCredits(student)
        << "/" << student->getMaxCredits() << ") ===" << std::endl;

    std::vector<Course*> enrolledCourses = getStudentCourses(student);
    if (enrolledCourses.empty()) {
        std::cout << "Ogrencinin kayitli oldugu ders bulunmamaktadir." << std::endl;
        return;
    }

    for (const Course* c : enrolledCourses) {
        const Enrollment* e = c->getEnrollment(student);
        std::cout << "ID: " << c->getID()
            << " | " << c->getCode() << " - " << c->getTitle()
            << " | Kredi: " << c->getCredits()
            << " | Durum: " << courseStatusToString(c->getStatus());

        if (c->getStatus() == CourseStatus::Finalized) {
            std::cout << " | Ortalama: " << std::fixed << std::setprecision(2)
                << e->calculateAverage()
                << " | Harf Notu: " << e->getFinalGrade();
        }
        std::cout << std::endl;
    }
}