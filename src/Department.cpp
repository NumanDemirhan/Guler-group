/*
 * Dosya : Department.cpp
 * Yazar : Eren Vatansevdim
 * Tarih : 26.12.2026
 * Aciklama : Department sinifinin bellek yonetimi, kimlik dogrulama ve ders koordinasyonu metotlari.
 */

#include "Department.h"
#include "Student.h"
#include "Course.h"
#include "SystemException.h"
#include "Templates.h"
#include <iostream>

Department::Department(const std::string& _name) : name(_name) {}

Department::~Department() {
	for (size_t i = 0; i < users.size(); i++) {
		delete users[i];
		users[i] = nullptr; // Dangling pointer olusmas�n diye
	}
	users.clear();

	for (size_t i = 0; i < courses.size(); i++) {
		delete courses[i];
		courses[i] = nullptr;
	}
	courses.clear();
}

// Get Functions
const std::string& Department::getName() const { return name; }
const std::vector<User*>& Department::getUsers() const { return users; }
const std::vector<Course*>& Department::getCourses() const { return courses; }

void Department::addUser(User* user) {
	if (user == nullptr) {
		throw SystemException("Gecersiz kullanici!");
	}
	users.push_back(user);
}

void Department::addCourse(Course* course) {
	if (course == nullptr) {
		throw SystemException("Gecersiz ders!");
	}
	courses.push_back(course);
}

void Department::listCourses() const {
	if (courses.empty()) {
		std::cout << "Aktif ders yoktur.\n";
		return;
	}
	for (size_t i = 0; i < courses.size(); i++) {
		if (courses[i] != nullptr) {
			courses[i]->printProperties();
		}
	}
}

User* Department::login(const std::string& user, const std::string& pass) const {
	for (size_t i = 0; i < users.size(); i++) {
		if (users[i] != nullptr && users[i]->checkAccount(user, pass)) {
			return users[i];
		}
	}
	throw SystemException("Hatali kullanici adi veya sifre!");
}

Course* Department::findCourse(int courseID) const {
	Course* course = findById(courses, courseID);
	if (course == nullptr) {
		throw SystemException("Ders bulunamadi!");
	}
	return course;
}

void Department::enroll(Student* s, int courseID) {
	if (s == nullptr) {
		throw SystemException("Gecersiz ogrenci!");
	}
	Course* course = findCourse(courseID);//Burada ekstradan hata f�rlatm�yoruz ��nk� findcourse i�ierisinde zaten var
	if (totalCredits(s->getID()) + course->getCredits() > s->getMaxCredits()) {//Burada limit kontrolu yapıyoruz maxCreditten fazla olmasın diye.
		throw SystemException("Kredi limiti asildi! Derse kayit yapilamadi.");
	}
	course->enroll(s);
}

void Department::dropCourse(int studentID, int courseID) {
	Course* course = findCourse(courseID);
	course->drop(studentID);
}

int Department::totalCredits(int studentID) const {
	int total = 0;
	for (size_t i = 0; i < courses.size(); i++) {
		if (courses[i] != nullptr && courses[i]->isStudentEnrolled(studentID)) {
			total += courses[i]->getCredits();
		}
	}
	return total;
}

void Department::printStudentGrades(int studentID) const {
	bool found = false;
	for (size_t i = 0; i < courses.size(); i++) {
		if (courses[i] != nullptr && courses[i]->isStudentEnrolled(studentID)) {
			found = true;
			courses[i]->printStudentGrade(studentID);
		}
	}
	if (!found) {
		std::cout << "Kayitli dersiniz bulunmamaktadir.\n";
	}
}