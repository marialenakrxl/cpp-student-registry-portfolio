// University coursework

#include "Professor.h"
#include "Lesson.h"

using namespace std;

// Constructor
Lesson::Lesson(string code, string desc, unsigned int sem, Professor* prof) {
	lessonCode = code;
	description = desc;
	semester = sem;
	lessonProfessor = prof;
}

// Copy constructor
Lesson::Lesson(const Lesson& other) {
	lessonCode = other.lessonCode;
	description = other.description;
	semester = other.semester;
	lessonProfessor = other.lessonProfessor;
}

// Copy assignment operator
Lesson& Lesson::operator=(const Lesson& other) {
	if (this != &other) {
		lessonCode = other.lessonCode;
		description = other.description;
		semester = other.semester;
		lessonProfessor = other.lessonProfessor;
	}
	
	return *this;
}

// Destructor
Lesson::~Lesson() {
	
}

// Getters
string Lesson::getLessonCode() const {
	return lessonCode;
}

string Lesson::getDescription() const {
	return description;
}

unsigned int Lesson::getSemester() const {
	return semester;
}

Professor* Lesson::getLessonProfessor() const {
	return lessonProfessor;
}

// Setters
void Lesson::setLessonCode(string code) {
	lessonCode = code;
}

void Lesson::setDescription(string desc) {
	description = desc;
}

void Lesson::setSemester(unsigned int sem) {
	semester = sem;
}

void Lesson::setLessonProfessor(Professor* prof) {
	lessonProfessor = prof;
}

void Lesson::print(ostream& out) const {
	out << "Course code: " << lessonCode
		<< ", Description: " << description
		<< ", Semester: " << semester;
		
		if (lessonProfessor != nullptr) {
			out << ", Assigned professor: " << lessonProfessor->getFullName();
		} else {
			out << ", Assigned professor: Not assigned";
		}
}