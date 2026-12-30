/*
 * Dosya: Department.h
 * Aciklama: Bolumdeki kullanicilari, dersleri, kimlik dogrulamayi ve
 *           kredi siniri denetimli kayit islemlerini yoneten Department sinifini tanimlar.
 */

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class Course;
class Instructor;
class Student;
class User;

// Sistemdeki tum kullanici ve dersleri yoneten ana bolum sinifi.
class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department();

    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    std::string getName() const;

    void addUser(User* user);
    void addCourse(Course* course);

    User* authenticate(const std::string& username, const std::string& password) const;
    User* findUserByID(int userID) const;
    Course* findCourseByID(int courseID) const;

    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    int getStudentTotalCredits(const Student* student) const;
    std::vector<Course*> getStudentCourses(const Student* student) const;
    std::vector<Course*> getInstructorCourses(const Instructor* instructor) const;

    void enroll(Student* student, int courseID);
    void drop(Student* student, int courseID);

    void listAllCourses() const;
    void printStudentTranscript(const Student* student) const;
};

#endif // DEPARTMENT_H