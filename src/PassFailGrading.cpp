/*
 * Dosya: PassFailGrading.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "PassFailGrading.h"

std::string PassFailGrading::letterFor(double average, bool passed) const {
    if (!passed) {
        return "YZ"; // geçemediyse direkt yetersiz
    }
    return (average >= 60.0) ? "YT" : "YZ"; // 60 üstü ise yeterli ama 60 altında kalıp geçtiyse yine yetersiz
}

std::string PassFailGrading::getName() const {
    return "Yeterli / Yetersiz";
}
