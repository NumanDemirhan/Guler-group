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
	
	//Get Functions
	
	int getID()const;
	std::string getName()const;
	std::string getUsername()const;
	//getPassword fonksiyonu eklememe sebebim Allttaki checkAccount fonksiyonununda kullanmamd�r ekstradan get olarak acm�yorum �ifreleri.

	
	// Set Functions
	//Burada setID fonksiyonu eklemedim ��nk� herkesin kendi ID si var ekstradan eklerken bunlar�n cak�sma ihtimalinden dolay� eklenmemi�tir.
	void setName(const std::string& NewName);
	void setUsername(const std::string& NewUsername);
	void setPassword(const std::string& NewPassword);
	
	bool checkAccount(const std::string& Username,const std::string& pass)const;


	virtual std::string getRole()const = 0;
	virtual void  showMenu(Department& dept) = 0;
	virtual void printProperties()const = 0;



	//Destructor
	virtual ~User() = default;
};

#endif 