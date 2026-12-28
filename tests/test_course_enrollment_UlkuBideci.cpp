/*
 * Dosya: test_course_enrollment.cpp
 * Yazar: Ülkü Bideci
 * Tarih: 27.12.2026
 * Course, Enrollment ve CourseStatus siniflari icin birim testleri.
 */

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Assessment.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "Exam.h"
#include "GradingPolicy.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"

using namespace std;

namespace {

    int passedTests = 0;
    int failedTests = 0;

    // Kosul dogrulama yardimcisi
    void check(bool condition, const string& testName) {
        if (condition) {
            ++passedTests;
            cout << "[PASS] " << testName << endl;
        }
        else {
            ++failedTests;
            cout << "[FAIL] " << testName << endl;
        }
    }

    // Verilen islemin SystemException firlatmasini dogrular
    void expectException(const function<void()>& action, const string& testName) {
        try {
            action();
            ++failedTests;
            cout << "[FAIL] " << testName << " (beklenen SystemException firlatilmadi)" << endl;
        }
        catch (const SystemException&) {
            ++passedTests;
            cout << "[PASS] " << testName << endl;
        }
        catch (...) {
            ++failedTests;
            cout << "[FAIL] " << testName << " (farkli turde exception firlatildi)" << endl;
        }
    }

    // Course::printGradeList() ciktisini metin olarak yakalar
    string captureGradeList(const Course& course) {
        ostringstream buffer;
        streambuf* oldBuf = cout.rdbuf(buffer.rdbuf());
        course.printGradeList();
        cout.rdbuf(oldBuf);
        return buffer.str();
    }

    // 1) Enrollment sinifinin temel islevleri, yuvarlama ve 100 tavani testi
    void testEnrollmentUnit() {
        cout << "\n--- 1. Enrollment Birim Testleri ---" << endl;

        expectException([]() {
            Enrollment invalid(nullptr);
            }, "Enrollment: nullptr ogrenci reddedilmeli");

        Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
        Enrollment rec(&s1);

        rec.resizeScores(3);
        check(rec.getScores().size() == 3, "Enrollment: resizeScores boyutu 3 olmali");
        check(fabs(rec.getScores()[0]) < 1e-6 &&
            fabs(rec.getScores()[1]) < 1e-6 &&
            fabs(rec.getScores()[2]) < 1e-6,
            "Enrollment: baslangic notlari 0.0 olmali");

        expectException([&]() { rec.setScore(-1, 50.0); },
            "Enrollment: negatif indeks reddedilmeli");
        expectException([&]() { rec.setScore(3, 50.0); },
            "Enrollment: sinir disi indeks reddedilmeli");

        // PDF ornegi: Midterm (%30) = 70, Homework (%20, max 10) = 8, Final (%50, min 40) = 60 => 67.00
        vector<Assessment*> pdfAssessments;
        pdfAssessments.push_back(new Exam("Midterm", 30.0, 0.0));
        pdfAssessments.push_back(new Homework("Homework", 20.0, 10.0));
        pdfAssessments.push_back(new Exam("Final", 50.0, 40.0));

        rec.setScore(0, 70.0);
        rec.setScore(1, 8.0);
        rec.setScore(2, 60.0);

        double avg = rec.calculateAverage(pdfAssessments);
        check(fabs(avg - 67.00) < 1e-6, "Enrollment: PDF ornegi ortalamasi 67.00 olmali");

        // 2 ondalik yuvarlama testi: 30*(33.333/100) + 20*(3.333/10) + 50*(66.666/100) = 49.999 -> 50.00
        rec.setScore(0, 33.333);
        rec.setScore(1, 3.333);
        rec.setScore(2, 66.666);
        double roundedAvg = rec.calculateAverage(pdfAssessments);
        check(fabs(roundedAvg - 50.00) < 1e-6, "Enrollment: ortalama 2 ondaliga yuvarlanmali");

        for (Assessment* a : pdfAssessments) {
            delete a;
        }

        // Bonus puan nedeniyle 100'u asan ortalama 100.00'da sabitlenmeli
        vector<Assessment*> bonusAssessments;
        bonusAssessments.push_back(new Exam("Final", 50.0, 0.0));
        bonusAssessments.push_back(new Project("Proje", 50.0, 10.0));

        Enrollment bonusRec(&s1);
        bonusRec.resizeScores(2);
        bonusRec.setScore(0, 100.0); // katki: 50.0
        bonusRec.setScore(1, 110.0); // katki: 55.0 => toplam 105.0 -> 100.00 tavan
        double cappedAvg = bonusRec.calculateAverage(bonusAssessments);
        check(fabs(cappedAvg - 100.00) < 1e-6, "Enrollment: 100'u asan ortalama 100.00 tavanina cekilmeli");

        bonusRec.setLetterGrade("AA");
        check(bonusRec.getLetterGrade() == "AA", "Enrollment: setLetterGrade dogru atanmali");

        for (Assessment* a : bonusAssessments) {
            delete a;
        }
    }

