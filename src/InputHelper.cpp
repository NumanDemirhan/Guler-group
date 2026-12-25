/*
 * Dosya: InputHelper.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 25.12.2026
 */


#include "InputHelper.h"
#include "SystemException.h"
#include <iostream>
#include <limits>
#include <string>

int InputHelper::readint() {
    int value;
    while (true) {
        std::cin >> value;

        if (std::cin.fail()) {
            if (std::cin.eof()) { //end of file
                std::cin.clear();
                throw SystemException("Girdi akisi sonlandi (EOF).");
            } 
            std::cin.clear(); // Hata bayragini temizle
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Bozuk girdiyi tampondan at.
            std::cout << "Gecersiz giris! Lutfen bir tam sayi girin: ";
        }
        else {
            // Satir sonundaki '\n' ve fazlaliklari temizle (sonraki readLine() bos okumasin)
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

double InputHelper::readDouble() {
    double value;
    while (true) {
        std::cin >> value;

        if (std::cin.fail()) {
            if (std::cin.eof()) {
                std::cin.clear();
                throw SystemException("Girdi akisi sonlandi (EOF).");
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Gecersiz giris! Lutfen bir sayi girin: ";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

std::string InputHelper::readLine() {
    std::string line;
    std::getline(std::cin, line);

    if (std::cin.fail()) {
        std::cin.clear();
        throw SystemException("Metin girdisi okunamadi.");
    }

    return line;
}