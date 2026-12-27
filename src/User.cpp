#include "User.h"
/*
* Dosya : User.cpp
* Yazar : Eren Vatansevdim
* Tarih : 26.12.2026
*/
User::User(int _userID, const std::string& _name, const std::string& _username, const std::string& _password) :
	userID(_userID), name(_name), username(_username), password(_password) {};


//Get Functions

int User::getID()const { return userID; };

std::string User::getName()const { return name; };

std::string User::getUsername()const { return username; };



//Set Functions.

void User::setName(const std::string& NewName) {
	if (NewName == "")return;//If it is empty then return void.
	name = NewName;
}

void User::setUsername(const std::string& NewUsername) {
	if (NewUsername == "")return;//If it is empty then return void.
	username = NewUsername;
}

void User::setPassword(const std::string& NewPassword) {
	if (NewPassword == "")return;//If it is empty then return void.
	password = NewPassword;
}


bool User::checkAccount(const std::string& Username, const std::string& pass)const {
	if (username == Username && password == pass)return true;
	return false;
}



