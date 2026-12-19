#ifndef FOITHTOLOGIO_H
#define FOITHTOLOGIO_H

#include <iostream>
#include <vector>
#include <string>

#include "Member.h"
#include "Student.h"
#include "Professor.h"
#include "Lesson.h"

using namespace std;

class Foithtologio {
	
	private:
	
		vector<Member*> members;	// Non-owning combined index of students and professors
		vector<Student*> students;	// Student records (owned)
		vector<Professor*> professors;	// Professor records (owned)
		vector<Lesson*> lessons;	// Course records (owned)
		
	public:
	
		Foithtologio();	// Constructor
		~Foithtologio(); // Destructor

		Foithtologio(const Foithtologio&) = delete;
		Foithtologio& operator=(const Foithtologio&) = delete;
		
		// Insert records
		void addStudent(Student* student);
		void addProfessor(Professor* professor);
		void addLesson(Lesson* lesson);
		
		// Search
		Student* findStudent(const char* am) const;
		Professor* findProfessor(const char* code) const;
		Lesson* findLesson(string lessonCode) const;
		
		// Update records
		void updateStudent(const char* am, string newFullName, char newGender, unsigned int newSemester);
		void updateProfessor(const char* code, string newFullName, char newGender, string newSpecialty);
		void updateLesson(string lessonCode, string newDescription, unsigned int newSemester, Professor* newProfessor);
		
		// Delete records
		void deleteStudent(const char* am);
		void deleteProfessor(const char* code);
		void deleteLesson(string lessonCode);

		// Statistics
		int getStudentCount() const;
		int getProfessorCount() const;
		int getLessonCount() const;
		
		// Email
		void sendEmailToStudents(string message) const;
		void sendEmailToProfessors(string message) const;
		
		// Display records
		void printAllMembers(ostream& out) const;
		void printAllStudents(ostream& out) const;
		void printAllProfessors(ostream& out) const;
		void printAllLessons(ostream& out) const;
		
		// CSV
		void saveToCSV() const;
		void loadFromCSV();
};

#endif