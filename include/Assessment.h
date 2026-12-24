/*
 * Dosya   : Assessment.h
 * Sýnýf   : Assessment (abstract base class)
 * Yazar   : Numan Demirhan
 * Tarih   : 24.12.2026
 * Açýklama: Dersin notlandýrýlan bileþenleri için soyut temel sýnýf tanýmý.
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
    virtual ~Assessment() = default; //bellek sýzýntýsýný önlemek için sanal destructor yaptýk 

    std::string getName() const;
    double getWeight() const;

    virtual double getMaxScore() const = 0; //saf sanal olduklarý için assesment nesnesi oluþturulamaz.
    virtual void validateScore(double score) const;
    virtual double contribution(double score) const = 0;

    virtual bool isPassing(double score) const;
};

#endif

