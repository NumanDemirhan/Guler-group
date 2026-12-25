/*
 * Dosya: Homework.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "Homework.h"

#include "SystemException.h"

Homework::Homework(const std::string& name, double weight, double maxScoreVal) : Assessment(name, weight), maxScore(maxScoreVal) {
    if (maxScoreVal <= 0.0) {
        throw SystemException("Maksimum puan 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    validateScore(score);
    return (score / maxScore) * 100.0 * getWeight(); //max skora göre oraný alýnýp 100 üstünden puaný hesaplanýr
                                                    //getweight asessmenttan çaðýrýlýr ve nihai etkisi hesaplanýp döndürülür
}
