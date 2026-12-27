/*
* Dosya : Instructor.cpp
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
* Aciklama : Instructor sinifinin metotlari ve 8 secenekli ogretim elemani menusu.
*/

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "SystemException.h"
#include <iostream>
#include <stdexcept>
#include <string>

Instructor::Instructor(int _userID, const std::string& _name, const std::string& _username,
	const std::string& _password, const std::string& _title)
	: User(_userID, _name, _username, _password), title(_title) {}

// Get Function
const std::string& Instructor::getTitle() const {
	return title;
}

// Set Function
void Instructor::setTitle(const std::string& newTitle) {
	if (newTitle.empty()) {
		return;
	}
	title = newTitle;
}

std::string Instructor::getRole() const {
	return "Instructor";
}

void Instructor::printProperties() const {
	std::cout << "Ogretim Elemani ID: " << getID()
		<< " | Unvan ve Ad: " << title << " " << getName()
		<< " | Kullanici Adi: " << getUsername() << '\n';
}

Course* Instructor::findOwnCourse(Department& dept, int courseID) const {
	Course* course = dept.findCourse(courseID);
	if (course->getInstructor() == nullptr || course->getInstructor()->getID() != getID()) {
		throw SystemException("Bu ders size ait degil! Yalnizca kendi derslerinizde islem yapabilirsiniz.");
	}
	return course;
}

void Instructor::showMenu(Department& dept) {
	while (true) {
		std::string userChoice;
		std::cout << "\n----- Ogretim Elemani Menusu -----\n"
			<< "1. Derslerimi goster\n"
			<< "2. Degerlendirme ekle\n"
			<< "3. Notlandirma politikasini degistir\n"
			<< "4. Not girisini baslat\n"
			<< "5. Not gir\n"
			<< "6. Notlari kesinlestir\n"
			<< "7. Not listesini goster\n"
			<< "8. Oturumu kapat\n"
			<< "Seciminiz: ";

		if (!std::getline(std::cin, userChoice)) {
			break;
		}
		if (userChoice.empty()) {
			continue;
		}

		try {
			if (userChoice == "1") {
				const std::vector<Course*>& allCourses = dept.getCourses();
				bool found = false;
				for (size_t i = 0; i < allCourses.size(); i++) {
					if (allCourses[i] != nullptr &&
						allCourses[i]->getInstructor() != nullptr &&
						allCourses[i]->getInstructor()->getID() == getID()) {
						found = true;
						allCourses[i]->printProperties();
					}
				}
				if (!found) {
					std::cout << "Uzerinize tanimli ders bulunmamaktadir.\n";
				}
			}
			else if (userChoice == "2") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				std::cout << "Degerlendirme turu (1: Exam, 2: Homework, 3: Project): ";
				std::string typeChoice;
				if (!std::getline(std::cin, typeChoice)) break;

				std::string assessmentName;
				std::cout << "Degerlendirme adi (orn. Midterm): ";
				if (!std::getline(std::cin, assessmentName)) break;

				std::cout << "Agirlik (%): ";
				if (!std::getline(std::cin, input)) break;
				double weight = std::stod(input);

				if (typeChoice == "1") {
					std::cout << "Asgari gecme notu (yoksa 0): ";
					if (!std::getline(std::cin, input)) break;
					double minScore = std::stod(input);
					course->addAssessment(new Exam(assessmentName, weight, minScore));
				}
				else if (typeChoice == "2") {
					std::cout << "Maksimum not (orn. 10): ";
					if (!std::getline(std::cin, input)) break;
					double maxScore = std::stod(input);
					course->addAssessment(new Homework(assessmentName, weight, maxScore));
				}
				else if (typeChoice == "3") {
					std::cout << "Bonus limiti (orn. 10, yoksa 0): ";
					if (!std::getline(std::cin, input)) break;
					double bonusLimit = std::stod(input);
					course->addAssessment(new Project(assessmentName, weight, bonusLimit));
				}
				else {
					std::cout << "Gecersiz degerlendirme turu!\n";
					continue;
				}
				std::cout << "Degerlendirme basariyla eklendi.\n";
			}
			else if (userChoice == "3") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				std::cout << "Notlandirma politikasi (1: Harf Notu, 2: Gecti/Kaldi): ";
				std::string policyChoice;
				if (!std::getline(std::cin, policyChoice)) break;

				if (policyChoice == "1") {
					course->setPolicy(new LetterGrading());
				}
				else if (policyChoice == "2") {
					course->setPolicy(new PassFailGrading());
				}
				else {
					std::cout << "Gecersiz politika secimi!\n";
					continue;
				}
				std::cout << "Notlandirma politikasi guncellendi.\n";
			}
			else if (userChoice == "4") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				course->startGrading();
				std::cout << "Not girisi baslatildi.\n";
			}
			else if (userChoice == "5") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				const std::vector<Assessment*>& assessments = course->getAssessments();
				if (assessments.empty()) {
					std::cout << "Bu derste tanimli degerlendirme bulunmamaktadir.\n";
					continue;
				}
				std::cout << "Degerlendirmeler:\n";
				for (size_t i = 0; i < assessments.size(); i++) {
					if (assessments[i] != nullptr) {
						std::cout << "  [" << i << "] " << assessments[i]->getName()
							<< " (Agirlik: %" << assessments[i]->getWeight()
							<< ", Maks: " << assessments[i]->getMaxScore() << ")\n";
					}
				}

				std::cout << "Ogrenci numarasi: ";
				if (!std::getline(std::cin, input)) break;
				int studentID = std::stoi(input);

				std::cout << "Degerlendirme indeksi: ";
				if (!std::getline(std::cin, input)) break;
				int index = std::stoi(input);

				std::cout << "Not: ";
				if (!std::getline(std::cin, input)) break;
				double score = std::stod(input);

				course->enterScore(studentID, index, score);
				std::cout << "Not basariyla kaydedildi.\n";
			}
			else if (userChoice == "6") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				course->finalizeGrades();
				std::cout << "Notlar kesinlestirildi.\n";
			}
			else if (userChoice == "7") {
				std::string input;
				std::cout << "Ders kimligi: ";
				if (!std::getline(std::cin, input)) break;
				Course* course = findOwnCourse(dept, std::stoi(input));

				course->printGradeList();
			}
			else if (userChoice == "8") {
				std::cout << "Oturum kapatiliyor...\n";
				return;
			}
			else {
				std::cout << "Gecersiz secim! Lutfen 1-8 arasinda bir deger giriniz.\n";
			}
		}
		catch (const std::invalid_argument&) {
			std::cout << "Hata: Gecersiz sayisal deger girdiniz.\n";
		}
		catch (const std::out_of_range&) {
			std::cout << "Hata: Girilen sayi sinirlarin disinda.\n";
		}
		catch (const std::exception& e) {
			std::cout << "Hata: " << e.what() << '\n';
		}
	}
}
