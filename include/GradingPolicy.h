/*
 * Dosya: GradingPolicy.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: Strategy Pattern icin abstract notlandirma politikasi arayuzu.
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    virtual std::string letterFor(double average, bool passed) const = 0;

    virtual std::string getName() const = 0;
};

#endif