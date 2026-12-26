/*
 * Dosya: MenuItem.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 26.12.2026
 */

#include "MenuItem.h"
#include <utility>

MenuItem::MenuItem(const std::string& label, std::function<void()> action)
    : label(label), action(std::move(action)) {
}

std::string MenuItem::getLabel() const {
    return label;
}

void MenuItem::execute() const {
    if (action) {
        action();
    }
}