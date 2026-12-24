/*
 * Dosya: Homework.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: Belirli bir maxScore uzerinden notlandirilan Homework sinifi.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScoreVal);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