    // 2) Course constructor ve temel getter testleri
    void testCourseConstructor() {
        cout << "\n--- 2. Course Constructor Testleri ---" << endl;

        Instructor inst(2001, "Ahmet Yilmaz", "ayilmaz", "pass", "Dr.");

        expectException([&]() {
            Course c(101, "Gecersiz Kredi", 0, 10, &inst, new LetterGrading());
            }, "Course: kredi <= 0 reddedilmeli");

        expectException([&]() {
            Course c(102, "Gecersiz Kontenjan", 4, 0, &inst, new LetterGrading());
            }, "Course: kontenjan <= 0 reddedilmeli");

        Course valid(101, "Nesne Tabanli Programlama I", 4, 30, &inst, new LetterGrading());
        check(valid.getID() == 101 && valid.getCredits() == 4 && valid.getCapacity() == 30,
            "Course: temel ozellikler dogru atanmali");
        check(valid.getStatus() == CourseStatus::Open,
            "Course: baslangic durumu Open olmali");
    }

    // 3) Kural 1: Kontenjan, cift kayit ve ders birakma testleri
    void testCapacityDuplicateAndDrop() {
        cout << "\n--- 3. Kural 1 (Kontenjan / Cift Kayit / Drop) Testleri ---" << endl;

        Instructor inst(2001, "Ahmet Yilmaz", "ayilmaz", "pass", "Dr.");
        Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
        Student s2(1002, "Ayse Demir", "ademir", "12345", 30);
        Student s3(1003, "Mehmet Can", "mcan", "12345", 30);

        Course course(101, "OOP I", 4, 2, &inst, new LetterGrading());

        expectException([&]() { course.enroll(nullptr); },
            "Course: nullptr ogrenci kaydi reddedilmeli");

        course.enroll(&s1);
        check(course.isStudentEnrolled(1001) && course.getEnrollmentCount() == 1,
            "Course: ilk ogrenci kaydi basarili olmali");

        // Cift kayit reddi
        expectException([&]() { course.enroll(&s1); },
            "Kural 1: ayni ogrencinin ikinci kez kaydi reddedilmeli");
        check(course.getEnrollmentCount() == 1,
            "Kural 1: cift kayit reddinde mevcut kayit sayisi degismemeli");

        course.enroll(&s2);
        check(course.getEnrollmentCount() == 2,
            "Course: ikinci ogrenci kaydi basarili olmali");

        // Kontenjan asimi reddi
        expectException([&]() { course.enroll(&s3); },
            "Kural 1: kontenjan doluyken yeni kayit reddedilmeli");
        check(!course.isStudentEnrolled(1003) && course.getEnrollmentCount() == 2,
            "Kural 1: kontenjan reddinde kayit listesi degismemeli");

        // Kayitli olmayan ogrenciyi birakma reddi
        expectException([&]() { course.drop(9999); },
            "Course: kayitli olmayan ogrenciyi birakma reddedilmeli");

        // Ders birakma ve bosalan kontenjana yeni kayit
        course.drop(1002);
        check(!course.isStudentEnrolled(1002) && course.getEnrollmentCount() == 1,
            "Course: drop sonrasi ogrenci silinmeli ve sayi 1 olmali");

        course.enroll(&s3);
        check(course.isStudentEnrolled(1003) && course.getEnrollmentCount() == 2,
            "Course: drop sonrasi bosalan kontenjana yeni ogrenci kaydolabilmeli");
    }

