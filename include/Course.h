/*
 * Dosya: Course.h
 * Yazar: Ülkü Bideci
 * Tarih: 24.12.2026
 */

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "CourseStatus.h"
#include "Enrollment.h"

using namespace std;

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

class Course {
private:
    int courseID;
    string code;
    string title;
    int credits;
    int capacity;
    CourseStatus status;

    Instructor* instructor;             // sadece işaretçi tutuyoruz, burada delete edilmiyor
    vector<Assessment*> assessments;    // destructor'da silinecek
    GradingPolicy* policy;              // destructor'da silinecek
    vector<Enrollment> enrollments;

    double totalWeight() const;
    Enrollment* findEnrollment(int studentID);
    const Enrollment* findEnrollment(int studentID) const;

public:
    Course(int courseID,
        const string& code,
        const string& title,
        int credits,
        int capacity,
        Instructor* instructor,
        GradingPolicy* policy = nullptr);

    // kopyalamayı kapattık, pointer yüzünden double delete olmasın
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    ~Course();

    int getID() const;
    const string& getCode() const;
    const string& getTitle() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    size_t getEnrollmentCount() const;
    const vector<Assessment*>& getAssessments() const;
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
    void printProperties() const;
};

#endif