/*
 * Dosya    : Instructor.cpp
 * Yazar    : NUman Demirhan
 * Tarih    : 28.12.2026
 * Aciklama : Ogretim elemani sinifinin metotlari ve 8 secenekli yonetim menusu.
 */

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"
#include "InputHelper.h"
#include "SystemException.h"
#include <iostream>
#include <string>
#include <vector>

// Yapici: unvan bos girilirse hata firlatir.
Instructor::Instructor(int _userID, const std::string& _name, const std::string& _username,const std::string& _password, const std::string& _title)
	: User(_userID, _name, _username, _password), title(_title) {
	if (_title.empty()) {
		throw SystemException("Akademik unvan bos olamaz!");
	}
}

// Akademik unvani dondurur.
const std::string& Instructor::getTitle() const {
	return title;
}

// Akademik unvani gunceller; bos deger kabul edilmez.
void Instructor::setTitle(const std::string& newTitle) {
	if (newTitle.empty()) {
		throw SystemException("Akademik unvan bos olamaz!");
	}
	title = newTitle;
}

// Kullanici rolunu ekranda gostermek icin dondurur. studentse bu deðil student ckassýndaki döner
std::string Instructor::getRole() const {
	return "Instructor";
}

// Ogretim elemaninin temel bilgilerini ekrana yazdirir.
void Instructor::printProperties() const {
	std::cout << "Ogretim Elemani ID: " << getID()
		<< " | Unvan ve Ad: " << title << " " << getName()
		<< " | Kullanici Adi: " << getUsername() << '\n';
}

// Dersi bulur ve sadece bu hocanin kendi dersi olup olmadigini kontrol eder.
Course* Instructor::findOwnCourse(Department& dept, int courseID) const {
	Course* course = dept.findCourse(courseID);
	if (course->getInstructor() == nullptr || course->getInstructor()->getID() != getID()) {
		throw SystemException("Bu ders size ait degil! Yalnizca kendi derslerinizde islem yapabilirsiniz.");
	}
	return course;
}

