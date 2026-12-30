/*
 * Dosya: main.cpp
 * Aciklama: Ornek veri setini yukleyen ve kullanici girisi ile ders kayit/not
 *           sistemini baslatan ana uygulama dosyasidir.
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"

#include <iostream>
#include <string>

 // Sisteme baslangic kullanicilarini, derslerini ve ornek kayitlari yukler.
void loadSampleData(Department& dept) {
    Instructor* inst1 = new Instructor(2001, "Dr. Mehmet Kaya", "mkaya", "1234");
    Instructor* inst2 = new Instructor(2002, "Dr. Zeynep Arslan", "zarslan", "1234");

    Student* st1 = new Student(1001, "Ali Yilmaz", "ali", "1234", 30);
    Student* st2 = new Student(1002, "Ayse Demir", "ayse", "1234", 12);
    Student* st3 = new Student(1003, "Mehmet Can", "mcan", "1234", 30);

    dept.addUser(inst1);
    dept.addUser(inst2);
    dept.addUser(st1);
    dept.addUser(st2);
    dept.addUser(st3);

    Course* c1 = new Course(101, "CS101", "Programlamaya Giris", 6, 2, inst1, new LetterGrading());
    c1->addAssessment(new Exam("Midterm", 30.0));
    c1->addAssessment(new Homework("Homework 1", 20.0, 10.0));
    c1->addAssessment(new Exam("Final", 50.0, 40.0));

    Course* c2 = new Course(102, "CS201", "Nesne Tabanli Programlama", 6, 30, inst1, new LetterGrading());
    c2->addAssessment(new Exam("Midterm", 40.0));
    c2->addAssessment(new Project("Term Project", 60.0, 10.0));

    Course* c3 = new Course(103, "CS301", "Seminer", 4, 20, inst2, new PassFailGrading());

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);

    dept.enroll(st1, 101);
    dept.enroll(st1, 102);
    dept.enroll(st2, 102);
}

void printSampleAccounts() {
    std::cout << "\n--- Ornek Giris Bilgileri ---" << std::endl;
    std::cout << "Ogretim Elemanlari : mkaya / 1234  |  zarslan / 1234" << std::endl;
    std::cout << "Ogrenciler         : ali / 1234 (30 kr)  |  ayse / 1234 (12 kr)  |  mcan / 1234 (30 kr)" << std::endl;
}

int main() {
    try {
        Department dept("Matematik ve Bilgisayar Bilimleri");
        loadSampleData(dept);

        Menu mainMenu("Ders Kayit ve Not Sistemi", "Programdan Cik");
        mainMenu.addOption("Sisteme Giris Yap");
        mainMenu.addOption("Tum Dersleri Goruntule");
        mainMenu.addOption("Ornek Hesap Bilgilerini Goster");

        printSampleAccounts();

        while (true) {
            int choice = mainMenu.showAndGetChoice();
            if (choice == 0) {
                std::cout << "Program sonlandirildi." << std::endl;
                break;
            }

            if (choice == 1) {
                std::string username;
                std::string password;

                std::cout << "Kullanici adi: ";
                std::getline(std::cin, username);
                std::cout << "Sifre: ";
                std::getline(std::cin, password);

                User* user = dept.authenticate(username, password);
                if (user == nullptr) {
                    std::cout << "Hata: Kullanici adi veya sifre hatali." << std::endl;
                }
                else {
                    std::cout << "Hos geldiniz, " << user->getName()
                        << " (" << user->getRole() << ")." << std::endl;
                    user->showMenu(dept);
                }
            }
            else if (choice == 2) {
                dept.listAllCourses();
            }
            else if (choice == 3) {
                printSampleAccounts();
            }
        }
    }
    catch (const SystemException& ex) {
        std::cerr << "Sistem hatasi: " << ex.what() << std::endl;
        return 1;
    }
    catch (const std::exception& ex) {
        std::cerr << "Beklenmeyen hata: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}