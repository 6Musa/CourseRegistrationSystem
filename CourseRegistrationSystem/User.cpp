/*
 * Dosya: User.cpp
 * Aciklama: User soyut sinifinin temel metot gerceklemelerini icerir.
 */

#include "User.h"
#include "SystemException.h"

User::User(int userID, const std::string& name,
    const std::string& username, const std::string& password)
    : userID(userID), name(name), username(username), password(password) {
    if (userID <= 0) {
        throw SystemException("Kullanici kimligi (userID) pozitif bir tam sayi olmalidir.");
    }
    if (name.empty() || username.empty() || password.empty()) {
        throw SystemException("Ad, kullanici adi ve sifre bos birakilamaz.");
    }
}

int User::getID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getUsername() const {
    return username;
}

// Verilen kullanici adi ve sifrenin kayitli bilgilerle eslesip eslesmedigini denetler.
bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return (username == user && password == pass);
}