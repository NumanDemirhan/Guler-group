/*
 * Dosya: Menu.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 26.12.2026
 */

#include "Menu.h"
#include "InputHelper.h"
#include "SystemException.h"
#include <exception>
#include <iostream>
#include <utility>

Menu::Menu(const std::string& title)
    : title(title), running(false) {
}

void Menu::addItem(const std::string& label, std::function<void()> action) {
    items.emplace_back(label, std::move(action));
}

void Menu::stop() {
    running = false;
}

void Menu::run() {
    if (items.empty()) {
        return;
    }

    running = true;
    while (running) {
        std::cout << "\n=== " << title << " ===\n";
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << (i + 1) << ". " << items[i].getLabel() << "\n";
        }
        std::cout << "Seciminiz: ";

        int choice = 0;
        try {
            choice = InputHelper::readInt();
        }
        catch (const SystemException& e) {
            std::cout << "Hata: " << e.what() << "\n";
            break; // EOF durumunda sonsuz donguye girmemek icin cik
        }

        if (choice < 1 || static_cast<size_t>(choice) > items.size()) {
            std::cout << "Gecersiz secim! Lutfen 1 ile " << items.size()
                << " arasinda bir deger girin.\n";
            continue;
        }

        try {
            items[static_cast<size_t>(choice - 1)].execute();
        }
        catch (const SystemException& e) {
            std::cout << "Hata: " << e.what() << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Beklenmeyen hata: " << e.what() << "\n";
        }
    }
}