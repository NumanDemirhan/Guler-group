/*
- Dosya: Enrollment.cpp
- Yazar: Ulku Bideci
- Tarih: 26.12.2026
 */

#include "Enrollment.h"
#include "Assessment.h"
#include "SystemException.h"
#include <cmath> // round icin eklendi

using namespace std;

 // constructor: ogrenciyi atar, bossa hata firlatir; ortalama ve harf notunu baslangic degerine ceker
Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {
    if (student == nullptr) {
        throw SystemException("Ogrenci bilgisi bos olamaz.");
    }
}

// temel getter metotlari
Student* Enrollment::getStudent() const {
    return student;
}

const vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getAverage() const {
    return average;
}

const string& Enrollment::getLetterGrade() const {
    return letterGrade;
}

// startGrading cagrildiginda degerlendirme sayisi kadar yer acip hepsini 0.0 yapar
// boylece girilmeyen notlar otomatik olarak 0 sayilir
void Enrollment::resizeScores(size_t count) {
    scores.assign(count, 0.0);
}

// belirtilen indeksteki degerlendirmenin notunu gunceller
void Enrollment::setScore(int index, double score) {
    // indeks vector sinirlari disindaysa hata firlat
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw SystemException("Gecersiz degerlendirme indeksi.");
    }
    scores[index] = score;
}

// tum degerlendirmelerin agirlikli katkisini toplayip ortalamayi hesaplar
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;

    // her degerlendirmenin kendi contribution fonksiyonunu cagirip toplama ekle
    // size_t kullanmamin sebebi derlenen sisteme gore otomatik boyutlanmasi ve eleman sayisi icin kullaniliyo olusu
    for (size_t i = 0; i < assessments.size() && i < scores.size(); ++i) {
        total += assessments[i]->contribution(scores[i]);
    }

    // bonus puanlar yuzunden ortalama 100'u gecerse 100'de sabitler
    if (total > 100.0) {
        total = 100.0;
    }

    // ortalamayi 2 ondalik basamaga yuvarla ve kaydet
    average = round(total * 100.0) / 100.0;
    return average;
}

// kesinlestirme sirasinda hesaplanan harf notunu atar
void Enrollment::setLetterGrade(const string& grade) {
    letterGrade = grade;
}