    // 4) Kural 3: Degerlendirme agirliklari ve startGrading() testi
    void testWeightsAndStartGrading() {
        cout << "\n--- 4. Kural 3 (Agirlik %100 ve startGrading) Testleri ---" << endl;

        Instructor inst(2001, "Ahmet Yilmaz", "ayilmaz", "pass", "Dr.");
        Course course(102, "Veri Yapilari", 4, 20, &inst, new LetterGrading());

        expectException([&]() { course.addAssessment(nullptr); },
            "Course: nullptr degerlendirme reddedilmeli");

        // Toplam 0 iken startGrading reddedilmeli
        expectException([&]() { course.startGrading(); },
            "Kural 3: agirlik toplami 0 iken startGrading reddedilmeli");

        course.addAssessment(new Exam("Vize", 30.0, 0.0));
        course.addAssessment(new Homework("Odev", 20.0, 10.0));

        // Toplam 50 iken startGrading reddedilmeli
        expectException([&]() { course.startGrading(); },
            "Kural 3: agirlik toplami 50 (!= 100) iken startGrading reddedilmeli");
        check(course.getStatus() == CourseStatus::Open,
            "Kural 3: basarisiz startGrading sonrasi durum Open kalmali");

        // Toplam 100'u asan ekleme (50 + 60 = 110) reddedilmeli
        expectException([&]() {
            Assessment* extra = new Exam("Asiri Final", 60.0, 40.0);
            try {
                course.addAssessment(extra);
            }
            catch (...) {
                delete extra; // Course sahiplenmedigi icin bellek sizintisini onle
                throw;
            }
            }, "Kural 3: toplam agirligi 100'u asan degerlendirme reddedilmeli");
        check(course.getAssessments().size() == 2,
            "Kural 3: reddedilen degerlendirme listeye eklenmemeli");

        // Tam 100'e tamamla ve baslat
        course.addAssessment(new Exam("Final", 50.0, 40.0));
        course.startGrading();
        check(course.getStatus() == CourseStatus::Grading,
            "Kural 3: agirlik tam 100 iken startGrading durumu Grading yapmali");
    }

    // 5) Kural 4: Durum makinesi (Open -> Grading -> Finalized) sinir testleri
    void testStateMachineRules() {
        cout << "\n--- 5. Kural 4 (Durum Makinesi) Testleri ---" << endl;

        Instructor inst(2001, "Ahmet Yilmaz", "ayilmaz", "pass", "Dr.");
        Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
        Student s2(1002, "Ayse Demir", "ademir", "12345", 30);

        // Politika olmadan olusturulan ders
        Course course(103, "Algoritmalar", 3, 10, &inst, nullptr);
        course.enroll(&s1);
        course.addAssessment(new Exam("Vize", 40.0, 0.0));
        course.addAssessment(new Exam("Final", 60.0, 40.0));

        // Open durumundayken yasakli islemler
        expectException([&]() { course.enterScore(1001, 0, 80.0); },
            "Kural 4: Open durumunda enterScore reddedilmeli");
        expectException([&]() { course.finalizeGrades(); },
            "Kural 4: Open durumunda finalizeGrades reddedilmeli");

        // Grading asamasina gec
        course.startGrading();

        // Grading durumundayken yasakli islemler
        expectException([&]() {
            Assessment* late = new Homework("Gec Odev", 10.0, 10.0);
            try {
                course.addAssessment(late);
            }
            catch (...) {
                delete late;
                throw;
            }
            }, "Kural 4: Grading durumunda addAssessment reddedilmeli");

        expectException([&]() {
            GradingPolicy* latePolicy = new LetterGrading();
            try {
                course.setPolicy(latePolicy);
            }
            catch (...) {
                delete latePolicy;
                throw;
            }
            }, "Kural 4: Grading durumunda setPolicy reddedilmeli");

        expectException([&]() { course.enroll(&s2); },
            "Kural 4: Grading durumunda enroll reddedilmeli");
        expectException([&]() { course.drop(1001); },
            "Kural 4: Grading durumunda drop reddedilmeli");
        expectException([&]() { course.startGrading(); },
            "Kural 4: Grading durumunda tekrar startGrading reddedilmeli");

        // Grading sirasinda gecersiz not/indeks/ogrenci kontrolleri
        expectException([&]() { course.enterScore(9999, 0, 70.0); },
            "Course: kayitli olmayan ogrenciye not girisi reddedilmeli");
        expectException([&]() { course.enterScore(1001, -1, 70.0); },
            "Course: gecersiz degerlendirme indeksi reddedilmeli");
        expectException([&]() { course.enterScore(1001, 0, 105.0); },
            "Course: Exam icin >100 not reddedilmeli");
        expectException([&]() { course.enterScore(1001, 0, -5.0); },
            "Course: negatif not reddedilmeli");

        // Politika atanmamis derste finalizeGrades reddedilmeli
        expectException([&]() { course.finalizeGrades(); },
            "Course: policy nullptr iken finalizeGrades reddedilmeli");

        // Politika ile bastan sona Finalized gecisi ve Finalized yasaklari
        Course finalizedCourse(104, "Isletim Sistemleri", 3, 10, &inst, new LetterGrading());
        finalizedCourse.enroll(&s1);
        finalizedCourse.addAssessment(new Exam("Final", 100.0, 0.0));
        finalizedCourse.startGrading();
        finalizedCourse.enterScore(1001, 0, 85.0);
        finalizedCourse.finalizeGrades();

        check(finalizedCourse.getStatus() == CourseStatus::Finalized,
            "Kural 4: finalizeGrades sonrasi durum Finalized olmali");

        expectException([&]() { finalizedCourse.enterScore(1001, 0, 90.0); },
            "Kural 4: Finalized durumunda enterScore reddedilmeli");
        expectException([&]() { finalizedCourse.enroll(&s2); },
            "Kural 4: Finalized durumunda enroll reddedilmeli");
        expectException([&]() { finalizedCourse.drop(1001); },
            "Kural 4: Finalized durumunda drop reddedilmeli");
        expectException([&]() { finalizedCourse.startGrading(); },
            "Kural 4: Finalized durumunda startGrading reddedilmeli");
        expectException([&]() { finalizedCourse.finalizeGrades(); },
            "Kural 4: Finalized durumunda tekrar finalizeGrades reddedilmeli");
    }

