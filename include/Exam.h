/*
 * Dosya: Exam.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: 100 uzerinden notlandirilan ve asgari gecme puani olabilen Exam sinifi.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScoreVal = 0.0);

    double getMinScore() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif