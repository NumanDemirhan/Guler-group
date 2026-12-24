/*
 * Dosya: Enrollment.cpp
 * Yazar: Ülkü Bideci
 * Tarih: 24.12.2026
 */

#include "Enrollment.h"
#include "Assessment.h"
#include <cmath> //round icin eklendi
#include <stdexcept> //throw icin eklendi

 // constructor: öğrenciyi atar, ortalama ve harf notunu başlangıç değerine çeker
Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {
}

// temel getter metotları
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

// startGrading cagrildiginda değerlendirme sayısı kadar yer acip hepsini 0.0 yapar
// böylece girilmeyen notlar otomatik olarak 0 sayılır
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

// tüm değerlendirmelerin ağırlıklı katkısını toplayıp ortalamayı hesaplar
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;

    // her değerlendirmenin kendi contribution fonksiyonunu çağırıp toplama ekle
    // size_t kullanmamın sebebi derlenen sisteme gore otomatik boyutlanması ve eleman sayisi icin kullanılıyo olusu
    for (size_t i = 0; i < assessments.size() && i < scores.size(); ++i) {
        total += assessments[i]->contribution(scores[i]);
    }

    // bonus puanlar yüzünden ortalama 100'ü geçerse 100'de sabitler
    if (total > 100.0) {
        total = 100.0;
    }

    // ortalamayı 2 ondalık basamaga yuvarla ve kaydet
    average = round(total * 100.0) / 100.0;
    return average;
}

// kesinlestirme sırasında hesaplanan harf notunu atar
void Enrollment::setLetterGrade(const string& grade) {
    letterGrade = grade;
}