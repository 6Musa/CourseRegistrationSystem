/*
 * Dosya: CourseStatus.cpp
 * Yazar: Musa Balikci
 * Tarih: 29.12.2026
 * Aciklama: CourseStatus icin yardimci fonksiyonun gerceklemesini icerir.
 */

#include "CourseStatus.h"

 // Her CourseStatus durumunu karsilik gelen metin degerine esler.
std::string courseStatusToString(CourseStatus status) {
    switch (status) {
    case CourseStatus::Open:
        return "Open";
    case CourseStatus::Grading:
        return "Grading";
    case CourseStatus::Finalized:
        return "Finalized";
    default:
        return "Unknown";
    }
}