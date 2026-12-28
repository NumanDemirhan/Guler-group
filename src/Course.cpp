/*
- Dosya: Course.cpp
- Yazar: Ulku Bideci
- Tarih: 26.12.2026
 */

#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "SystemException.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

Course::Course(int courseID,
    const string& name,
    int credits,
    int capacity,
    Instructor* instructor,
    GradingPolicy* policy)
    : courseID(courseID),
    name(name),
    credits(credits),
    capacity(capacity),
    status(CourseStatus::Open),
    instructor(instructor),
    policy(policy) {
    if (credits <= 0 || capacity <= 0) {
        delete this->policy;
        this->policy = nullptr;
        throw SystemException("Kredi ve kontenjan 0'dan buyuk olmalidir.");
    }
}

// sadece bu sinifin sahip oldugu nesneleri temizliyoruz (instructor burada silinmez)
Course::~Course() {
    for (Assessment* item : assessments) {
        delete item;
    }
    assessments.clear();

    if (policy != nullptr) {
        delete policy;
        policy = nullptr;
    }
}

// ekli degerlendirmelerin toplam agirligini hesaplar
double Course::totalWeight() const {
    double weightSum = 0.0;
    for (const Assessment* item : assessments) {
        weightSum += item->getWeight();
    }
    return weightSum;
}

// ogrenciyi kayit listesinde arar, bulamazsa nullptr doner
Enrollment* Course::findEnrollment(int studentID) {
    for (Enrollment& rec : enrollments) {
        if (rec.getStudent()->getID() == studentID) {
            return &rec;
        }
    }
    return nullptr;
}

const Enrollment* Course::findEnrollment(int studentID) const {
    for (const Enrollment& rec : enrollments) {
        if (rec.getStudent()->getID() == studentID) {
            return &rec;
        }
    }
    return nullptr;
}

int Course::getID() const {
    return courseID;
}

const string& Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

CourseStatus Course::getStatus() const {
    return status;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

size_t Course::getEnrollmentCount() const {
    return enrollments.size();
}

const vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

const GradingPolicy* Course::getPolicy() const {
    return policy;
}

bool Course::isStudentEnrolled(int studentID) const {
    return findEnrollment(studentID) != nullptr;
}

void Course::addAssessment(Assessment* a) {
    if (status != CourseStatus::Open) {
        throw SystemException("Degerlendirme sadece Open durumundayken eklenir.");
    }
    if (a == nullptr || a->getWeight() <= 0.0) {
        throw SystemException("Gecersiz degerlendirme veya agirlik.");
    }

    // agirlik toplami 100'u asmamali
    double updatedWeight = totalWeight() + a->getWeight();
    if (updatedWeight > 100.0 + 1e-6) {
        throw SystemException("Toplam agirlik 100'u gecemez.");
    }

    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    if (status != CourseStatus::Open) {
        throw SystemException("Politika sadece Open durumunda degistirilebilir.");
    }
    if (p == nullptr) {
        throw SystemException("Politika bos olamaz.");
    }

    // farkli bir politika geldiyse eskisini silip yenisini ata
    if (policy != p) {
        delete policy;
        policy = p;
    }
}

void Course::enroll(Student* s) {
    if (status != CourseStatus::Open) {
        throw SystemException("Kayit islemi sadece Open durumunda aciktir.");
    }
    if (s == nullptr) {
        throw SystemException("Gecersiz ogrenci bilgisi.");
    }
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw SystemException("Kontenjan dolu.");
    }
    if (isStudentEnrolled(s->getID())) {
        throw SystemException("Bu ogrenci derse zaten kayitli.");
    }

    enrollments.push_back(Enrollment(s));
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open) {
        throw SystemException("Ders birakma sadece Open durumunda yapilabilir.");
    }

    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if (it->getStudent()->getID() == studentID) {
            enrollments.erase(it);
            return;
        }
    }

    throw SystemException("Ogrenci kayit listesinde bulunamadi.");
}

// not giris asamasina gecer (Open -> Grading)
void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw SystemException("Not girisi sadece Open durumundan baslatilabilir.");
    }
    if (fabs(totalWeight() - 100.0) > 1e-6) {
        throw SystemException("Not girisi icin agirlik toplami tam 100 olmalidir.");
    }

    // her ogrenci icin degerlendirme sayisi kadar 0.0 baslangic notu ac
    for (Enrollment& rec : enrollments) {
        rec.resizeScores(assessments.size());
    }

    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading) {
        throw SystemException("Not girisi sadece Grading durumunda yapilir.");
    }

    Enrollment* record = findEnrollment(studentID);
    if (record == nullptr) {
        throw SystemException("Ogrenci bu derste kayitli degil.");
    }

    if (index < 0 || index >= static_cast<int>(assessments.size())) {
        throw SystemException("Gecersiz degerlendirme indeksi.");
    }

    // puanin aralik kontrolunu ilgili degerlendirme nesnesi yapar
    assessments[index]->validateScore(score);
    record->setScore(index, score);
}

