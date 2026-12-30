/*
 * Dosya: Menu.cpp
 * Aciklama: Menu sinifinin goruntuleme ve secim dogrulama gerceklemelerini icerir.
 */

#include "Menu.h"
#include "Utils.h"

#include <iostream>

Menu::Menu(const std::string& title, const std::string& exitLabel)
    : title(title), exitLabel(exitLabel) {
}

void Menu::addOption(const std::string& option) {
    options.push_back(option);
}

int Menu::showAndGetChoice() const {
    std::cout << "\n=== " << title << " ===" << std::endl;
    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << (i + 1) << ". " << options[i] << std::endl;
    }
    std::cout << "0. " << exitLabel << std::endl;

    while (true) {
        int choice = readValue<int>("Seciminiz: ");
        if (choice >= 0 && choice <= static_cast<int>(options.size())) {
            return choice;
        }
        std::cout << "Gecersiz secim. Lutfen 0 ile " << options.size()
            << " arasinda bir deger giriniz." << std::endl;
    }
}