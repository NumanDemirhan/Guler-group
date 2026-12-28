/*
 * Dosya: Assessment.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "Assessment.h"

#include "SystemException.h"

Assessment::Assessment(const std::string& n, double w) : name(n), weight(w) {
    if (n.empty()) {
        throw SystemException("Degerlendirme adi bos olamaz.");
    }
    if (w <= 0.0 || w > 100.0) {
        throw SystemException("Agirlik 0 ile 100 arasinda olmalidir. (0 gecerli degildir)");
    }
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

void Assessment::validateScore(double score) const {
    if (score < 0.0 || score > getMaxScore()) {
        throw SystemException("Puan gecerli aralikta degil.");
    }
}

bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}

//get max ve contrubiton saf sanal olduðu için alt sýnýflarda tanýmlanmak zorunda
