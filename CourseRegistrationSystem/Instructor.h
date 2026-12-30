/*
 * Dosya: Instructor.h
 * Aciklama: User soyut sinifindan tureyen ve dersleri yonetip notlandiran
 *           ogretim elemani kullanicisini (Instructor) tanimlar.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

 // Dersleri yoneten ve notlandiran ogretim elemani sinifi.
class Instructor : public User {
public:
    Instructor(int userID, const std::string& name,
        const std::string& username, const std::string& password);

    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // INSTRUCTOR_H