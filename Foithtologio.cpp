#include "Foithtologio.h"

#include <cstring>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <memory>
#include <limits>

using namespace std;

Foithtologio::Foithtologio() {
}

Foithtologio::~Foithtologio() {
	
	for (size_t i = 0; i < students.size(); i++) {
		delete students[i];
	}
	
	for (std::size_t i = 0; i < professors.size(); i++) {
		delete professors[i];
	}
	
	for (std::size_t i = 0; i < lessons.size(); i++) {
		delete lessons[i];
	}
	
	students.clear();
	professors.clear();
	lessons.clear();
	members.clear();
}

// Insert records
void Foithtologio::addStudent(Student* student) {
    if (student == nullptr) {
        throw invalid_argument("Student cannot be null.");
    }

    if (findStudent(student->getAM()) != nullptr) {
        throw runtime_error("Student ID already exists.");
    }

    students.push_back(student);

    try {
        members.push_back(student);
    } catch (...) {
        students.pop_back();
        throw;
    }
}

void Foithtologio::addProfessor(Professor* professor) {
    if (professor == nullptr) {
        throw invalid_argument("Professor cannot be null.");
    }

    if (findProfessor(professor->getCode()) != nullptr) {
        throw runtime_error("Professor code already exists.");
    }

    professors.push_back(professor);

    try {
        members.push_back(professor);
    } catch (...) {
        professors.pop_back();
        throw;
    }
}

void Foithtologio::addLesson(Lesson* lesson) {
    if (lesson == nullptr) {
        throw invalid_argument("Course cannot be null.");
    }

    if (findLesson(lesson->getLessonCode()) != nullptr) {
        throw runtime_error("Course code already exists.");
    }

		Professor* assignedProfessor = lesson->getLessonProfessor();

		if (assignedProfessor != nullptr &&
    	std::find(professors.begin(), professors.end(), assignedProfessor) == professors.end()) {
    	throw invalid_argument("Assigned professor is not registered.");
		}

    lessons.push_back(lesson);

    try {
        Professor* professor = lesson->getLessonProfessor();

        if (professor != nullptr) {
            professor->addTeachingLesson(lesson);
        }
    } catch (...) {
        lessons.pop_back();
        throw;
    }
}

// Search
Student* Foithtologio::findStudent(const char* am) const {

	if (am == nullptr) {
    return nullptr;
	}

	for (size_t i = 0; i < students.size(); i++) {
		if (strcmp(students[i]->getAM(), am) == 0) {
			return students[i];
		}
	}
	
	return nullptr;
}

Professor* Foithtologio::findProfessor(const char* code) const {

	if (code == nullptr) {
    return nullptr;
	}

	for (std::size_t i = 0; i < professors.size(); i++) {
		if (strcmp(professors[i]->getCode(), code) == 0) {
			return professors[i];
		}
	}
	
	return nullptr;
}

Lesson* Foithtologio::findLesson(string lessonCode) const {
	for (std::size_t i = 0; i < lessons.size(); i++) {
		if (lessons[i]->getLessonCode() == lessonCode) {
			return lessons[i];
		}
	}
	
	return nullptr;
}

// Update records
void Foithtologio::updateStudent(const char* am, string newFullName, char newGender, unsigned int newSemester) {
	Student* student = findStudent(am);
	
	if (student == nullptr) {
		throw invalid_argument("Student with that ID was not found.");
	}
	
	if (newSemester == 0) {
		throw invalid_argument("Semester must be greater than zero.");
	}
	
	student->setFullName(newFullName);
	student->setGender(newGender);
	student->setSemester(newSemester);
}

void Foithtologio::updateProfessor(const char* code, string newFullName, char newGender, string newSpecialty) {
	Professor* professor = findProfessor(code);
	
	if (professor == nullptr) {
		throw invalid_argument("Professor with that code was not found.");
	}
	
	professor->setFullName(newFullName);
	professor->setGender(newGender);
	professor->setSpecialty(newSpecialty);
}

void Foithtologio::updateLesson(string lessonCode, string newDescription, unsigned int newSemester, Professor* newProfessor) {
	Lesson* lesson = findLesson(lessonCode);
	
	if (lesson == nullptr) {
		throw invalid_argument("Course with that code was not found.");
	}
	
	if (newSemester == 0) {
		throw invalid_argument("Semester must be greater than zero.");
	}
	
	if (newProfessor == nullptr) {
		throw invalid_argument("Assigned professor cannot be null.");
	}

	if (std::find(professors.begin(), professors.end(), newProfessor) == professors.end()) {
    throw invalid_argument("Assigned professor is not registered.");
	}

	Professor* oldProfessor = lesson->getLessonProfessor();

	if (oldProfessor != newProfessor) {
    newProfessor->addTeachingLesson(lesson);

    try {
        lesson->setDescription(newDescription);
    } catch (...) {
        newProfessor->removeLesson(lesson);
        throw;
    }

    lesson->setSemester(newSemester);
    lesson->setLessonProfessor(newProfessor);

    if (oldProfessor != nullptr) {
        oldProfessor->removeLesson(lesson);
    }
	} else {
    lesson->setDescription(newDescription);
    lesson->setSemester(newSemester);
	}
}

