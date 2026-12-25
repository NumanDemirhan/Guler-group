/*
 * Dosya: LetterGrading.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "LetterGrading.h"

std::string LetterGrading::letterFor(double average, bool passed) const {
    if (!passed) {
        return "FF"; // minimum puanı karşılayamadıysa puanına bakılmaksızın ff verilir
    }
    if (average >= 90.0) {
        return "AA";
    }
    if (average >= 85.0) {
        return "BA";
    }
    if (average >= 80.0) {
        return "BB";
    }
    if (average >= 75.0) {
        return "CB";
    }
    if (average >= 70.0) {
        return "CC";
    }
    if (average >= 65.0) {
        return "DC";
    }
    if (average >= 60.0) {
        return "DD";
    }
    if (average >= 50.0) {
        return "FD";
    }
    return "FF";
}

std::string LetterGrading::getName() const {
    return "Harf Notu";
}
