/*
 * Dosya: test_infrastructure.cpp
 * Yazar: Musa Balikci
 * Tarih: 30.12.2026
 * Aciklama: CourseStatus, SystemException ve Utils altyapi bilesenlerinin
 *           dogru calistigini dogrulayan bagimsiz test programidir.
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "CourseStatus.h"
#include "SystemException.h"
#include "Utils.h"

 // findByID sablon fonksiyonunu test etmek icin kullanilan gecici ornek sinif.
class TestItem {
private:
    int id;
    std::string label;

public:
    TestItem(int itemID, const std::string& itemLabel)
        : id(itemID), label(itemLabel) {
    }

    int getID() const {
        return id;
    }

    std::string getLabel() const {
        return label;
    }
};

// CourseStatus degerlerinin metne donusumunu test eder.
void testCourseStatus() {
    assert(courseStatusToString(CourseStatus::Open) == "Open");
    assert(courseStatusToString(CourseStatus::Grading) == "Grading");
    assert(courseStatusToString(CourseStatus::Finalized) == "Finalized");
    std::cout << "[BASARILI] CourseStatus testleri" << std::endl;
}

// SystemException sinifinin firlatilmasini ve yakalanmasini test eder.
void testSystemException() {
    bool caughtCustom = false;
    try {
        throw SystemException("Ders kapasitesi dolu.");
    }
    catch (const SystemException& ex) {
        caughtCustom = (std::string(ex.what()) == "Ders kapasitesi dolu.");
    }
    assert(caughtCustom);

    bool caughtBase = false;
    try {
        throw SystemException("Kredi siniri asildi.");
    }
    catch (const std::runtime_error& ex) {
        caughtBase = (std::string(ex.what()) == "Kredi siniri asildi.");
    }
    assert(caughtBase);

    std::cout << "[BASARILI] SystemException testleri" << std::endl;
}

// findByID ve roundToTwoDecimals fonksiyonlarini test eder.
void testUtils() {
    TestItem first(101, "Ilk");
    TestItem second(102, "Ikinci");
    std::vector<TestItem*> items = { &first, nullptr, &second };

    TestItem* found = findByID(items, 102);
    assert(found != nullptr && found->getLabel() == "Ikinci");
    assert(findByID(items, 999) == nullptr);

    assert(std::fabs(roundToTwoDecimals(67.456) - 67.46) < 1e-9);
    assert(std::fabs(roundToTwoDecimals(89.994) - 89.99) < 1e-9);
    assert(std::fabs(roundToTwoDecimals(-0.001) - 0.0) < 1e-9);

    std::cout << "[BASARILI] Utils testleri" << std::endl;
}

int main() {
    testCourseStatus();
    testSystemException();
    testUtils();
    std::cout << "Tum Faz 1 altyapi testleri basariyla tamamlandi." << std::endl;
    return 0;
}