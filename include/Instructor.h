#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H
#include "User.h"
#include <string>
/*
* Dosya : Instructor.h
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
* Aciklama : Ogretim elemani sinifi ve 8 secenekli yonetim menusu bildirimi.
*/
class Course;

class Instructor : public User {
private:
	std::string title;

	// Ogretim elemaninin sadece kendi dersine erismesini kontrol eden yardimci fonksiyon.
	Course* findOwnCourse(Department& dept, int courseID) const;

public:
	Instructor(int _userID, const std::string& _name, const std::string& _username,
		const std::string& _password, const std::string& _title);

	// Get Function
	const std::string& getTitle() const;

	// Set Function
	void setTitle(const std::string& newTitle);

	std::string getRole() const override;
	void showMenu(Department& dept) override;
	void printProperties() const override;
};

#endif // INSTRUCTOR_H
