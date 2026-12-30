/*
 * Dosya: Menu.h
 * Aciklama: Konsol tabanli nesne tabanli menu yapisini (Menu) tanimlar.
 */

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

 // Baslik, secenekler ve guvenli secim okuma islevini yoneten menu sinifi.
class Menu {
private:
    std::string title;
    std::string exitLabel;
    std::vector<std::string> options;

public:
    explicit Menu(const std::string& title, const std::string& exitLabel = "Cikis");

    void addOption(const std::string& option);
    int showAndGetChoice() const;
};

#endif // MENU_H
