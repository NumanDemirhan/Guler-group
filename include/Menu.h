/*
 * Dosya: Menu.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */

#ifndef MENU_H
#define MENU_H

#include "MenuItem.h"
#include <functional>
#include <string>
#include <vector>

class Menu {
private:
    std::string title;
    std::vector<MenuItem> items;
    bool running;

public:
    explicit Menu(const std::string& title);

    void addItem(const std::string& label, std::function<void()> action);
    void run();
    void stop();
};
#endif