/*
 * Dosya: User.h
 * Aciklama: Sisteme giris yapan kullanicilar (Student ve Instructor) icin
 *           soyut ust sinifi (User) tanimlar.
 */

#ifndef USER_H
#define USER_H

#include <string>

class Department;

// Sisteme giris yapan tum kullanicilar icin soyut ust sinif.
class User {
private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int userID, const std::string& name,
        const std::string& username, const std::string& password);
    virtual ~User() = default;

    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    bool checkAccount(const std::string& user, const std::string& pass) const;

    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif // USER_H
