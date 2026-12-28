/*
 * Dosya : InputHelper.h
 * Yazar : Eren Vatansevdim
 * Tarih : 28.12.2026
 */

#ifndef INPUTHELPER_H
#define INPUTHELPER_H

#include <string>

class InputHelper {//Dýþarýdan uygun deðiþken tipi almak için oluþturulmuþtur.
public:
	static int readInt();          // Gecerli bir tam sayi girilene kadar okur.
	static double readDouble();    // Gecerli bir ondalikli(Float) sayi girilene kadar okur.
	static std::string readLine(); // Satir bazli metin okur, EOF durumunda SystemException firlatir.
};

#endif // INPUTHELPER_H