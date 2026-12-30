/*
 * Dosya: test_assessments_grading.cpp
 * Aciklama: Assessment (Exam, Homework, Project) ve GradingPolicy
 *           (LetterGrading, PassFailGrading) siniflarini test eder.
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "SystemException.h"

 // Exam sinifinin hesaplama, baraj notu ve hata kontrollerini test eder.
void testExam() {
    Exam midterm("Midterm", 30.0);
    assert(midterm.getName() == "Midterm");
    assert(std::fabs(midterm.getWeight() - 30.0) < 1e-9);
    assert(std::fabs(midterm.getMaxScore() - 100.0) < 1e-9);
    assert(std::fabs(midterm.contribution(70.0) - 21.0) < 1e-9);
    assert(midterm.isPassing(0.0) == true);

    Exam finalExam("Final", 50.0, 40.0);
    assert(finalExam.isPassing(40.0) == true);
    assert(finalExam.isPassing(39.9) == false);
    assert(std::fabs(finalExam.contribution(60.0) - 30.0) < 1e-9);

    bool caughtInvalidScore = false;
    try {
        finalExam.contribution(105.0);
    }
    catch (const SystemException&) {
        caughtInvalidScore = true;
    }
    assert(caughtInvalidScore);

    bool caughtInvalidMin = false;
    try {
        Exam badExam("Bad", 20.0, -5.0);
    }
    catch (const SystemException&) {
        caughtInvalidMin = true;
    }
    assert(caughtInvalidMin);

    std::cout << "[BASARILI] Exam testleri" << std::endl;
}

// Homework sinifinin maxScore oranli hesaplama ve sinir kontrollerini test eder.
void testHomework() {
    Homework hw("HW1", 20.0, 10.0);
    assert(std::fabs(hw.getMaxScore() - 10.0) < 1e-9);
    assert(std::fabs(hw.contribution(8.0) - 16.0) < 1e-9);
    assert(hw.isPassing(0.0) == true);

    bool caughtOverMax = false;
    try {
        hw.contribution(11.0);
    }
    catch (const SystemException&) {
        caughtOverMax = true;
    }
    assert(caughtOverMax);

    bool caughtZeroMax = false;
    try {
        Homework badHw("BadHW", 10.0, 0.0);
    }
    catch (const SystemException&) {
        caughtZeroMax = true;
    }
    assert(caughtZeroMax);

    std::cout << "[BASARILI] Homework testleri" << std::endl;
}

// Project sinifinin ek puan (bonusLimit) hesabini ve sinirlarini test eder.
void testProject() {
    Project proj("TermProject", 30.0, 10.0);
    assert(std::fabs(proj.getMaxScore() - 110.0) < 1e-9);
    assert(std::fabs(proj.contribution(110.0) - 33.0) < 1e-9);
    assert(proj.isPassing(0.0) == true);

    bool caughtOverBonus = false;
    try {
        proj.contribution(111.0);
    }
    catch (const SystemException&) {
        caughtOverBonus = true;
    }
    assert(caughtOverBonus);

    std::cout << "[BASARILI] Project testleri" << std::endl;
}

// LetterGrading ve PassFailGrading politikalarini sinir degerleriyle test eder.
void testGradingPolicies() {
    LetterGrading letter;
    assert(letter.letterFor(90.0, true) == "AA");
    assert(letter.letterFor(89.996, true) == "AA");
    assert(letter.letterFor(89.994, true) == "BA");
    assert(letter.letterFor(85.0, true) == "BA");
    assert(letter.letterFor(80.0, true) == "BB");
    assert(letter.letterFor(75.0, true) == "CB");
    assert(letter.letterFor(70.0, true) == "CC");
    assert(letter.letterFor(67.0, true) == "DC");
    assert(letter.letterFor(60.0, true) == "DD");
    assert(letter.letterFor(50.0, true) == "FD");
    assert(letter.letterFor(49.99, true) == "FF");
    assert(letter.letterFor(95.0, false) == "FF");

    PassFailGrading passFail;
    assert(passFail.letterFor(60.0, true) == "YT");
    assert(passFail.letterFor(59.996, true) == "YT");
    assert(passFail.letterFor(59.994, true) == "YZ");
    assert(passFail.letterFor(85.0, false) == "YZ");

    std::cout << "[BASARILI] GradingPolicy testleri" << std::endl;
}

// Polymorphism kullanarak yonergedeki ornek senaryoyu uctan uca test eder.
void testPolymorphicScenario() {
    std::vector<Assessment*> assessments;
    assessments.push_back(new Exam("Midterm", 30.0));
    assessments.push_back(new Homework("Homework", 20.0, 10.0));
    assessments.push_back(new Exam("Final", 50.0, 40.0));

    GradingPolicy* policy = new LetterGrading();

    // Senaryo 1: 70, 8, 60 -> 21 + 16 + 30 = 67.00 -> DC
    std::vector<double> scores1 = { 70.0, 8.0, 60.0 };
    double avg1 = 0.0;
    bool passed1 = true;
    for (size_t i = 0; i < assessments.size(); ++i) {
        avg1 += assessments[i]->contribution(scores1[i]);
        if (!assessments[i]->isPassing(scores1[i])) {
            passed1 = false;
        }
    }
    assert(std::fabs(avg1 - 67.0) < 1e-9);
    assert(policy->letterFor(avg1, passed1) == "DC");

    // Senaryo 2: Final 35 (< 40 baraji) -> ortalama ne olursa olsun FF
    std::vector<double> scores2 = { 85.0, 10.0, 35.0 };
    double avg2 = 0.0;
    bool passed2 = true;
    for (size_t i = 0; i < assessments.size(); ++i) {
        avg2 += assessments[i]->contribution(scores2[i]);
        if (!assessments[i]->isPassing(scores2[i])) {
            passed2 = false;
        }
    }
    assert(passed2 == false);
    assert(policy->letterFor(avg2, passed2) == "FF");

    // Dinamik bellegi temizle (virtual destructor burada devreye girer).
    for (Assessment* a : assessments) {
        delete a;
    }
    delete policy;

    std::cout << "[BASARILI] Polymorphism senaryo testi" << std::endl;
}

int main() {
    testExam();
    testHomework();
    testProject();
    testGradingPolicies();
    testPolymorphicScenario();
    std::cout << "Tum Faz 2 testleri basariyla tamamlandi." << std::endl;
    return 0;
}