    // 6) PDF ornegi (70/8/60 -> 67.00 DC), baraj alti FF (85/10/35 -> 63.00 FF) ve girilmemis not=0 testi
    void testPdfScenarioAndBarajFF() {
        cout << "\n--- 6. PDF Ornegi, Baraj Alti FF ve Girilmemis Not Testi ---" << endl;

        Instructor inst(2001, "Ahmet Yilmaz", "ayilmaz", "pass", "Dr.");
        Student ali(1001, "Ali Kaya", "akaya", "12345", 30);
        Student ayse(1002, "Ayse Demir", "ademir", "12345", 30);
        Student mehmet(1003, "Mehmet Can", "mcan", "12345", 30);

        Course course(101, "Nesne Tabanli Programlama I", 4, 30, &inst, new LetterGrading());
        course.addAssessment(new Exam("Vize", 30.0, 0.0));
        course.addAssessment(new Homework("Odev", 20.0, 10.0));
        course.addAssessment(new Exam("Final", 50.0, 40.0));

        course.enroll(&ali);
        course.enroll(&ayse);
        course.enroll(&mehmet);

        course.startGrading();

        // Ali Kaya: 70, 8, 60 -> 21 + 16 + 30 = 67.00, DC
        course.enterScore(1001, 0, 70.0);
        course.enterScore(1001, 1, 8.0);
        course.enterScore(1001, 2, 60.0);

        // Ayse Demir: 85, 10, 35 -> 25.5 + 20 + 17.5 = 63.00, Final < 40 oldugu icin FF
        course.enterScore(1002, 0, 85.0);
        course.enterScore(1002, 1, 10.0);
        course.enterScore(1002, 2, 35.0);

        // Mehmet Can: sadece Vize=50 girildi, Odev ve Final girilmedi (0.00 sayilmali) -> 15.00, FF
        course.enterScore(1003, 0, 50.0);

        // Homework maxScore=10 asimi reddedilmeli
        expectException([&]() { course.enterScore(1001, 1, 11.0); },
            "Homework: maxScore (10) ustu not reddedilmeli");

        course.finalizeGrades();

        string table = captureGradeList(course);
        cout << table; // Tablo hizasini ve 2 ondalik formatini goruntule

        check(table.find("Kesinlesti") != string::npos,
            "printGradeList: durum etiketi 'Kesinlesti' olmali");
        check(table.find("1001") != string::npos &&
            table.find("67.00") != string::npos &&
            table.find("DC") != string::npos,
            "PDF Ornegi: Ali Kaya 67.00 DC cikmali");
        check(table.find("1002") != string::npos &&
            table.find("63.00") != string::npos &&
            table.find("FF") != string::npos,
            "Baraj Alti: Ayse Demir 63.00 ortalama ile Final<40 oldugu icin FF cikmali");
        check(table.find("1003") != string::npos &&
            table.find("15.00") != string::npos,
            "Girilmemis Not: Mehmet Can'in girilmeyen notlari 0 sayilip ortalama 15.00 olmali");
    }