// notlari kesinlestirir ve harf notlarini atar (Grading -> Finalized)
void Course::finalizeGrades() {
    if (status != CourseStatus::Grading) {
        throw SystemException("Kesinlestirme sadece Grading durumunda yapilabilir.");
    }
    if (policy == nullptr) {
        throw SystemException("Notlandirma politikasi belirlenmemis.");
    }

    for (Enrollment& rec : enrollments) {
        double finalAvg = rec.calculateAverage(assessments);
        const vector<double>& studentScores = rec.getScores();

        // baraj/gecme sarti olan degerlendirmeleri tek tek kontrol et
        bool passedAll = true;
        for (size_t idx = 0; idx < assessments.size(); ++idx) {
            if (!assessments[idx]->isPassing(studentScores[idx])) {
                passedAll = false;
                break;
            }
        }

        string gradeText = policy->letterFor(finalAvg, passedAll);
        rec.setLetterGrade(gradeText);
    }

    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    string statusText = "Acik";
    if (status == CourseStatus::Grading) {
        statusText = "Not Girisi";
    }
    else if (status == CourseStatus::Finalized) {
        statusText = "Kesinlesti";
    }

    cout << "\n" << courseID << " " << name << " (" << statusText << ")" << endl;

    if (enrollments.empty()) {
        cout << "Kayitli ogrenci bulunmuyor." << endl;
        return;
    }

    // baslik satiri: No, Ad Soyad, her degerlendirmenin adi, Ortalama, Harf
    cout << left << setw(8) << "No"
        << setw(20) << "Ad Soyad";
    for (const Assessment* item : assessments) {
        cout << setw(10) << item->getName();
    }
    cout << setw(12) << "Ortalama"
        << setw(8) << "Harf" << endl;

    for (const Enrollment& rec : enrollments) {
        const vector<double>& studentScores = rec.getScores();
        string shownGrade = rec.getLetterGrade().empty() ? "-" : rec.getLetterGrade();

        cout << left << setw(8) << rec.getStudent()->getID()
            << setw(20) << rec.getStudent()->getName();

        cout << fixed << setprecision(2);
        for (size_t idx = 0; idx < assessments.size(); ++idx) {
            double val = (idx < studentScores.size()) ? studentScores[idx] : 0.0;
            cout << setw(10) << val;
        }

        cout << setw(12) << rec.getAverage()
            << setw(8) << shownGrade << endl;
    }
}

// ogrencinin bu dersteki kendi notlarini, ortalamasini ve harf notunu yazdirir
void Course::printStudentGrade(int studentID) const {
    const Enrollment* rec = findEnrollment(studentID);
    if (rec == nullptr) {
        cout << "Ogrenci bu derse kayitli degil." << endl;
        return;
    }

    string statusText = "Acik";
    if (status == CourseStatus::Grading) {
        statusText = "Not Girisi";
    }
    else if (status == CourseStatus::Finalized) {
        statusText = "Kesinlesti";
    }

    cout << "[" << courseID << "] " << name
        << " (" << credits << " kredi) - Durum: " << statusText << endl;

    if (status == CourseStatus::Open) {
        cout << "  Not girisi henuz baslamadi." << endl;
        return;
    }

    const vector<double>& studentScores = rec->getScores();
    cout << fixed << setprecision(2) << "  Notlar: ";
    for (size_t idx = 0; idx < assessments.size(); ++idx) {
        double val = (idx < studentScores.size()) ? studentScores[idx] : 0.0;
        cout << assessments[idx]->getName() << ": " << val;
        if (idx + 1 < assessments.size()) {
            cout << " | ";
        }
    }
    cout << endl;

    if (status == CourseStatus::Finalized) {
        string shownGrade = rec->getLetterGrade().empty() ? "-" : rec->getLetterGrade();
        cout << "  Ortalama: " << rec->getAverage()
            << " | Harf Notu: " << shownGrade << endl;
    }
    else {
        cout << "  Ortalama: - | Harf Notu: - (Henuz kesinlesmedi)" << endl;
    }
}

void Course::printProperties() const {
    string stateLabel = "Open";
    if (status == CourseStatus::Grading) {
        stateLabel = "Grading";
    }
    else if (status == CourseStatus::Finalized) {
        stateLabel = "Finalized";
    }

    cout << "[" << courseID << "] " << name
        << " | Kredi: " << credits
        << " | Kontenjan: " << enrollments.size() << "/" << capacity
        << " | Durum: " << stateLabel;

    if (instructor != nullptr) {
        cout << " | Hoca: " << instructor->getName();
    }
    cout << endl;
}