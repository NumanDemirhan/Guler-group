/*
 * Dosya: Templates.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */



#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <string>
#include "SystemException.h"
// Ayný mantýðý int, double, float gibi farklý veri tipleriyle tekrar yazmadan kullanmayý saðlar.
// Verilen deðerin pozitif (0'dan büyük) olduðunu doðrular; deðilse hata fýrlatýr
template <typename T> 
void validatePositive(T v, const std::string& name) {
    if (v <= 0) {
        throw SystemException(name + " pozitif olmalidir!");
    }
}

#endif