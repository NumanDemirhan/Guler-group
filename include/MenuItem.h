/*
 * Dosya: MenuItem.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */


#ifndef MENUITEM_H
#define MENUITEM_H

#include <functional>
#include <string>

class MenuItem {
private:
    std::string label;
    std::function<void()> action; // Parametre almayan ve deger dondurmeyen komut

public:
    MenuItem(const std::string& label, std::function<void()> action);

    std::string getLabel() const;
    void execute() const;
};
#endif