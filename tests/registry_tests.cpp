#include "Foithtologio.h"

#include <cassert>
#include <cstring>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>

template <typename Function>
void expectException(Function function) {
    bool rejected = false;

    try {
        function();
    } catch (const std::exception&) {
        rejected = true;
    }

    assert(rejected);
}

int main() {
    // Test 1: Student operations
    Student student("S001", "Alex Example", 'M', 3);

    student += 2;
    assert(student.getSemester() == 5);

    student -= 10;
    assert(student.getSemester() == 1);

    expectException([&]() { student += -1; });
    expectException([&]() { student -= -1; });

    std::cout << "PASS: Student semester operations\n";

    // Test 2: Student deep copying
    Student copy(student);
    copy.setAM("S002");

    assert(std::strcmp(student.getAM(), "S001") == 0);
    assert(std::strcmp(copy.getAM(), "S002") == 0);

    copy = student;
    copy.setAM(copy.getAM());

    assert(std::strcmp(copy.getAM(), "S001") == 0);
    assert(copy.getAM() != student.getAM());

    std::cout << "PASS: Student deep copying\n";

    // Test 3: Professor deep copying
    Professor original("P001", "Taylor Example", 'F', "Computer Science");
    Professor professorCopy(original);

    professorCopy.setCode("P002");
    assert(std::strcmp(original.getCode(), "P001") == 0);

    professorCopy = original;
    professorCopy.setCode(professorCopy.getCode());

    assert(std::strcmp(professorCopy.getCode(), "P001") == 0);
    assert(professorCopy.getCode() != original.getCode());

    std::cout << "PASS: Professor deep copying\n";

    // Test 4: Registry creation and relationships
    Foithtologio registry;

    auto professor = std::make_unique<Professor>(
        "P001", "Taylor Example", 'F', "Computer Science"
    );

    registry.addProfessor(professor.get());
    Professor* registeredProfessor = professor.release();

    auto registeredStudent = std::make_unique<Student>(
        "S001", "Alex Example", 'M', 3
    );

    registry.addStudent(registeredStudent.get());
    registeredStudent.release();

    auto lesson = std::make_unique<Lesson>(
        "CS101", "Object-Oriented Programming", 2, registeredProfessor
    );

    registry.addLesson(lesson.get());
    lesson.release();

    registry.findStudent("S001")->addLesson(
        registry.findLesson("CS101")
    );

    assert(registry.getStudentCount() == 1);
    assert(registry.getProfessorCount() == 1);
    assert(registry.getLessonCount() == 1);

    assert(registry.findStudent("S001")->getLessons().size() == 1);
    assert(registeredProfessor->getTeachingLessons().size() == 1);

    std::cout << "PASS: Registry creation and relationships\n";

    // Test 5: Duplicate records
    auto duplicate = std::make_unique<Student>(
        "S001", "Duplicate Student", 'F', 2
    );

    expectException([&]() {
        registry.addStudent(duplicate.get());
    });

    assert(registry.getStudentCount() == 1);

    std::cout << "PASS: Duplicate ID validation\n";

    // Test 6: Update student
    registry.updateStudent("S001", "Updated Student", 'M', 4);

    assert(registry.findStudent("S001")->getFullName() == "Updated Student");
    assert(registry.findStudent("S001")->getSemester() == 4);

    std::cout << "PASS: Student update\n";

    // Test 7: CSV round trip
    registry.saveToCSV();

    Foithtologio restored;
    restored.loadFromCSV();

    assert(restored.getStudentCount() == 1);
    assert(restored.getProfessorCount() == 1);
    assert(restored.getLessonCount() == 1);

    assert(restored.findStudent("S001")->getLessons().size() == 1);
    assert(restored.findLesson("CS101")->getLessonProfessor()
           == restored.findProfessor("P001"));

    std::cout << "PASS: CSV save/load round trip\n";

    // Test 8: Failed CSV import preserves data
    {
        std::ofstream corruptFile("students.csv");
        corruptFile << "S009;Broken;F;invalid\n";
    }

    expectException([&]() {
        restored.loadFromCSV();
    });

    assert(restored.getStudentCount() == 1);
    assert(restored.findStudent("S001") != nullptr);

    std::cout << "PASS: Failed CSV import preserves data\n";

    // Test 9: Professor deletion
    registry.deleteProfessor("P001");

    assert(registry.getProfessorCount() == 0);
    assert(registry.findLesson("CS101")->getLessonProfessor() == nullptr);

    std::cout << "PASS: Professor deletion\n";

    // Test 10: Course deletion
    restored.deleteLesson("CS101");

    assert(restored.getLessonCount() == 0);
    assert(restored.findStudent("S001")->getLessons().empty());
    assert(restored.findProfessor("P001")->getTeachingLessons().empty());

    std::cout << "PASS: Course deletion and relationship cleanup\n";

    std::cout << "\nAll 10 test groups passed.\n";

    return 0;
}