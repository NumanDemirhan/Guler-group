#ifndef USER_H
#define USER_H
#include <string>
/*
* Dosya : User.h
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
*/
class Department;
class User {
private:
	int userID;
	std::string name;
	std::string username;
	std::string password;
public:
	User(int _userID, const std::string& _name, const std::string& _username, const std::string& _password);

	// Get Functions
	int getID() const;
	std::string getName() const;
	std::string getUsername() const;
	// getPassword fonksiyonu eklememe sebebim alttaki checkAccount fonksiyonunda kullanmamdir, ekstradan get olarak acmiyorum sifreleri.

	// Set Functions
	// Burada setID fonksiyonu eklemedim cunku herkesin kendi ID'si var, sonradan degistirirken cakisma ihtimalinden dolayi eklenmemistir.
	void setName(const std::string& NewName);
	void setUsername(const std::string& NewUsername);
	void setPassword(const std::string& NewPassword);

	bool checkAccount(const std::string& Username, const std::string& pass) const; // Girilen kullanici adi ve sifreyi kontrol eder.

	// Pure virtual functions
	// User sinifi bir abstract siniftir, bu sebepten dolayi direkt nesnesi olusturulamaz.
	// Alt siniflar bu fonksiyonlari override etmek zorundadirlar.
	virtual std::string getRole() const = 0;
	virtual void showMenu(Department& dept) = 0;
	virtual void printProperties() const = 0;

	// Destructor (derived siniflarin da destructor'lari calissin, memory leak olmasin diye virtualdir.)
	virtual ~User() = default;
};

#endif // USER_H