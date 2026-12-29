#ifndef DEPARTMENT_H
#define DEPARTMENT_H
/*
 * Dosya : Department.h
 * Yazar : Eren Vatansevdim
 * Tarih : 26.12.2026
 */
#include "User.h"
#include <string>
#include <vector>

class Student;
class Course;
class Department {
private:
	std::string name;
	std::vector<User*> users;
	std::vector<Course*> courses;
public:
	Department(const std::string& _name);
	Department(const Department&) = delete; // Otomatik copy constructor uretimini engeller (double free onlemek icin).
	Department& operator=(const Department&) = delete; // Kopyalama atamasini engeller.
	~Department();

	// Get Functions
	const std::string& getName() const;
	const std::vector<User*>& getUsers() const;
	const std::vector<Course*>& getCourses() const;

	void addUser(User* user);// Departmana kullanici ekler.
	void addCourse(Course* course);// Departmana ders ekler.
	void listCourses() const;// Dersleri listeler.

	User* login(const std::string& user, const std::string& pass) const; // Kullanicinin giris yapmasini saglar.
	Course* findCourse(int courseID) const;                              // ID'ye gore dersi bulur, yoksa hata firlatir.
	void enroll(Student* s, int courseID);                               // Ogrenciyi derse kaydeder.
	void dropCourse(int studentID, int courseID);                        // Ogrencinin dersi birakmasini saglar.
	int totalCredits(int studentID) const;                               // Ogrencinin toplam kredisini dondurur.
	void printStudentGrades(int studentID) const;                        // Ogrencinin notlarini yazdirir.
};
#endif // !DEPARTMENT_H