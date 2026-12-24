/*
 * Dosya: Enrollment.h
 * Yazar: Ülkü Bideci
 * Tarih: 24.12.2026
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>

using namespace std;

class Student;
class Assessment;

class Enrollment {
private:
    Student* student;          // sadece işaretçi, delete işlemi Department'ta yapılıyor
    vector<double> scores;
    double average;
    string letterGrade;

public:
    Enrollment(Student* student);

    Student* getStudent() const;
    const vector<double>& getScores() const;
    double getAverage() const;
    const string& getLetterGrade() const;

    void resizeScores(size_t count); // startGrading çağrılınca 0.0 ile doldurmak için
    void setScore(int index, double score);
    double calculateAverage(const vector<Assessment*>& assessments);
    void setLetterGrade(const string& grade);
};

#endif
