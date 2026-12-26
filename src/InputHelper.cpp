/*
 * Dosya: InputHelper.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 25.12.2026
 */



#include "InputHelper.h"
#include "SystemException.h"
#include <iostream>
#include <sstream>
#include <string>

int InputHelper::readInt() {
    while (true) {
        std::string line = readLine();
        std::istringstream iss(line);
        int value = 0;

        if ((iss >> value) && (iss >> std::ws).eof()) {
            return value;
        }

        std::cout << "Gecersiz giris! Lutfen bir tam sayi girin: ";
    }
}

double InputHelper::readDouble() {
    while (true) {
        std::string line = readLine();
        std::istringstream iss(line);
        double value = 0.0;

        if ((iss >> value) && (iss >> std::ws).eof()) {
            return value;
        }

        std::cout << "Gecersiz giris! Lutfen bir sayi girin: ";
    }
}

std::string InputHelper::readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cin.clear();
        throw SystemException("Girdi akisi sonlandi (EOF).");
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    return line;
}