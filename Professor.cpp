#include "Professor.h"
#include "Lesson.h"

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

Professor::Professor(const char* pCode, string name)
    : code(nullptr), fullName(name), gender('-'), specialty("Unknown") {
    setCode(pCode);
}

Professor::Professor(const char* pCode, string name, char gen, string spec)
    : code(nullptr), fullName(name), gender(gen), specialty(spec) {
    setCode(pCode);
}

Professor::Professor(const Professor& other)
    : code(nullptr),
      fullName(other.fullName),
      gender(other.gender),
      specialty(other.specialty),
      teachingLessons(other.teachingLessons) {
    setCode(other.code);
}

Professor& Professor::operator=(const Professor& other) {
    if (this != &other) {
        Professor temp(other);

        std::swap(code, temp.code);
        fullName.swap(temp.fullName);
        std::swap(gender, temp.gender);
        specialty.swap(temp.specialty);
        teachingLessons.swap(temp.teachingLessons);
    }

    return *this;
}

// Destructor
Professor::~Professor() {
	// Release memory allocated for the professor code
	delete[] code;
}

// Getters
const char* Professor::getCode() const {
	return code;
}

string Professor::getFullName() const {
	return fullName;
}

char Professor::getGender() const {
	return gender;
}

string Professor::getSpecialty() const {
	return specialty;
}

string Professor::getMemberType() const {
	return "Professor";
}

// Setters
void Professor::setCode(const char* pCode) {
    if (pCode == nullptr) {
        throw std::invalid_argument("Professor code cannot be null.");
    }

    char* temp = new char[strlen(pCode) + 1];
    strcpy(temp, pCode);

    delete[] code;
    code = temp;
}

void Professor::setFullName(string name) {
    fullName = name;
}

void Professor::setGender(char g) {
    gender = g;
}

void Professor::setSpecialty(string spec) {
    specialty = spec;
}

// Display records
void Professor::print(ostream& out) const {
	
	out << "Code: " << code
		<< ", Full name: " << fullName
		<< ", Gender: " << gender
		<< ", Specialty: " << specialty;
}

void Professor::addTeachingLesson(Lesson* lesson) {
	
	if (!lesson) throw invalid_argument("Course cannot be null.");
	
	if (find(teachingLessons.begin(), teachingLessons.end(), lesson) == teachingLessons.end()) {
		teachingLessons.push_back(lesson);
	}
}

void Professor::removeLesson(Lesson* lesson) {
	teachingLessons.erase(remove(teachingLessons.begin(), teachingLessons.end(), lesson), teachingLessons.end());
}

const vector<Lesson*>& Professor::getTeachingLessons() const {
	return teachingLessons;
}

void Professor::printTeachingLessons(ostream& out) const {
	out << "Courses taught by "
		<< fullName << ":" << endl;
		
	if (teachingLessons.empty()) {
		out << "No courses found." << endl;
		return;
	}
	
	for (std::size_t i = 0; i < teachingLessons.size(); i++) {
		teachingLessons[i]->print(out);
		out << endl;
	}
}

void Professor::sendEmail(string message) const {
	cout << "[Simulation] Email to professor "
		 << fullName
		 << " with message: " << message << endl;
}