/*
 * Dosya: test_users.cpp
 * Aciklama: User, Student ve Instructor siniflarinin giris dogrulama,
 *           hata kontrolu ve polymorphism davranislarini test eder.
 */

#include <cassert>
#include <iostream>
#include <vector>

#include "Instructor.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"
#include "Utils.h"

 // Student sinifinin varsayilan/ozel kredi siniri ve hata kontrollerini test eder.
void testStudent() {
    Student s1(1001, "Ali Yilmaz", "ali", "1234");
    assert(s1.getID() == 1001);
    assert(s1.getName() == "Ali Yilmaz");
    assert(s1.getUsername() == "ali");
    assert(s1.getRole() == "Student");
    assert(s1.getMaxCredits() == 30);
    assert(s1.checkAccount("ali", "1234") == true);
    assert(s1.checkAccount("ali", "0000") == false);
    assert(s1.checkAccount("veli", "1234") == false);

    Student s2(1002, "Ayse Demir", "ayse", "abcd", 24);
    assert(s2.getMaxCredits() == 24);

    bool caughtInvalidID = false;
    try {
        Student badID(0, "Test", "test", "1234");
    }
    catch (const SystemException&) {
        caughtInvalidID = true;
    }
    assert(caughtInvalidID);

    bool caughtEmptyField = false;
    try {
        Student badName(1003, "", "test", "1234");
    }
    catch (const SystemException&) {
        caughtEmptyField = true;
    }
    assert(caughtEmptyField);

    bool caughtInvalidCredits = false;
    try {
        Student badCredits(1004, "Test", "test", "1234", 0);
    }
    catch (const SystemException&) {
        caughtInvalidCredits = true;
    }
    assert(caughtInvalidCredits);

    std::cout << "[BASARILI] Student testleri" << std::endl;
}

// Instructor sinifinin temel ozelliklerini ve hata kontrollerini test eder.
void testInstructor() {
    Instructor inst(2001, "Dr. Mehmet Kaya", "mkaya", "pass99");
    assert(inst.getID() == 2001);
    assert(inst.getName() == "Dr. Mehmet Kaya");
    assert(inst.getUsername() == "mkaya");
    assert(inst.getRole() == "Instructor");
    assert(inst.checkAccount("mkaya", "pass99") == true);
    assert(inst.checkAccount("mkaya", "wrong") == false);

    bool caughtEmptyPass = false;
    try {
        Instructor badInst(2002, "Dr. Test", "dtest", "");
    }
    catch (const SystemException&) {
        caughtEmptyPass = true;
    }
    assert(caughtEmptyPass);

    std::cout << "[BASARILI] Instructor testleri" << std::endl;
}

// User* listesi uzerinden polymorphism ve findByID entegrasyonunu test eder.
void testUserPolymorphism() {
    std::vector<User*> users;
    users.push_back(new Student(1001, "Ali Yilmaz", "ali", "1234", 30));
    users.push_back(new Instructor(2001, "Dr. Mehmet Kaya", "mkaya", "pass99"));

    User* foundStudent = findByID(users, 1001);
    assert(foundStudent != nullptr);
    assert(foundStudent->getRole() == "Student");

    User* foundInstructor = findByID(users, 2001);
    assert(foundInstructor != nullptr);
    assert(foundInstructor->getRole() == "Instructor");

    assert(findByID(users, 9999) == nullptr);

    std::cout << "--- Kullanici Bilgileri Ciktisi ---" << std::endl;
    for (User* u : users) {
        u->printProperties();
    }
    std::cout << "-----------------------------------" << std::endl;

    for (User* u : users) {
        delete u;
    }

    std::cout << "[BASARILI] User polymorphism ve findByID testleri" << std::endl;
}

int main() {
    testStudent();
    testInstructor();
    testUserPolymorphism();
    std::cout << "Tum Faz 3 testleri basariyla tamamlandi." << std::endl;
    return 0;
}