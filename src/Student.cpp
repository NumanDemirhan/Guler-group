/*
 * Dosya : Student.cpp
 * Yazar : Eren Vatansevdim
 * Tarih : 26.12.2026
 */

#include "Student.h"
#include "Department.h"
#include <iostream>
#include <stdexcept>
#include <string>

Student::Student(int _userID, const std::string& _name, const std::string& _username,
	const std::string& _password, int _maxCredits)
	: User(_userID, _name, _username, _password), maxCredits(_maxCredits) {
	if (_maxCredits <= 0) {
		throw std::invalid_argument("Maksimum kredi pozitif olmalidir!");
	}
}

int Student::getMaxCredits() const {
	return maxCredits;
}

void Student::setMaxCredits(int newMaxCredits) {
	if (newMaxCredits <= 0) {
		return;
	}
	maxCredits = newMaxCredits;
}

std::string Student::getRole() const {
	return "Student";
}

void Student::showMenu(Department& dept) {
	while (true) {
		std::string userChoice;
		std::cout << "\n----- Ogrenci Menusu -----\n"
			<< "1. Dersleri listele\n"
			<< "2. Derse kaydol\n"
			<< "3. Dersi birak\n"
			<< "4. Derslerimi ve notlarimi goster\n"
			<< "5. Oturumu kapat\n"
			<< "Seciminiz: ";

		if (!std::getline(std::cin, userChoice)) {
			break;
		}
		if (userChoice.empty()) {
			continue;
		}

		if (userChoice == "1") {
			dept.listCourses();
		}
		else if (userChoice == "2") {
			std::cout << "Ders kimligi: ";
			std::string idInput;
			if (!std::getline(std::cin, idInput)) {
				break;
			}
			try {
				int courseID = std::stoi(idInput);
				dept.enroll(this, courseID);
				std::cout << "Derse kaydoldunuz. Toplam kredi: "
					<< dept.totalCredits(getID()) << "/" << maxCredits << '\n';
			}
			catch (const std::invalid_argument&) {
				std::cout << "Hata: Gecersiz ders kimligi girdiniz.\n";
			}
			catch (const std::exception& e) {
				std::cout << "Hata: " << e.what() << '\n';
			}
		}
		else if (userChoice == "3") {
			std::cout << "Birakmak istediginiz ders kimligi: ";
			std::string idInput;
			if (!std::getline(std::cin, idInput)) {
				break;
			}
			try {
				int courseID = std::stoi(idInput);
				dept.dropCourse(getID(), courseID);
				std::cout << "Dersten ayrildiniz. Toplam kredi: "
					<< dept.totalCredits(getID()) << "/" << maxCredits << '\n';
			}
			catch (const std::invalid_argument&) {
				std::cout << "Hata: Gecersiz ders kimligi girdiniz.\n";
			}
			catch (const std::exception& e) {
				std::cout << "Hata: " << e.what() << '\n';
			}
		}
		else if (userChoice == "4") {
			dept.printStudentGrades(getID());
		}
		else if (userChoice == "5") {
			std::cout << "Oturum kapatiliyor...\n";
			return;
		}
		else {
			std::cout << "Gecersiz secim! Lutfen 1-5 arasinda bir deger giriniz.\n";
		}
	}
}

void Student::printProperties() const {
	std::cout << "Ogrenci No: " << getID()
		<< " | Ad Soyad: " << getName()
		<< " | Kullanici Adi: " << getUsername()
		<< " | Maksimum Kredi: " << maxCredits << '\n';
}