    // 7) Bonus >100 tavani ve PassFailGrading (YT/YZ + baraj) testi
    void testBonusCapAndPassFail() {
        cout << "\n--- 7. >100 Tavani ve PassFailGrading Testleri ---" << endl;

        Instructor inst(2002, "Zeynep Arslan", "zarslan", "pass", "Prof. Dr.");
        Student s1(1004, "Can Ozturk", "cozturk", "12345", 30);
        Student s2(1005, "Elif Sahin", "esahin", "12345", 30);
        Student s3(1006, "Burak Yildiz", "byildiz", "12345", 30);

        // 7a) Project bonus ile >100 tavan testi (LetterGrading -> 100.00 AA)
        Course bonusCourse(201, "Yazilim Muhendisligi", 3, 10, &inst, new LetterGrading());
        bonusCourse.addAssessment(new Exam("Final", 50.0, 40.0));
        bonusCourse.addAssessment(new Project("Proje", 50.0, 10.0));
        bonusCourse.enroll(&s1);
        bonusCourse.startGrading();

        // Project icin 100 + bonusLimit (110) gecerli, 111 gecersiz olmali
        expectException([&]() { bonusCourse.enterScore(1004, 1, 111.0); },
            "Project: 100 + bonusLimit (110) ustu not reddedilmeli");

        bonusCourse.enterScore(1004, 0, 100.0); // 50.0
        bonusCourse.enterScore(1004, 1, 110.0); // 55.0 => toplam 105.0 -> tavan 100.00
        bonusCourse.finalizeGrades();

        string bonusTable = captureGradeList(bonusCourse);
        check(bonusTable.find("100.00") != string::npos &&
            bonusTable.find("AA") != string::npos,
            "Tavan Testi: 105.0 ham katki 100.00 AA olarak kesinlesmeli");

        // 7b) PassFailGrading testi (setPolicy ile Open durumunda degistirme dahil)
        Course pfCourse(202, "Seminer", 2, 10, &inst, new LetterGrading());
        pfCourse.setPolicy(new PassFailGrading()); // Open iken politika degisimi
        pfCourse.addAssessment(new Exam("Sinav", 50.0, 40.0));
        pfCourse.addAssessment(new Project("Sunum", 50.0, 10.0));
        pfCourse.enroll(&s1);
        pfCourse.enroll(&s2);
        pfCourse.enroll(&s3);
        pfCourse.startGrading();

        // s1: 70 ve 70 -> 70.00, baraj gecti -> YT
        pfCourse.enterScore(1004, 0, 70.0);
        pfCourse.enterScore(1004, 1, 70.0);

        // s2: 50 ve 50 -> 50.00 (<60) -> YZ
        pfCourse.enterScore(1005, 0, 50.0);
        pfCourse.enterScore(1005, 1, 50.0);

        // s3: 35 (<40 baraj) ve 110 -> 72.50 (>=60 ama passed=false) -> YZ
        pfCourse.enterScore(1006, 0, 35.0);
        pfCourse.enterScore(1006, 1, 110.0);

        pfCourse.finalizeGrades();

        string pfTable = captureGradeList(pfCourse);
        cout << pfTable;

        check(pfTable.find("70.00") != string::npos && pfTable.find("YT") != string::npos,
            "PassFailGrading: 70.00 ve baraj ustu YT olmali");
        check(pfTable.find("50.00") != string::npos && pfTable.find("YZ") != string::npos,
            "PassFailGrading: 50.00 (<60) YZ olmali");
        check(pfTable.find("72.50") != string::npos,
            "PassFailGrading: 72.50 ortalama dogru hesaplanmali (baraj alti YZ)");
    }

} // namespace

int main() {
    cout << "=== Course & Enrollment Birim Testleri Basliyor ===" << endl;

    testEnrollmentUnit();
    testCourseConstructor();
    testCapacityDuplicateAndDrop();
    testWeightsAndStartGrading();
    testStateMachineRules();
    testPdfScenarioAndBarajFF();
    testBonusCapAndPassFail();

    cout << "\n=== Test Ozeti ===" << endl;
    cout << "Gecen: " << passedTests << " | Kalan: " << failedTests << endl;

    return (failedTests == 0) ? 0 : 1;
}