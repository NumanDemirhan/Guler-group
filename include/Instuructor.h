/*
 * Dosya: Instructor.h
 * Yazar: Numan Demirhan
 * Tarih: 24.12.2026
 * Aciklama: Ogretim elemani kullanici sinifi ve 8 secenekli yonetim menusu bildirimi.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"
#include <string>

class Department;
class Course;

class Instructor : public User {
private:
    std::string title;

    // Ogretim elemaninin yalnizca kendi dersinde islem yapabilmesini saglar.
    Course* findOwnCourse(Department& dept, int courseID) const;

    void listMyCourses(Department& dept) const;
    void handleAddAssessment(Department& dept) const;
    void handleChangePolicy(Department& dept) const;
    void handleStartGrading(Department& dept) const;
    void handleEnterScore(Department& dept) const;
    void handleFinalizeGrades(Department& dept) const;
    void handlePrintGradeList(Department& dept) const;

public:
    Instructor(int userID,
        const std::string& name,
        const std::string& username,
        const std::string& password,
        const std::string& title);

    std::string getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
