/*
 * Dosya: Student.h
 * Aciklama: User soyut sinifindan tureyen ve derslere kaydolabilen
 *           ogrenci kullanicisini (Student) tanimlar.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

 // Derslere kaydolan ogrenci sinifi.
class Student : public User {
private:
    int maxCredits;

public:
    Student(int userID, const std::string& name,
        const std::string& username, const std::string& password,
        int maxCredits = 30);

    int getMaxCredits() const;

    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // STUDENT_H
