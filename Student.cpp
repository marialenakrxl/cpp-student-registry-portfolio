#include "Student.h"
#include "Lesson.h"

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <limits>
#include <utility>

using namespace std;

// Constructor 1
Student::Student(const char* am, string name)
    : AM(nullptr), fullName(name), gender('-'), semester(1) {
    setAM(am);
}

// Constructor 2
Student::Student(const char* am, string name, char gen, unsigned int sem)
    : AM(nullptr), fullName(name), gender(gen), semester(sem) {
    setAM(am);
}

// Copy constructor
Student::Student(const Student& other)
    : AM(nullptr),
      fullName(other.fullName),
      gender(other.gender),
      semester(other.semester),
      lessons(other.lessons) {
    setAM(other.AM);
}

// Copy assignment operator
Student& Student::operator=(const Student& other) {
    if (this != &other) {
        Student temp(other);

        std::swap(AM, temp.AM);
        fullName.swap(temp.fullName);
        std::swap(gender, temp.gender);
        std::swap(semester, temp.semester);
        lessons.swap(temp.lessons);
    }

    return *this;
}

// Destructor
Student::~Student() {
	// Release memory allocated for the student ID
	delete[] AM;
}

// Getters
const char* Student::getAM() const {
	return AM;
}

string Student::getFullName() const {
	return fullName;
}

char Student::getGender() const {
	return gender;
}

unsigned int Student::getSemester() const {
	return semester;
}

string Student::getMemberType() const {
	return "Student";
}

// Setters
void Student::setAM(const char* am) {
    if (am == nullptr) {
        throw std::invalid_argument("Student ID cannot be null.");
    }

    char* temp = new char[strlen(am) + 1];
    strcpy(temp, am);

    delete[] AM;
    AM = temp;
}

void Student::setFullName(string name) {
    fullName = name;
}

void Student::setGender(char g) {
    gender = g;
}

void Student::setSemester(unsigned int sem) {
    semester = sem;
}

// Display records
void Student::print(ostream& out) const {
	// Get the C-string for displaying its length
	const char* cName = fullName.c_str();	//Convert to C-string

	out << "Student ID: " << AM
		<< ", Full name: " << fullName
		<< " (" << strlen(cName) + 1 << ")"
		<< ", Gender: " << gender
		<< ", Semester: " << semester
		<< endl;
}

// Operators
// Prefix increment
Student& Student::operator++() {
	return *this += 1;
}

// Postfix increment: preserve the previous state
Student Student::operator++(int) {
	Student temp(*this);
	++(*this);
	return temp;
}

// Addition assignment operator
// Increase the semester by value
Student& Student::operator+=(int value) {
    if (value < 0) {
        throw std::invalid_argument("Semester increment cannot be negative.");
    }

    auto increment = static_cast<unsigned int>(value);

    if (increment > std::numeric_limits<unsigned int>::max() - semester) {
        throw std::overflow_error("Semester overflow.");
    }

    semester += increment;
    return *this;
}

// Subtraction assignment operator
// Decrease the semester by value
Student& Student::operator-=(int value) {
    if (value < 0) {
        throw std::invalid_argument("Semester decrement cannot be negative.");
    }

    auto decrement = static_cast<unsigned int>(value);

    if (decrement >= semester) {
        semester = 1;
    } else {
        semester -= decrement;
    }

    return *this;
}

// Toggle gender
Student& Student::operator-() {
	if (gender == 'M') {
		gender = 'F';
	} else if (gender == 'F') {
		gender = 'M';
	}

	return *this;
}

void Student::addLesson(Lesson* lesson) {
	
	if (!lesson) throw invalid_argument("Course cannot be null.");
	
	if (find(lessons.begin(), lessons.end(), lesson) == lessons.end()) {
		lessons.push_back(lesson);
	}
}

void Student::removeLesson(Lesson* lesson) {
	lessons.erase(remove(lessons.begin(), lessons.end(), lesson), lessons.end());
}

const vector<Lesson*>& Student::getLessons() const {
	return lessons;
}

void Student::printLessons(ostream& out) const {
	out << "Courses attended by "
		<< fullName << ":" << endl;
		
	if (lessons.empty()) {
		out << "No courses found." << endl;
		return;
	}
	
	for (std::size_t i = 0; i < lessons.size(); i++) {
		lessons[i]->print(out);
		out << endl;
	}
}

void Student::sendEmail(string message) const {
	cout << "[Simulation] Email to student "
		 << fullName
		 << " with message: " << message << endl;
}