// Delete records
void Foithtologio::deleteStudent(const char* am) {

	if (am == nullptr) {
    throw invalid_argument("Student ID cannot be null.");
	}
	
	for (std::size_t i = 0; i < students.size(); i++) {
		
		if (strcmp(students[i]->getAM(), am) == 0) {
			Student* target = students[i];
			
			students.erase(students.begin() + i);
			
			for (std::size_t j = 0; j < members.size(); j++) {
				
				if (members[j] == target) {
					members.erase(members.begin() + j);
					break;
				}
			}
			
			delete target;
			return;
		}
	}
	throw runtime_error("Student with that ID was not found.");
}

void Foithtologio::deleteProfessor(const char* code) {

	if (code == nullptr) {
    throw invalid_argument("Professor code cannot be null.");
	}
	
	for (std::size_t i = 0; i < professors.size(); i++) {
		
		if (strcmp(professors[i]->getCode(), code) == 0) {
			Professor* target = professors[i];

			for (std::size_t j = 0; j < lessons.size(); j++) {
				if (lessons[j]->getLessonProfessor() == target) {
					lessons[j]->setLessonProfessor(nullptr);
				}
			}
			
			professors.erase(professors.begin() + i);
			
			for (std::size_t j = 0; j < members.size(); j++) {
				
				if (members[j] == target) {
					members.erase(members.begin() + j);
					break;
				}
			}
			delete target;
			return;
		}
	}
	throw runtime_error("Professor with that code was not found.");
}

void Foithtologio::deleteLesson(string lessonCode) {
	
	for (std::size_t i = 0; i < lessons.size(); i++) {
		
		if (lessons[i]->getLessonCode() == lessonCode) {
			Lesson* target = lessons[i];

			for (std::size_t j = 0; j < students.size(); j++) {
				students[j]->removeLesson(target);
			}

			for (std::size_t j = 0; j < professors.size(); j++) {
				professors[j]->removeLesson(target);
			}

			lessons.erase(lessons.begin() + i);

			delete target;
			return;
		}
	}
	throw runtime_error("Course with that code was not found.");
}

// Statistics
int Foithtologio::getStudentCount() const {
	return students.size();
}

int Foithtologio::getProfessorCount() const {
	return professors.size();
}

int Foithtologio::getLessonCount() const {
	return lessons.size();
}
	

// Email
void Foithtologio::sendEmailToStudents(string message) const {
	for (std::size_t i = 0; i < students.size(); i++) {
		students[i]->sendEmail(message);
	}
}

void Foithtologio::sendEmailToProfessors(string message) const {
	for (std::size_t i = 0; i < professors.size(); i++) {
		professors[i]->sendEmail(message);
	}
}

// Display records
void Foithtologio::printAllMembers(ostream& out) const {
	out << " Department member directory " << endl;
	
	for (std::size_t i = 0; i < members.size(); i++) {
		out << "[" << members[i]->getMemberType() << "] ";
		members[i]->print(out);
		out << endl;
	}
}

void Foithtologio::printAllStudents(ostream& out) const {
	out << " Student directory " << endl;
	
	for (std::size_t i = 0; i < students.size(); i++) {
		students[i]->print(out);
		out << endl;
	}
}

void Foithtologio::printAllProfessors(ostream& out) const {
	out << " Professor directory " << endl;
	
	for (std::size_t i = 0; i < professors.size(); i++) {
		professors[i]->print(out);
		out << endl;
	}
}

void Foithtologio::printAllLessons(ostream& out) const {
	out << " Course directory " << endl;
	
	for (std::size_t i = 0; i < lessons.size(); i++) {
		lessons[i]->print(out);
		out << endl;
	}
}

