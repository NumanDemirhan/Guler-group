/*
 * Dosya: Project.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: 100 uzerinden notlandirilan ve bonus puani destekleyen Project sinifi.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimitVal = 0.0);

    double getBonusLimit() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
