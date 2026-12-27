/*
 * Dosya   : test_grading_policy.cpp
 * Yazar   : Numan Demirhan
 * Tarih   : 27.12.2026
 * Aciklama: GradingPolicy, LetterGrading ve PassFailGrading siniflari icin basit test programi.
 *
 * Derleme :
 *   g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_grading_policy.cpp src/GradingPolicy.cpp src/LetterGrading.cpp src/PassFailGrading.cpp -o test_grading_policy.exe
 */

#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

#include <iostream>

int main() {
    // 1. LetterGrading testi
    LetterGrading harf;
    std::cout << "--- " << harf.getName() << " Testi ---\n";
    std::cout << "95 (gecti=true)  -> " << harf.letterFor(95.0, true) << '\n';
    std::cout << "82 (gecti=true)  -> " << harf.letterFor(82.0, true) << '\n';
    std::cout << "67 (gecti=true)  -> " << harf.letterFor(67.0, true) << '\n';
    std::cout << "55 (gecti=true)  -> " << harf.letterFor(55.0, true) << '\n';
    std::cout << "40 (gecti=true)  -> " << harf.letterFor(40.0, true) << '\n';
    std::cout << "85 (gecti=false) -> " << harf.letterFor(85.0, false) << '\n';

    // 2. PassFailGrading testi
    PassFailGrading gecmeKalma;
    std::cout << "\n--- " << gecmeKalma.getName() << " Testi ---\n";
    std::cout << "75 (gecti=true)  -> " << gecmeKalma.letterFor(75.0, true) << '\n';
    std::cout << "60 (gecti=true)  -> " << gecmeKalma.letterFor(60.0, true) << '\n';
    std::cout << "50 (gecti=true)  -> " << gecmeKalma.letterFor(50.0, true) << '\n';
    std::cout << "80 (gecti=false) -> " << gecmeKalma.letterFor(80.0, false) << '\n';

    // 3. Polimorfizm testi (GradingPolicy* uzerinden politika degistirme)
    std::cout << "\n--- Polimorfizm Testi ---\n";
    GradingPolicy* politika = &harf;
    std::cout << politika->getName() << " | 67.0 (true)  -> " << politika->letterFor(67.0, true) << '\n';
    std::cout << politika->getName() << " | 63.0 (false) -> " << politika->letterFor(63.0, false) << '\n';

    politika = &gecmeKalma;
    std::cout << politika->getName() << " | 67.0 (true)  -> " << politika->letterFor(67.0, true) << '\n';
    std::cout << politika->getName() << " | 63.0 (false) -> " << politika->letterFor(63.0, false) << '\n';

    return 0;
}