// CSV
void Foithtologio::saveToCSV() const {
	ofstream studentFile("students.csv");
	ofstream professorFile("professors.csv");
	ofstream lessonFile("lessons.csv");
	ofstream studentLessonsFile("student_lessons.csv");
	ofstream professorLessonsFile("professor_lessons.csv");
	
	if (!studentFile.is_open() || !professorFile.is_open() ||
		!lessonFile.is_open() || !studentLessonsFile.is_open() ||
		!professorLessonsFile.is_open()) {
			throw runtime_error("Unable to open CSV files.");
	}
	
	// Save students
	for (std::size_t i = 0; i < students.size(); i++) {
		studentFile << students[i]->getAM() << ";"
					<< students[i]->getFullName() << ";"
					<< students[i]->getGender() << ";"
					<< students[i]->getSemester() << endl;
		
		vector<Lesson*> studentLessons = students[i]->getLessons();
		
		for (std::size_t j = 0; j < studentLessons.size(); j++) {
			studentLessonsFile << students[i]->getAM() << ";"
							   << studentLessons[j]->getLessonCode() << endl;
		}
	}
	
	// Save professors
	for (std::size_t i = 0; i < professors.size(); i++) {
		professorFile << professors[i]->getCode() << ";"
					<< professors[i]->getFullName() << ";"
					<< professors[i]->getGender() << ";"
					<< professors[i]->getSpecialty() << endl;
		
		vector<Lesson*> teachingLessons = professors[i]->getTeachingLessons();
		
		for (std::size_t j = 0; j < teachingLessons.size(); j++) {
			professorLessonsFile << professors[i]->getCode() << ";"
							   << teachingLessons[j]->getLessonCode() << endl;
		}
	}

	// Save courses
	for (std::size_t i = 0; i < lessons.size(); i++) {
		
		Professor* prof = lessons[i]->getLessonProfessor();
		
		lessonFile << lessons[i]->getLessonCode() << ";"
					<< lessons[i]->getDescription() << ";"
					<< lessons[i]->getSemester() << ";";
					
		if (prof != nullptr) {
			lessonFile << prof->getCode();
		} else {
			lessonFile << "NULL";
		}
		
		lessonFile << endl;
	}
	
	studentFile.close();
	professorFile.close();
	lessonFile.close();
	studentLessonsFile.close();
	professorLessonsFile.close();

	if (studentFile.fail() || professorFile.fail() ||
    lessonFile.fail() || studentLessonsFile.fail() ||
    professorLessonsFile.fail()) {
    throw runtime_error("Error while saving CSV files.");
	}
}

void Foithtologio::loadFromCSV() {
    ifstream studentFile("students.csv");
    ifstream professorFile("professors.csv");
    ifstream lessonFile("lessons.csv");
    ifstream studentLessonsFile("student_lessons.csv");

    if (!studentFile || !professorFile ||
        !lessonFile || !studentLessonsFile) {
        throw runtime_error("Unable to open CSV files.");
    }

    Foithtologio loaded;

    auto parseFields = [](string line, size_t expectedCount) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        vector<string> fields;
        stringstream ss(line);
        string field;

        while (getline(ss, field, ';')) {
            fields.push_back(field);
        }

        if (!line.empty() && line.back() == ';') {
            fields.push_back("");
        }

        if (fields.size() != expectedCount) {
            throw runtime_error("Invalid CSV field count.");
        }

        return fields;
    };

    auto parseSemester = [](const string& value) {
        if (value.empty() ||
            value.find_first_not_of("0123456789") != string::npos) {
            throw runtime_error("Invalid semester.");
        }

        unsigned long semester = stoul(value);

        if (semester == 0 ||
            semester > numeric_limits<unsigned int>::max()) {
            throw runtime_error("Semester out of range.");
        }

        return static_cast<unsigned int>(semester);
    };

    auto parseGender = [](const string& value) {
        if (value != "M" && value != "F" && value != "-") {
            throw runtime_error("Invalid gender.");
        }

        return value[0];
    };

    string line;

    // Load professors
    while (getline(professorFile, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }

        auto fields = parseFields(line, 4);

        if (fields[0].empty() || fields[1].empty()) {
            throw runtime_error("Missing professor code or name.");
        }

        auto professor = make_unique<Professor>(
            fields[0].c_str(),
            fields[1],
            parseGender(fields[2]),
            fields[3]
        );

        loaded.addProfessor(professor.get());
        professor.release();
    }

    // Load students
    while (getline(studentFile, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }

        auto fields = parseFields(line, 4);

        if (fields[0].empty() || fields[1].empty()) {
            throw runtime_error("Missing student ID or name.");
        }

        auto student = make_unique<Student>(
            fields[0].c_str(),
            fields[1],
            parseGender(fields[2]),
            parseSemester(fields[3])
        );

        loaded.addStudent(student.get());
        student.release();
    }

    // Load courses
    while (getline(lessonFile, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }

        auto fields = parseFields(line, 4);

        if (fields[0].empty() || fields[1].empty()) {
            throw runtime_error("Missing course code or description.");
        }

        Professor* professor = nullptr;

        if (fields[3] != "NULL") {
            professor = loaded.findProfessor(fields[3].c_str());

            if (professor == nullptr) {
                throw runtime_error("Unknown professor in course record.");
            }
        }

        auto lesson = make_unique<Lesson>(
            fields[0],
            fields[1],
            parseSemester(fields[2]),
            professor
        );

        loaded.addLesson(lesson.get());
        lesson.release();
    }

    // Load student-course relationships
    while (getline(studentLessonsFile, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }

        auto fields = parseFields(line, 2);

        Student* student = loaded.findStudent(fields[0].c_str());
        Lesson* lesson = loaded.findLesson(fields[1]);

        if (student == nullptr || lesson == nullptr) {
            throw runtime_error("Invalid student-course relationship.");
        }

        student->addLesson(lesson);
    }

    if (studentFile.bad() || professorFile.bad() ||
        lessonFile.bad() || studentLessonsFile.bad()) {
        throw runtime_error("Error while reading CSV files.");
    }

    // Replace current data only after successful validation
    students.swap(loaded.students);
    professors.swap(loaded.professors);
    lessons.swap(loaded.lessons);
    members.swap(loaded.members);
}