// Ogretim elemani menusunu Menu ve InputHelper siniflariyla calistirir.
void Instructor::showMenu(Department& dept) {
	Menu menu("Ogretim Elemani Menusu");

	// 1. Hocanin kendi derslerini listeler.
	menu.addItem("Derslerimi goster", [this, &dept]() {
		const std::vector<Course*>& dersler = dept.getCourses(); //derslerin listesini çektim
		bool bulundu = false;

		for (int i = 0; i < dersler.size(); ++i) {
			if (dersler[i] != nullptr && dersler[i]->getInstructor() != nullptr && dersler[i]->getInstructor()->getID() == getID()) {
				//burada if kurs kendisinin mi diye bakýyo aslýnda
				dersler[i]->printProperties();
				bulundu = true;
			}
		}

		if (!bulundu) {
			std::cout << "Uzerinize tanimli ders bulunmamaktadir.\n";
		}
	});

	// 2. Open durumundaki bir derse Exam, Homework veya Project ekler.
	menu.addItem("Degerlendirme ekle", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt()); // kendi kurslarýný çektik

		if (course->getStatus() != CourseStatus::Open) { // açýk deðilse ekleyemez
			throw SystemException("Degerlendirme sadece Open durumundayken eklenir.");
		}

		std::cout << "Degerlendirme turu (1: Exam, 2: Homework, 3: Project): ";
		int tur = InputHelper::readInt();
		if (tur < 1 || tur > 3) {
			throw SystemException("Gecersiz degerlendirme turu! Lutfen 1-3 arasinda secim yapiniz.");
		}

		std::cout << "Degerlendirme adi (orn. Midterm): ";
		std::string ad = InputHelper::readLine();
		std::cout << "Agirlik (%): ";
		double agirlik = InputHelper::readDouble();

		Assessment* yeni = nullptr;
		if (tur == 1) {
			std::cout << "Asgari gecme notu (yoksa 0): ";
			double minNot = InputHelper::readDouble();
			yeni = new Exam(ad, agirlik, minNot);
		}
		else if (tur == 2) {
			std::cout << "Maksimum not (orn. 10): ";
			double maxNot = InputHelper::readDouble();
			yeni = new Homework(ad, agirlik, maxNot);
		}
		else {
			std::cout << "Bonus limiti (orn. 10, yoksa 0): ";
			double bonus = InputHelper::readDouble();
			yeni = new Project(ad, agirlik, bonus);
		}

		// addAssessment hata firlatirsa ayrilan bellek bosa cikmasin diye silinir.
		try {
			course->addAssessment(yeni);
		}
		catch (...) { //... catch all demek bu yüzden addAssesment throwunu yakaladý delete etti sonra geri throwladý aynýsýný
			delete yeni;
			throw;
		}
		std::cout << "Degerlendirme basariyla eklendi.\n";
	});

	// 3. Open durumundaki bir dersin notlandirma politikasini degistirir.
	menu.addItem("Notlandirma politikasini degistir", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt());

		if (course->getStatus() != CourseStatus::Open) {
			throw SystemException("Politika sadece Open durumunda degistirilebilir.");
		}

		std::cout << "Notlandirma politikasi (1: Harf Notu, 2: Gecti/Kaldi): ";
		int secim = InputHelper::readInt();

		GradingPolicy* politika = nullptr;
		if (secim == 1) {
			politika = new LetterGrading();
		}
		else if (secim == 2) {
			politika = new PassFailGrading();
		}
		else {
			throw SystemException("Gecersiz politika secimi! Lutfen 1 veya 2 giriniz.");
		}

		// setPolicy hata firlatirsa bellek sizintisi olmamasi icin silinir.
		try {
			course->setPolicy(politika);
		}
		catch (...) {
			delete politika;
			throw;
		}
		std::cout << "Notlandirma politikasi guncellendi.\n";
	});

	// 4. Agirlik toplami 100 ve politikasi hazir olan dersi Grading durumuna alir.
	menu.addItem("Not girisini baslat", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt());

		if (course->getPolicy() == nullptr) {
			throw SystemException("Not girisi baslatilmadan once dersin notlandirma politikasi belirlenmelidir.");
		}

		course->startGrading();
		std::cout << "Not girisi baslatildi.\n";
	});

	// 5. Grading durumundaki bir derste ogrencinin bir notunu kaydeder.
	menu.addItem("Not gir", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt());

		if (course->getStatus() != CourseStatus::Grading) {
			throw SystemException("Not girisi sadece Grading durumunda yapilir.");
		}

		const std::vector<Assessment*>& assessments = course->getAssessments(); // not deðil vize final falan burasý
		if (assessments.empty()) {
			std::cout << "Bu derste tanimli degerlendirme bulunmamaktadir.\n";
			return;
		}

		std::cout << "Degerlendirmeler:\n";
		for (int i = 0; i < assessments.size(); ++i) {
			if (assessments[i] != nullptr) {
				std::cout << "  [" << i << "] " << assessments[i]->getName()
					<< " (Agirlik: %" << assessments[i]->getWeight()
					<< ", Maks: " << assessments[i]->getMaxScore() << ")\n";
			}
		}

		std::cout << "Ogrenci numarasi: ";
		int studentID = InputHelper::readInt();
		std::cout << "Degerlendirme indeksi: ";
		int index = InputHelper::readInt();
		std::cout << "Not: ";
		double score = InputHelper::readDouble();

		course->enterScore(studentID, index, score);
		std::cout << "Not basariyla kaydedildi.\n";
	});

	// 6. Ortalama ve harf notlarini hesaplayip dersi Finalized yapar.
	menu.addItem("Notlari kesinlestir", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt());

		course->finalizeGrades();
		std::cout << "Notlar kesinlestirildi.\n";
	});

	// 7. Secilen dersin not listesini ekrana yazdirir.
	menu.addItem("Not listesini goster", [this, &dept]() {
		std::cout << "Ders kimligi: ";
		Course* course = findOwnCourse(dept, InputHelper::readInt());

		course->printGradeList();
	});

	// 8. Menuyu kapatip ana menuye doner.
	menu.addItem("Oturumu kapat", [&menu]() {
		std::cout << "Oturum kapatiliyor...\n";
		menu.stop();
	});

	menu.run();
}
