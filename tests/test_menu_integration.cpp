/*
 * Dosya   : test_menu_integration.cpp
 * Yazar   : Mert Kaan Eroglu
 * Tarih   : 28.12.2026
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "MenuItem.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include "Templates.h"
#include "User.h"

#include <iostream>
#include <vector>

int main() {
    // 1. Templates testi
    std::cout << "--- 1. Templates Testi ---\n";
    validatePositive(4, "Kredi");
    std::cout << "Pozitif kredi kabul edildi.\n";

    try {
        validatePositive(-2, "Kredi");
    }
    catch (const SystemException& e) {
        std::cout << "Hata yakalandi: " << e.what() << "\n";
    }

    // 2. Command Pattern (MenuItem) testi
    std::cout << "\n--- 2. Command Pattern (MenuItem) Testi ---\n";
    MenuItem ornekKomut("Selam Ver", []() {
        std::cout << "MenuItem komutu calisti!\n";
        });
    std::cout << "Komut etiketi: " << ornekKomut.getLabel() << "\n";
    ornekKomut.execute();

    // 3. Giris (Login) testi
    std::cout << "\n--- 3. Giris (Login) Testi ---\n";
    Department dept("Bilgisayar Muhendisligi");

    Instructor* hoca = new Instructor(1, "Ahmet Yilmaz", "ayilmaz", "12345", "Dr.");
    Student* ali = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* ayse = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    Student* elif = new Student(1003, "Elif Sahin", "esahin", "12345", 6);

    dept.addUser(hoca);
    dept.addUser(ali);
    dept.addUser(ayse);
    dept.addUser(elif);

    User* girisYapan = dept.login("akaya", "12345");
    std::cout << "Giris basarili: " << girisYapan->getName()
        << " (" << girisYapan->getRole() << ")\n";

    try {
        dept.login("akaya", "hatali_sifre");
    }
    catch (const SystemException& e) {
        std::cout << "Hatali giris yakalandi: " << e.what() << "\n";
    }

    // 4. Ders kayit ve kural testleri
    std::cout << "\n--- 4. Ders Kayit ve Kural Testleri ---\n";
    Course* ntp = new Course(101, "Nesne Tabanli Programlama I", 4, 2, hoca, new LetterGrading());
    ntp->addAssessment(new Exam("Vize", 30.0));
    ntp->addAssessment(new Homework("Odev", 20.0, 10.0));
    ntp->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(ntp);

    Course* projeDersi = new Course(102, "Proje Dersi", 4, 10, hoca, new PassFailGrading());
    projeDersi->addAssessment(new Project("Proje", 40.0, 10.0));
    projeDersi->addAssessment(new Exam("Final", 60.0, 40.0));
    dept.addCourse(projeDersi);

    // findById testi
    Course* bulunan = findById(dept.getCourses(), 101);
    if (bulunan != nullptr) {
        std::cout << "findById ile ders bulundu: " << bulunan->getName() << "\n";
    }

    // Derse kayit testi
    dept.enroll(ali, 101);

    // Tekrar kayit testi
    try {
        dept.enroll(ali, 101);
    }
    catch (const SystemException& e) {
        std::cout << "Tekrar kayit engellendi: " << e.what() << "\n";
    }

    dept.enroll(ayse, 101);
    std::cout << "Ali ve Ayse 101 dersine kaydoldu.\n";

    // Kapasite asimi testi
    try {
        dept.enroll(elif, 101);
    }
    catch (const SystemException& e) {
        std::cout << "Kapasite asimi engellendi: " << e.what() << "\n";
    }

    // Kredi limiti testi
    dept.enroll(elif, 102);
    Course* algo = new Course(103, "Algoritmalar", 4, 10, hoca, new LetterGrading());
    dept.addCourse(algo);
    try {
        dept.enroll(elif, 103);
    }
    catch (const SystemException& e) {
        std::cout << "Kredi limiti asimi engellendi: " << e.what() << "\n";
    }

    // 5. Not girisi ve kesinlestirme testi
    std::cout << "\n--- 5. Not Girisi ve Kesinlestirme Testi ---\n";

    // Open durumunda not girisi testi
    try {
        ntp->enterScore(1001, 0, 70.0);
    }
    catch (const SystemException& e) {
        std::cout << "Open durumunda not girisi engellendi: " << e.what() << "\n";
    }

    ntp->startGrading();

    // Gecersiz not testi
    try {
        ntp->enterScore(1001, 1, 15.0);
    }
    catch (const SystemException& e) {
        std::cout << "Gecersiz not engellendi: " << e.what() << "\n";
    }

    // Not girisi testi
    ntp->enterScore(1001, 0, 70.0);
    ntp->enterScore(1001, 1, 8.0);
    ntp->enterScore(1001, 2, 60.0);

    ntp->enterScore(1002, 0, 85.0);
    ntp->enterScore(1002, 1, 10.0);
    ntp->enterScore(1002, 2, 35.0);

    ntp->finalizeGrades();
    ntp->printGradeList();

    // Finalized durumunda not girisi testi
    try {
        ntp->enterScore(1001, 0, 95.0);
    }
    catch (const SystemException& e) {
        std::cout << "Finalized durumunda not girisi engellendi: " << e.what() << "\n";
    }

    // 6. PassFailGrading ve Project testi
    std::cout << "\n--- 6. PassFailGrading ve Project Testi ---\n";
    dept.enroll(ali, 102);
    projeDersi->startGrading();

    projeDersi->enterScore(1001, 0, 110.0);
    projeDersi->enterScore(1001, 1, 100.0);

    projeDersi->enterScore(1003, 0, 100.0);
    projeDersi->enterScore(1003, 1, 35.0);

    projeDersi->finalizeGrades();
    projeDersi->printGradeList();

    std::cout << "\nTum testler tamamlandi.\n";
    return 0;
}