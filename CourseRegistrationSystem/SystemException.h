/*
 * Dosya: SystemException.h
 * Yazar: Musa Balikci
 * Tarih: 29.12.2026
 * Aciklama: Ders kayit ve not sistemindeki kural ihlallerini bildirmek
 *           icin kullanilan ozel hata (exception) sinifini tanimlar.
 */

#ifndef SYSTEM_EXCEPTION_H
#define SYSTEM_EXCEPTION_H

#include <stdexcept>
#include <string>

 // Sistem kurallari ihlal edildiginde firlatilan ozel hata sinifi.
class SystemException : public std::runtime_error {
public:
    // Hata mesajini alarak temel std::runtime_error sinifini baslatir.
    explicit SystemException(const std::string& message);
};

#endif // SYSTEM_EXCEPTION_H
