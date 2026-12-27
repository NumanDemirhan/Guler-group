/*
 * Dosya: Project.cpp
 * Yazar: Numan Demirhan
 * Tarih: 25.12.2026
 */

#include "Project.h"

#include "SystemException.h"

Project::Project(const std::string& name, double weight, double bonusLimitVal) : Assessment(name, weight), bonusLimit(bonusLimitVal) {
    if (bonusLimitVal < 0.0) {
        throw SystemException("Bonus limiti negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const { //score bonusla birlikte olabileceði sýnýra göre hesaplanýr
    validateScore(score);
    return (getWeight() * score) / 100.0;
}
