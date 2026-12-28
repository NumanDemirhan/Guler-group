/*
 * Dosya : test_student_department.cpp
 * Yazar : Eren Vatansevdim
 * Tarih : 28.12.2026
 */

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"
#include "SystemException.h"
#include <iostream>

int main() {
	// Gecersiz kredi testi
	std::cout << "--- Gecersiz Kredi Testi ---\n";
	try {
		Student ErenVatansevdimHatali(1, "ErenVatansevdim", "erenV", "eren123", -12);
	}
	catch (const SystemException& e) {
		std::cout << "Hata : " << e.what() << "\n";
	}

	Department dept("Bilgisayar Muhendisligi");

	Student* ErenVatansevdim = new Student(17, "ErenVatansevdim", "erenV", "eren123", 6);
	Instructor* h1 = new Instructor(1, "Serel Akyol", "serel", "1234", "Dr.");
	Instructor* h2 = new Instructor(2, "Ahmet Demir", "ahmet", "1234", "Dr.");

	dept.addUser(ErenVatansevdim);
	dept.addUser(h1);
	dept.addUser(h2);

	Course* c1 = new Course(101, "Numerical Methods", 4, 2, h1);
	Course* c2 = new Course(102, "Difransiyel Denklemler", 4, 2, h2);

	dept.addCourse(c1);
	dept.addCourse(c2);

	// Giris ve polimorfizm testi
	std::cout << "\n--- Login ve Polimorfizm Testi ---\n";
	User* u = dept.login("erenV", "eren123");
	std::cout << "Rol: " << u->getRole() << "\n";
	u->printProperties();

	// Hatali giris testi
	std::cout << "\n--- Hatali Login Testi ---\n";
	try {
		dept.login("erenV", "yanlis");
	}
	catch (const SystemException& e) {
		std::cout << "Hata : " << e.what() << "\n";
	}

	// Derse kayit ve kredi limiti testi (max 6 kredi)
	std::cout << "\n--- Kayit ve Kredi Limiti Testi ---\n";
	dept.enroll(ErenVatansevdim, 101);
	std::cout << "Numerical Methods eklendi. Toplam kredi: " << dept.totalCredits(ErenVatansevdim->getID()) << "\n";

	try {
		dept.enroll(ErenVatansevdim, 102); //Case : 8 > 6
	}
	catch (const SystemException& e) {
		std::cout << "Hata : " << e.what() << "\n";
	}

	// Ders birakma testi
	std::cout << "\n--- Ders Birakma Testi ---\n";
	dept.dropCourse(ErenVatansevdim->getID(), 101);
	std::cout << "Numerical Methods birakildi. Toplam kredi: " << dept.totalCredits(ErenVatansevdim->getID()) << "\n";

	// Olmayan ders testi
	std::cout << "\n--- Olmayan Ders Testi ---\n";
	try {
		dept.findCourse(912);
	}
	catch (const SystemException& e) {
		std::cout << "Hata : " << e.what() << "\n";
	}

	std::cout << "\n--- InputHelper Testi ---\n";

	std::cout << "Tam sayi girin: ";
	int x = InputHelper::readInt();

	std::cout << "Girilen: " << x << "\n";




	std::cout << "Ondalikli sayi girin: ";

	double y = InputHelper::readDouble();
	
	std::cout << "Girilen: " << y << "\n";

	return 0;
}