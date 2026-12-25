/*
 * Dosya: Templates.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */



#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <string>
#include "SystemException.h"
// Ayni mantigi int, double, float gibi farkli veri tipleriyle tekrar yazmadan kullanmayi saglar.
// Verilen degerin pozitif (0'dan buyuk) olduðunu dogrular, degilse hata firlatir
template <typename T> 
void validatePositive(T v, const std::string& name) {
    if (v <= 0) {
        throw SystemException(name + " pozitif olmalidir!");
    }
}

#endif