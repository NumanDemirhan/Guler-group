/*
 * Dosya: Exam.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScoreVal = 0.0); //stringin kopyalanmamasý içi referansýný aldýk
                                                                            // min score verilmezse 0 alýyoruz

    double getMinScore() const;
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override; // ovverride olma sebebi minscore kullanmamýz ve 
                                                //assessmentdaki is passing ile farklý olmalarý ve onu ezmesi
};

#endif