/*
 * Dosya : Student.cpp
 * Yazar : Eren Vatansevdim
 * Tarih : 26.12.2026
 */

#include "Student.h"
#include "Department.h"
#include "InputHelper.h"
#include "Menu.h"
#include "Templates.h"
#include <iostream>

Student::Student(int _userID, const std::string& _name, const std::string& _username,
	const std::string& _password, int _maxCredits)
	: User(_userID, _name, _username, _password), maxCredits(_maxCredits) {
	validatePositive(_maxCredits, "Maksimum kredi");
}

// Get Function
int Student::getMaxCredits() const {
	return maxCredits;
}

// Set Function
void Student::setMaxCredits(int newMaxCredits) {
	validatePositive(newMaxCredits, "Maksimum kredi");
	maxCredits = newMaxCredits;
}

std::string Student::getRole() const {
	return "Student";
}

void Student::showMenu(Department& dept) {
	Menu menu("Ogrenci Menusu");

	menu.addItem("Dersleri listele", [&dept]() {
		dept.listCourses();
	});

	menu.addItem("Derse kaydol", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		int courseID = InputHelper::readInt();
		dept.enroll(this, courseID);
		std::cout << "Derse kaydoldunuz. Toplam kredi: "
			<< dept.totalCredits(getID()) << "/" << maxCredits << "\n";
	});

	menu.addItem("Dersi birak", [this, &dept]() {
		std::cout << "Birakmak istediginiz ders kimligi: ";
		int courseID = InputHelper::readInt();
		dept.dropCourse(getID(), courseID);
		std::cout << "Dersten ayrildiniz. Toplam kredi: "
			<< dept.totalCredits(getID()) << "/" << maxCredits << "\n";
	});

	menu.addItem("Derslerimi ve notlarimi goster", [this, &dept]() {
		dept.printStudentGrades(getID());
	});

	menu.addItem("Oturumu kapat", [&menu]() {
		std::cout << "Oturum kapatiliyor...\n";
		menu.stop();
	});

	menu.run();
}

void Student::printProperties() const {
	std::cout << "Ogrenci No: " << getID()
		<< " | Ad Soyad: " << getName()
		<< " | Kullanici Adi: " << getUsername()
		<< " | Maksimum Kredi: " << maxCredits << std::endl;
}
