/*
 * Dosya   : test_instructor.cpp
 * Yazar   : Numan Demirhan
 * Tarih   : 28.12.2026
 * Aciklama: Instructor sinifinin yapici, getter/setter, polimorfizm ve
 *           8 secenekli yonetim menusu icin birim ve entegrasyon testleri.
 */

#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Project.h"
#include "Student.h"
#include "SystemException.h"
#include "User.h"

#include <iostream>
#include <sstream>
#include <string>

static int gecenSayisi = 0;
static int kalanSayisi = 0;

// Basit dogrulama yardimcisi
static void kontrolEt(bool kosul, const std::string& mesaj) {
    if (kosul) {
        std::cout << "[PASS] " << mesaj << '\n';
        ++gecenSayisi;
    }
    else {
        std::cout << "[FAIL] " << mesaj << '\n';
        ++kalanSayisi;
    }
}

int main() {
    std::cout << "=== Instructor Birim Testleri Basliyor ===\n";

    // 1. Yapici ve getter testleri
    std::cout << "\n--- 1. Yapici ve Getter Testleri ---\n";
    Instructor hoca1(1, "Ahmet Yilmaz", "ayilmaz", "12345", "Dr.");
    kontrolEt(hoca1.getID() == 1, "getID dogru donmeli");
    kontrolEt(hoca1.getName() == "Ahmet Yilmaz", "getName dogru donmeli");
    kontrolEt(hoca1.getUsername() == "ayilmaz", "getUsername dogru donmeli");
    kontrolEt(hoca1.getTitle() == "Dr.", "getTitle dogru donmeli");
    kontrolEt(hoca1.getRole() == "Instructor", "getRole 'Instructor' donmeli");
    kontrolEt(hoca1.checkAccount("ayilmaz", "12345"), "checkAccount dogru sifreyi kabul etmeli");
    kontrolEt(!hoca1.checkAccount("ayilmaz", "yanlis"), "checkAccount yanlis sifreyi reddetmeli");
    hoca1.printProperties();

    // 2. setTitle ve bos unvan hata testleri
    std::cout << "\n--- 2. Unvan Dogrulama Testleri ---\n";
    hoca1.setTitle("Prof. Dr.");
    kontrolEt(hoca1.getTitle() == "Prof. Dr.", "setTitle gecerli unvani guncellemeli");

    bool bosYapiciHatasi = false;
    try {
        Instructor hatali(9, "Test Hoca", "thoca", "123", "");
    }
    catch (const SystemException&) {
        bosYapiciHatasi = true;
    }
    kontrolEt(bosYapiciHatasi, "Bos unvan ile Instructor olusturma reddedilmeli");

    bool bosSetHatasi = false;
    try {
        hoca1.setTitle("");
    }
    catch (const SystemException&) {
        bosSetHatasi = true;
    }
    kontrolEt(bosSetHatasi, "setTitle bos degeri reddetmeli");
    kontrolEt(hoca1.getTitle() == "Prof. Dr.", "Hatali setTitle sonrasi eski unvan korunmali");

    // 3. Polimorfizm testi (User* uzerinden)
    std::cout << "\n--- 3. Polimorfizm Testi ---\n";
    User* kullaniciPtr = &hoca1;
    kontrolEt(kullaniciPtr->getRole() == "Instructor", "User* uzerinden getRole 'Instructor' donmeli");
    kullaniciPtr->printProperties();

    // 4. showMenu entegrasyon testi (std::cin yonlendirme ile)
    std::cout << "\n--- 4. showMenu Entegrasyon Testi ---\n";
    Department dept("Bilgisayar Muhendisligi");
    Instructor* inst1 = new Instructor(10, "Ahmet Yilmaz", "ayilmaz", "12345", "Dr.");
    Instructor* inst2 = new Instructor(20, "Zeynep Arslan", "zarslan", "12345", "Doc. Dr.");
    Student* ogrenci1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    dept.addUser(inst1);
    dept.addUser(inst2);
    dept.addUser(ogrenci1);

    // Ders 101: inst1'e ait, baslangicta %80 agirlikli ve Open
    Course* ders101 = new Course(101, "OOP I", 4, 10, inst1, new LetterGrading());
    ders101->addAssessment(new Exam("Vize", 30.0));
    ders101->addAssessment(new Homework("Odev", 20.0, 10.0));
    ders101->addAssessment(new Project("Proje", 30.0, 10.0));
    dept.addCourse(ders101);
    dept.enroll(ogrenci1, 101);

    // Ders 102: inst2'ye ait (yetkisiz erisim testi icin)
    Course* ders102 = new Course(102, "Veri Yapilari", 4, 10, inst2, new LetterGrading());
    dept.addCourse(ders102);

    // Menu senaryosu (her satir kullanicinin klavyeden girdigi siradaki secimlerdir)
    std::string girdiler;
    girdiler += "1\n";                       // Kendi derslerini listele
    girdiler += "2\n101\n1\nFinal\n20\n40\n"; // Ders 101'e %20 Final ekle (toplam %100 olur)
    girdiler += "2\n101\n1\nQuiz\n10\n0\n";   // %100 ustu Quiz eklemeyi dene (reddedilmeli)
    girdiler += "3\n101\n2\n";               // Politikayi PassFailGrading (2) yap
    girdiler += "4\n101\n";                  // Not girisini baslat
    girdiler += "5\n101\n1001\n0\n70\n";     // Vize = 70
    girdiler += "5\n101\n1001\n1\n8\n";      // Odev = 8
    girdiler += "5\n101\n1001\n2\n80\n";     // Proje = 80
    girdiler += "5\n101\n1001\n3\n60\n";     // Final = 60
    girdiler += "6\n101\n";                  // Notlari kesinlestir
    girdiler += "7\n101\n";                  // Ders 101 not listesini goster
    girdiler += "7\n102\n";                  // Baska hocanin dersini acmayi dene (reddedilmeli)
    girdiler += "8\n";                       // Oturumu kapat

    std::streambuf* eskiCin = std::cin.rdbuf();
    std::istringstream sahteCin(girdiler);
    std::cin.rdbuf(sahteCin.rdbuf());

    inst1->showMenu(dept);

    std::cin.rdbuf(eskiCin);

    kontrolEt(ders101->getAssessments().size() == 4, "Ders 101'de tam 4 degerlendirme olmali (fazla %10 reddedilmeli)");
    kontrolEt(ders101->getStatus() == CourseStatus::Finalized, "Ders 101 durumu Finalized olmali");
    kontrolEt(ders102->getStatus() == CourseStatus::Open, "Baska hocanin dersi (102) degismemis olmali");

    std::cout << "\n=== Test Ozeti ===\n";
    std::cout << "Gecen: " << gecenSayisi << " | Kalan: " << kalanSayisi << '\n';
    return (kalanSayisi == 0) ? 0 : 1;
}
