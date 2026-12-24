/*
 * Dosya   : Assessment.h
 * Sınıf   : Assessment (abstract base class)
 * Yazar   : Numan Demirhan
 * Tarih   : 24.12.2026
 * Açıklama: Dersin notlandırılan bileşenleri için soyut temel sınıf tanımı.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
private:
    std::string name;
    double weight;

public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment() = default;

    std::string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0;
    virtual void validateScore(double score) const;
    virtual double contribution(double score) const = 0;

    virtual bool isPassing(double score) const;
};

#endif
