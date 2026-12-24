/*
 * Dosya: SystemException.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */


#ifndef SYSTEMEXCEPTION_H
#define SYSTEMEXCEPTION_H

#include <stdexcept>
#include <string>

// Sistem hatalarýný yönetmek için std::runtime_error'dan public kalýtým alýr
class SystemException : public std::runtime_error {
public:
    explicit SystemException(const std::string& message)
        : std::runtime_error(message) {}

    const char* what() const noexcept override;
};

#endif