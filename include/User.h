#ifndef USER_H
#define USER_H
#include <string>
class User {
private:
	int userID;
	std::string name;
	std::string username;
	std::string password;
public:
	int getID()const;
	bool checkAccount(std::string& Username, std::string& pass);
	virtual std::string getRole() = 0;
	virtual void  showMenu(Departmant& dept) = 0;
	virtual void printProperties() = 0;
};

#endif 