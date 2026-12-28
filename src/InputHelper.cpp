/*
 * Dosya : InputHelper.cpp
 * Yazar : Eren Vatansevdim
 * Tarih : 28.12.2026
 */
#include "InputHelper.h"
#include "SystemException.h"
#include <iostream>
#include <string>

int InputHelper::readInt() { // Kullanicidan gecerli bir integer alana kadar devam eder.
	while (true) {
		std::string line = readLine();
		try {
			size_t pos = 0;
			int value = std::stoi(line, &pos); // "eren123" gibi sayisiz baslayan girdi gelirse stoi invalid_argument firlatir ve catch'e duser.
			if (pos == line.size()) { // "123abc" gibi sayiyla baslayip harfle devam eden ifadeleri engeller.
				return value;
			}
		}
		catch (const std::exception&) {
		}
		std::cout << "Gecersiz giris! Lutfen bir tam sayi girin: ";
	}
}

double InputHelper::readDouble() { // Kullanicidan gecerli bir double alana kadar devam eder.
	while (true) {
		std::string line = readLine();
		try {
			size_t pos = 0;
			double value = std::stod(line, &pos); // Hatali girislerde stod (string to double) exception firlatir.
			if (pos == line.size()) { // "123.5abc" gibi sayiyla baslayip harfle devam eden ifadeleri engeller, readInt ile ayni calisir.
				return value;
			}
		}
		catch (const std::exception&) {
		}
		std::cout << "Gecersiz giris! Lutfen bir sayi girin: ";
	}
}
std::string InputHelper::readLine() {
	std::string line;
	if (!std::getline(std::cin, line)) {
		std::cin.clear(); // Burada error flag temizleniyor. cin.ignore()'dan farkli olarak,
		//hata durumunda cin'in hata bayragini sifirlamak icin kullanilir.
		throw SystemException("EOF'a ulasildi!");
	}
	return line;
}