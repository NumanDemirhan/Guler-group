#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
/*
* Dosya : Student.h
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
*/

class Student : public User {
private:
	int maxCredits;
public:
	Student(int _userID, const std::string& _name, const std::string& _username,
		const std::string& _password, int _maxCredits = 30);

	// Get Function
	int getMaxCredits() const;

	// Set Function
	void setMaxCredits(int newMaxCredits);

	// User sinifindan override edilen fonksiyonlar
	std::string getRole() const override;          // Kullanici rolunu ("Student") dondurur.
	void showMenu(Department& dept) override;      // Ogrenci menusu islemlerini yonetir.
	void printProperties() const override;         // Ogrenci bilgilerini ekrana yazdirir.
};
#endif // STUDENT_H