/*
 * Dosya: Enrollment.h
 * Yazar: Ülkü Bideci
 * Tarih: 27.12.2026
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <cstddef> // std::size_t için eklendi
#include <string>
#include <vector>

class Student;
class Assessment;

class Enrollment {
private:
    Student* student;          // sadece işaretçi, delete işlemi Department'ta yapılıyor
    std::vector<double> scores;
    double average;
    std::string letterGrade;

public:
    Enrollment(Student* student);

    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    const std::string& getLetterGrade() const;

    void resizeScores(std::size_t count); // startGrading çağrılınca 0.0 ile doldurmak için
    void setScore(int index, double score);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    void setLetterGrade(const std::string& grade);
};

#endif