/*
 * Dosya: SystemException.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 25.12.2026
 */


#include <iostream>
#include "SystemException.h"

const char* SystemException::what() const noexcept {
    return std::runtime_error::what();
}