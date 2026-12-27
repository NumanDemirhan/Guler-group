#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
/*
* Dosya : Student.h
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
*/

class Student :public User{
	private:
		int maxCredits;
	public:
		Student(int _userID, const std::string& _name, const std::string& _username,
			const std::string& _password, int _maxCredits = 30);
		
		int getMaxCredits() const;//Get Function
		
		void setMaxCredits(int newMaxCredits);//Set Function.

		std::string getRole() const override;
		void showMenu(Department& dept) override;
		void printProperties() const override;
};
#endif // STUDENT_H
