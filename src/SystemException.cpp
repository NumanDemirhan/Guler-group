/*
 * Dosya: SystemException.cpp
 * Yazar: Mert Kaan Eroglu
 * Tarih: 25.12.2026
 */

#include "SystemException.h"

SystemException::SystemException(const std::string& msg)
    : std::runtime_error(msg) {}

const char* SystemException::what() const noexcept {
    return std::runtime_error::what();
}