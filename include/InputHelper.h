/*
 * Dosya: InputHelper.h
 * Yazar: Mert Kaan Eroglu
 * Tarih: 24.12.2026
 */



#ifndef INPUTHELPER_H
#define INPUTHELPER_H

#include <string>

class InputHelper {
public:
    static int readInt();
    static double readDouble();
    static std::string readLine();
};

#endif