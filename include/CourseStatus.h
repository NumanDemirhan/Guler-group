/*
 * Dosya: CourseStatus.h
 * Yazar: Ülkü Bideci
 * Tarih: 24.12.2026
 */

#ifndef COURSESTATUS_H
#define COURSESTATUS_H

 // dersin o an hangi aşamada olduğunu takip etmek için
enum class CourseStatus {
    Open,       // kayıt, bırakma ve değerlendirme ekleme açık
    Grading,    // not girişi yapılıyor
    Finalized   // notlar kesinleşti, değişiklik yapılamaz
};

#endif
