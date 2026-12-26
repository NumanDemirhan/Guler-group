#ifndef DEPARTMENT_H
#define DEPARTMENT_H
/*
* Dosya : Department.h
* Yazar : Eren Vatansevdim
* Tarih :24.12.2026
*/
#include "User.h"
#include <string>
#include <vector>
class Department {
	private:
		std::string Name;
		std::vector<User*> users;
		std::vector<Course*> courses;

	public:
		

};
#endif // !DEPARTMENT_H

