/*
 * Dosya: main.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 26.12.2026
 */

#include "InputHelper.h"
#include "Menu.h"
#include "SystemException.h"
#include "Templates.h"
#include <iostream>
#include <string>

int main() {
    Menu mainMenu("Ders Kayit ve Not Sistemi - Ana Menu");

    mainMenu.addItem("Giris yap", []() {
        std::cout << "Kullanici adi: ";
        std::string username = InputHelper::readLine();
        std::cout << "Sifre: ";
        std::string password = InputHelper::readLine();

        if (username.empty() || password.empty()) {
            throw SystemException("Kullanici adi ve sifre bos olamaz!");
        }

        std::cout << "[Taslak] Giris denemesi alindi: " << username << "\n";
        });

    mainMenu.addItem("Dersleri listele", []() {
        
        std::cout << "[Taslak] Ders listesi entegrasyon sonrasi burada gorunecek.\n";
        });

    mainMenu.addItem("Cikis", [&mainMenu]() {
        std::cout << "Sistemden cikiliyor...\n";
        mainMenu.stop();
        });

    mainMenu.run();
    return 0;
}