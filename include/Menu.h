/*
 * Dosya: Menu.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */


#ifndef MENU_H
#define MENU_H
#include "MenuItem.h"
#include <string>
#include <vector>

class Menu {
private:
	std::string title;
	vector<MenuItem> items;

public:
	void addItem(std::string label, std::function<void()> action);
	void Run();
};

#endif