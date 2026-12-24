/*
 * Dosya: MenuItem.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */


#ifndef MENUITEM_H
#define MENUITEM_H
#include <string>
#include <functional>

class MenuItem {
private:
	std::string label;
	std::function<void()> action; //Parametre almayan ve deðer döndürmeyen bir fonksiyon tutar
public:
	std::string getLabel();
	void execute();

};
