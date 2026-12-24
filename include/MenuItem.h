#ifndef MENUITEM_H
#define MENUITEM_H
#include <string>
#include <functional>

class MenuItem {
private:
	std::string label;
	function<void()> action; //Parametre almayan ve deðer döndürmeyen bir fonksiyon tutar
public:
	std::string getLabel();
	void execute();

};
