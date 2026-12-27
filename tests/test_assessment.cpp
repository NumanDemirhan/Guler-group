/*
 * Dosya   : test_assessment.cpp
 * Yazar   : Numan Demirhan
 * Tarih   : 27.12.2026
 * Aciklama: Assessment, Exam, Homework ve Project siniflari icin basit test programi.
 *
 * Derleme :
 *   g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_assessment.cpp src/Assessment.cpp src/Exam.cpp src/Homework.cpp src/Project.cpp src/SystemException.cpp -o test_assessment.exe
 */

#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "SystemException.h"

#include <iostream>
#include <vector>

int main() {
    // 1. Exam testi
    Exam vize("Midterm", 30.0);
    Exam finalSinavi("Final", 50.0, 40.0);

    std::cout << "--- Exam Testi ---\n";
    std::cout << vize.getName() << " | Maks: " << vize.getMaxScore()
              << " | 70 puan katkisi: " << vize.contribution(70) << '\n';
    std::cout << finalSinavi.getName() << " | Maks: " << finalSinavi.getMaxScore()
              << " | 60 puan katkisi: " << finalSinavi.contribution(60)
              << " | Gecti mi (60): " << (finalSinavi.isPassing(60) ? "Evet" : "Hayir")
              << " | Gecti mi (35): " << (finalSinavi.isPassing(35) ? "Evet" : "Hayir") << '\n';

    // 2. Homework testi
    Homework odev("Odev 1", 20.0, 10.0);

    std::cout << "\n--- Homework Testi ---\n";
    std::cout << odev.getName() << " | Maks: " << odev.getMaxScore()
              << " | 8 puan katkisi: " << odev.contribution(8)
              << " | Gecti mi (8): " << (odev.isPassing(8) ? "Evet" : "Hayir") << '\n';

    // 3. Project testi (bonuslu)
    Project proje("Proje", 30.0, 10.0);

    std::cout << "\n--- Project Testi ---\n";
    std::cout << proje.getName() << " | Maks: " << proje.getMaxScore()
              << " | 105 puan katkisi: " << proje.contribution(105) << '\n';

    // 4. Polimorfizm testi (Assessment* uzerinden ortak kullanim)
    std::cout << "\n--- Polimorfizm Testi ---\n";
    std::vector<Assessment*> ders = {&vize, &odev, &finalSinavi};
    std::vector<double> notlar = {70.0, 8.0, 60.0};

    double toplam = 0.0;
    bool hepsiniGecti = true;
    for (size_t i = 0; i < ders.size(); ++i) {
        toplam += ders[i]->contribution(notlar[i]);
        if (!ders[i]->isPassing(notlar[i])) {
            hepsiniGecti = false;
        }
    }
    std::cout << "Toplam ortalama: " << toplam
              << " | Barajlari gecti mi: " << (hepsiniGecti ? "Evet" : "Hayir") << '\n';

    // 5. Hata yakalama (try / catch) testleri
    std::cout << "\n--- Hata Testleri ---\n";

    try {
        Exam bosAd("", 30.0);
    } catch (const SystemException& e) {
        std::cout << "Bos ad hatasi yakalandi: " << e.what() << '\n';
    }

    try {
        Exam yanlisAgirlik("Quiz", 150.0);
    } catch (const SystemException& e) {
        std::cout << "Agirlik hatasi yakalandi: " << e.what() << '\n';
    }

    try {
        vize.validateScore(120);
    } catch (const SystemException& e) {
        std::cout << "Gecersiz not hatasi yakalandi: " << e.what() << '\n';
    }

    try {
        Project negatifBonus("Hatali Proje", 30.0, -5.0);
    } catch (const SystemException& e) {
        std::cout << "Negatif bonus hatasi yakalandi: " << e.what() << '\n';
    }

    return 0;
}
