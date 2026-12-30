/*
 * Dosya: CourseStatus.h
 * Yazar: Musa Balikci
 * Tarih: 29.12.2026
 * Aciklama: Bir dersin yasam dongusu durumlarini (CourseStatus)
 *           ve bu durumlari metne ceviren yardimci fonksiyonu tanimlar.
 */

#ifndef COURSE_STATUS_H
#define COURSE_STATUS_H

#include <string>

 // Bir dersin yalnizca ileri dogru degisebilen durumlarini temsil eder.
enum class CourseStatus {
    Open,
    Grading,
    Finalized
};

// CourseStatus degerini ekranda gosterilecek metne cevirir.
std::string courseStatusToString(CourseStatus status);

#endif // COURSE_STATUS_H
