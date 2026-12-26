/*
 * Dosya: Templates.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */


#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <string>
#include <vector>
#include "SystemException.h"
// Verilen degerin pozitif (0'dan buyuk) oldugunu dogrular, degilse hata firlatir.
template <typename T>
void validatePositive(T v, const std::string& name) {
    if (v <= 0) {
        throw SystemException(name + " pozitif olmalidir!");
    }
}
// Pointer listesinde (User*, Course* vb.) getID() ile eslesen ogeyi arar; bulamazsa nullptr doner.
template <typename T>
T* findById(const std::vector<T*>& list, int id) {
    for (T* item : list) {
        if (item != nullptr && item->getID() == id) {
            return item;
        }
    }
    return nullptr;
}
#endif