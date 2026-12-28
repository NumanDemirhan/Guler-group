/*
 * Dosya: main.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 26.12.2026
 */

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "InputHelper.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"
#include <iostream>
#include <string>

 // ornek verileri sisteme yukler
void loadSampleData(Department& dept) {
    // Ogretim elemanlari (2 adet)
    Instructor* inst1 = new Instructor(1, "Ahmet Yilmaz", "ayilmaz", "12345", "Dr.");
    Instructor* inst2 = new Instructor(2, "Zeynep Arslan", "zarslan", "12345", "Doc. Dr.");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // Ogrenciler (5 adet)
    Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    Student* s3 = new Student(1003, "Mehmet Can", "mcan", "12345", 30);
    Student* s4 = new Student(1004, "Elif Sahin", "esahin", "12345", 7); // kredi limiti testi icin 7
    Student* s5 = new Student(1005, "Emre Celik", "ecelik", "12345", 30);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // Ders 101 (Harf notu, Exam + Homework + barajli Final)
    Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 30, inst1, new LetterGrading());
    c101->addAssessment(new Exam("Vize", 30.0));
    c101->addAssessment(new Homework("Odev", 20.0, 10.0));
    c101->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(c101);

    // Ders 102 (Harf notu, kapasite 2, Project dahil)
    Course* c102 = new Course(102, "Veri Yapilari", 4, 2, inst1, new LetterGrading());
    c102->addAssessment(new Exam("Vize", 30.0));
    c102->addAssessment(new Project("Proje", 30.0, 10.0));
    c102->addAssessment(new Exam("Final", 40.0, 40.0));
    dept.addCourse(c102);

    // Ders 103 (Gecti Kaldi politikasi)
    Course* c103 = new Course(103, "Algoritma Analizi", 4, 25, inst2, new PassFailGrading());
    c103->addAssessment(new Exam("Vize", 30.0));
    c103->addAssessment(new Homework("Odev", 20.0, 100.0));
    c103->addAssessment(new Exam("Final", 50.0, 35.0));
    dept.addCourse(c103);

    // Ders 104 (Harf notu, Homework + Project + Final)
    Course* c104 = new Course(104, "Yazilim Muhendisligi", 3, 25, inst2, new LetterGrading());
    c104->addAssessment(new Homework("Odev", 20.0, 20.0));
    c104->addAssessment(new Project("Proje", 40.0, 10.0));
    c104->addAssessment(new Exam("Final", 40.0, 40.0));
    dept.addCourse(c104);

    // Ornek ders kayitlari
    dept.enroll(s1, 101);
    dept.enroll(s2, 101);
    dept.enroll(s3, 101);

    dept.enroll(s1, 102); // Ders 102 kontenjani dolar (2/2)
    dept.enroll(s2, 102);

    dept.enroll(s3, 103);
    dept.enroll(s5, 103);

    dept.enroll(s4, 104); // Elif: 3/7 kredi
    dept.enroll(s5, 104);
}

int main() {
    Department dept("Bilgisayar Muhendisligi");
    try {
        loadSampleData(dept);
    }
    catch (const SystemException& e) {
        std::cerr << "Baslangic verileri yuklenirken hata: " << e.what() << "\n";
        return 1;
    }

    Menu mainMenu("Ana Menu");

    mainMenu.addItem("Giris yap", [&dept]() {
        std::cout << "Kullanici adini giriniz: ";
        std::string username = InputHelper::readLine();
        std::cout << "Sifreyi giriniz: ";
        std::string password = InputHelper::readLine();

        if (username.empty() || password.empty()) {
            throw SystemException("Kullanici adi ve sifre bos olamaz!");
        }

        User* user = dept.login(username, password);
        std::string roleText = (user->getRole() == "Student") ? "Ogrenci" : "Ogretim Elemani";
        std::cout << "Hos geldiniz, " << user->getName() << " (" << roleText << ")\n";

        user->showMenu(dept);
        });

    mainMenu.addItem("Dersleri listele", [&dept]() {
        dept.listCourses();
        });

    mainMenu.addItem("Cikis", [&mainMenu]() {
        std::cout << "Sistemden cikiliyor...\n";
        mainMenu.stop();
        });

    mainMenu.run();
    return 0;
}