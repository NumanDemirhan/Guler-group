#ifndef DEPARTMENT_H
#define DEPARTMENT_H
/*
* Dosya : Department.h
* Yazar : Eren Vatansevdim
* Tarih :26.12.2026 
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
		Department(const Department&) = delete;//ekstradan otomatikk copy constructor üretmesini engelliyoruz.
		Department& operator=(const Department&) = delete;
		~Department();


		//Get Functions
		const std::string& getName() const; 
		const std::vector<User*>& getUsers() const;
		const std::vector<Course*>& getCourses() const;



		void addUser(User* user); 
		void addCourse(Course* course);
		void listCourses() const;


		User* login(const std::string& user, const std::string& pass) const;
		Course* findCourse(int courseID) const; 
		void enroll(Student* s, int courseID);
		void dropCourse(int studentID, int courseID);
		int totalCredits(int studentID) const;
		void printStudentGrades(int studentID) const;

};
#endif // !DEPARTMENT_H

