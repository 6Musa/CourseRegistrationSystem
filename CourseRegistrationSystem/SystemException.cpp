/*
 * Dosya: SystemException.cpp
 * Yazar: Musa Balikci
 * Tarih: 29.12.2026
 * Aciklama: SystemException sinifinin yapici (constructor) fonksiyonunu gercekler.
 */

#include "SystemException.h"

 // Gelen hata mesajini ust sinif olan std::runtime_error yapicisina iletir.
SystemException::SystemException(const std::string& message)
    : std::runtime_error(message) {}