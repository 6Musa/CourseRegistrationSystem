/*
 * Dosya: Student.cpp
 * Aciklama: Student sinifinin metot ve ogrenci menusu gerceklemelerini icerir.
 */

#include "Student.h"
#include "Department.h"
#include "Menu.h"
#include "SystemException.h"
#include "Utils.h"

#include <iostream>

Student::Student(int userID, const std::string& name,
    const std::string& username, const std::string& password,
    int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        throw SystemException("Maksimum kredi (maxCredits) pozitif bir tam sayi olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

// Ogrenci kullanicisi icin etkilesimli islem menusunu calistirir.
void Student::showMenu(Department& dept) {
    Menu menu("Ogrenci Menusu - " + getName(), "Oturumu Kapat");
    menu.addOption("Tum Dersleri Listele");
    menu.addOption("Derse Kaydol");
    menu.addOption("Ders Birak");
    menu.addOption("Transkript ve Kayitli Derslerimi Goruntule");
    menu.addOption("Profil Bilgilerimi Goruntule");

    while (true) {
        int choice = menu.showAndGetChoice();
        if (choice == 0) {
            std::cout << "Oturum kapatildi." << std::endl;
            return;
        }

        try {
            switch (choice) {
            case 1:
                dept.listAllCourses();
                break;
            case 2: {
                dept.listAllCourses();
                int courseID = readValue<int>("Kaydolmak istediginiz dersin ID'si: ");
                dept.enroll(this, courseID);
                std::cout << "Derse kayit basariyla tamamlandi." << std::endl;
                break;
            }
            case 3: {
                dept.printStudentTranscript(this);
                int courseID = readValue<int>("Birakmak istediginiz dersin ID'si: ");
                dept.drop(this, courseID);
                std::cout << "Ders basariyla birakildi." << std::endl;
                break;
            }
            case 4:
                dept.printStudentTranscript(this);
                break;
            case 5:
                printProperties();
                break;
            default:
                break;
            }
        }
        catch (const SystemException& ex) {
            std::cout << "Hata: " << ex.what() << std::endl;
        }
    }
}

void Student::printProperties() const {
    std::cout << "ID: " << getID()
        << " | Ad: " << getName()
        << " | Rol: " << getRole()
        << " | Maks. Kredi: " << maxCredits << std::endl;
}