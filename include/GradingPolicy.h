/*
 * Dosya: GradingPolicy.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 */

#ifndef GRADING_POLICY_H
#define GRADING_POLICY_H

#include <string>

class GradingPolicy {
public:
    //GradingPolicy(); Bir deðiþken olmadýðý için baþlatýlacak bir þey de yok o yüzden constructora gerek de yok

    virtual ~GradingPolicy() = default;// Assessmentdaki gibi bellek sýzýntýsýný önlemek için sanal destructor yaptýk 
                                    //default sayesinde cppde yazmama gerek kalmadý ayrýca otomatik üretti

    virtual std::string letterFor(double average, bool passed) const = 0;

    virtual std::string getName() const = 0;
};

#endif