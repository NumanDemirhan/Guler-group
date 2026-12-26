/*
 * Dosya: LetterGrading.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 */

#ifndef LETTER_GRADING_H
#define LETTER_GRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override;
};

#endif
