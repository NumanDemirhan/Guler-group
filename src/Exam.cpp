/*
 * Dosya: Exam.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "Exam.h"

#include "SystemException.h"

Exam::Exam(const std::string& name, double weight, double minScoreVal) : Assessment(name, weight), minScore(minScoreVal) {
    if (minScoreVal < 0.0 || minScoreVal > 100.0) {
        throw SystemException("Minumum gecme notu 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0; //hiçbi þekilde 100den fazla olamaz
}

double Exam::contribution(double score) const {
    validateScore(score);
    return (getWeight() * score) / 100.0; //Aðýrlýðýna göre etkisi hesaplanýyo
}

bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore; //eðer min scoredan düþükse otomatik olarak yanlýþ döndürür
}
