/*
 * Dosya: Course.h
 * Yazar: Ülkü Bideci
 * Tarih: 27.12.2026
 */

#ifndef COURSE_H
#define COURSE_H

#include <cstddef> // std::size_t için eklendi
#include <string>
#include <vector>
#include "CourseStatus.h"
#include "Enrollment.h"

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;

    Instructor* instructor;             // sadece işaretçi tutuyoruz, burada delete edilmiyor
    std::vector<Assessment*> assessments;    // destructor'da silinecek
    GradingPolicy* policy;              // destructor'da silinecek
    std::vector<Enrollment> enrollments;

    double totalWeight() const;
    Enrollment* findEnrollment(int studentID);
    const Enrollment* findEnrollment(int studentID) const;

public:
    Course(int courseID,
        const std::string& name,
        int credits,
        int capacity,
        Instructor* instructor,
        GradingPolicy* policy = nullptr);

    // kopyalamayı kapattık, pointer yüzünden double delete olmasın
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    ~Course();

    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    std::size_t getEnrollmentCount() const;
    const std::vector<Assessment*>& getAssessments() const;
    const GradingPolicy* getPolicy() const;

    bool isStudentEnrolled(int studentID) const; // kredi hesabı için

    void addAssessment(Assessment* assessment);
    void setPolicy(GradingPolicy* newPolicy);

    void enroll(Student* student);
    void drop(int studentID);

    void startGrading();
    void enterScore(int studentID, int assessmentIndex, double score);
    void finalizeGrades();

    void printGradeList() const;
    void printStudentGrade(int studentID) const; // öğrencinin kendi ders notlarını göstermesi için
    void printProperties() const;
};

#endif