/*
 * Dosya: PassFailGrading.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: YT (yeterli) / YZ (yetersiz) donduren PassFailGrading strateji sinifi.
 */

#ifndef PASS_FAIL_GRADING_H
#define PASS_FAIL_GRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override;
};

#endif
