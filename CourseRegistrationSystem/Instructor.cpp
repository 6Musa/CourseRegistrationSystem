/*
 * Dosya: Instructor.cpp
 * Aciklama: Instructor sinifinin metot ve ogretim elemani menusu gerceklemelerini icerir.
 */

#include "Instructor.h"
#include "Assessment.h"
#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include "Utils.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

    // Ogretim elemaninin verdigi dersleri listeler.
    void listInstructorCourses(const Department& dept, const Instructor* instructor) {
        std::vector<Course*> myCourses = dept.getInstructorCourses(instructor);
        if (myCourses.empty()) {
            std::cout << "Size atanmis ders bulunmamaktadir." << std::endl;
            return;
        }
        for (const Course* c : myCourses) {
            c->printProperties();
        }
    }

    // Ogretim elemaninin yalnizca kendine ait derslerden birini secmesini saglar.
    Course* selectInstructorCourse(Department& dept, const Instructor* instructor) {
        std::vector<Course*> myCourses = dept.getInstructorCourses(instructor);
        if (myCourses.empty()) {
            throw SystemException("Size atanmis herhangi bir ders bulunmamaktadir.");
        }

        std::cout << "=== Verdiginiz Dersler ===" << std::endl;
        for (const Course* c : myCourses) {
            c->printProperties();
        }

        int courseID = readValue<int>("Islem yapmak istediginiz dersin ID'si: ");
        Course* selected = dept.findCourseByID(courseID);
        if (selected == nullptr || selected->getInstructor() != instructor) {
            throw SystemException("Bu ID ile size atanmis bir ders bulunamadi.");
        }
        return selected;
    }

    void handleAddAssessment(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        std::cout << "Mevcut toplam agirlik: " << course->getTotalWeight() << "/100" << std::endl;
        std::cout << "1. Sinav (Exam) | 2. Odev (Homework) | 3. Proje (Project)" << std::endl;
        int type = readValue<int>("Degerlendirme turu: ");

        std::string name;
        std::cout << "Degerlendirme adi: ";
        std::getline(std::cin, name);
        double weight = readValue<double>("Agirlik (1-100): ");

        if (type == 1) {
            double minScore = readValue<double>("Asgari gecme notu (yoksa 0): ");
            course->addAssessment(new Exam(name, weight, minScore));
        }
        else if (type == 2) {
            double maxScore = readValue<double>("En yuksek not (maxScore): ");
            course->addAssessment(new Homework(name, weight, maxScore));
        }
        else if (type == 3) {
            double bonusLimit = readValue<double>("Ek puan siniri (yoksa 0): ");
            course->addAssessment(new Project(name, weight, bonusLimit));
        }
        else {
            throw SystemException("Gecersiz degerlendirme turu.");
        }

        std::cout << "Degerlendirme basariyla eklendi. Yeni toplam agirlik: "
            << course->getTotalWeight() << "/100" << std::endl;
    }

    void handleChangePolicy(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        std::cout << "1. Letter Grading (AA-FF) | 2. Pass/Fail Grading (YT/YZ)" << std::endl;
        int policyType = readValue<int>("Yeni politika: ");

        if (policyType == 1) {
            course->setPolicy(new LetterGrading());
        }
        else if (policyType == 2) {
            course->setPolicy(new PassFailGrading());
        }
        else {
            throw SystemException("Gecersiz politika secimi.");
        }

        std::cout << "Notlandirma politikasi guncellendi." << std::endl;
    }

    void handleStartGrading(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        course->startGrading();
        std::cout << "Ders Grading durumuna gecirildi." << std::endl;
    }

    void handleEnterScore(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        course->printRoster();

        const std::vector<Assessment*>& assessments = course->getAssessments();
        if (assessments.empty()) {
            throw SystemException("Bu derste tanimli degerlendirme bulunmamaktadir.");
        }

        std::cout << "=== Degerlendirmeler ===" << std::endl;
        for (size_t i = 0; i < assessments.size(); ++i) {
            std::cout << i << ". " << assessments[i]->getName()
                << " (Agirlik: %" << assessments[i]->getWeight()
                << ", Maks: " << assessments[i]->getMaxScore() << ")" << std::endl;
        }

        int studentID = readValue<int>("Ogrenci ID: ");
        Student* student = dynamic_cast<Student*>(dept.findUserByID(studentID));
        if (student == nullptr) {
            throw SystemException("Bu ID ile kayitli bir ogrenci bulunamadi.");
        }

        int idx = readValue<int>("Degerlendirme indeksi: ");
        if (idx < 0) {
            throw SystemException("Gecersiz degerlendirme indeksi.");
        }
        double score = readValue<double>("Not: ");

        course->enterScore(student, static_cast<size_t>(idx), score);
        std::cout << "Not basariyla kaydedildi." << std::endl;
    }

    void handleFinalizeCourse(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        course->finalize();
        std::cout << "Ders sonlandirildi ve harf notlari kesinlestirildi." << std::endl;
        course->printRoster();
    }

    void handlePrintRoster(Department& dept, const Instructor* instructor) {
        Course* course = selectInstructorCourse(dept, instructor);
        course->printRoster();
    }

} // namespace

Instructor::Instructor(int userID, const std::string& name,
    const std::string& username, const std::string& password)
    : User(userID, name, username, password) {
}

std::string Instructor::getRole() const {
    return "Instructor";
}

// Ogretim elemani kullanicisi icin etkilesimli ders ve not yonetim menusunu calistirir.
void Instructor::showMenu(Department& dept) {
    Menu menu("Ogretim Elemani Menusu - " + getName(), "Oturumu Kapat");
    menu.addOption("Verdigim Dersleri Listele");
    menu.addOption("Derse Degerlendirme Ekle");
    menu.addOption("Dersin Notlandirma Politikasini Degistir");
    menu.addOption("Notlandirma Asamasina Gec (Open -> Grading)");
    menu.addOption("Ogrenci Notu Gir");
    menu.addOption("Dersi Sonlandir (Grading -> Finalized)");
    menu.addOption("Ders Ogrenci Listesini Goruntule");
    menu.addOption("Profil Bilgilerimi Goruntule");

    while (true) {
        int choice = menu.showAndGetChoice();
        if (choice == 0) {
            std::cout << "Oturum kapatildi." << std::endl;
            return;
        }

        try {
            switch (choice) {
            case 1: listInstructorCourses(dept, this); break;
            case 2: handleAddAssessment(dept, this); break;
            case 3: handleChangePolicy(dept, this); break;
            case 4: handleStartGrading(dept, this); break;
            case 5: handleEnterScore(dept, this); break;
            case 6: handleFinalizeCourse(dept, this); break;
            case 7: handlePrintRoster(dept, this); break;
            case 8: printProperties(); break;
            default: break;
            }
        }
        catch (const SystemException& ex) {
            std::cout << "Hata: " << ex.what() << std::endl;
        }
    }
}

void Instructor::printProperties() const {
    std::cout << "ID: " << getID()
        << " | Ad: " << getName()
        << " | Rol: " << getRole() << std::endl;
}