#ifndef LESSON_H
#define LESSON_H

#include <iostream>
#include <string>

using namespace std;

class Professor;

class Lesson {
	
	private:
	
		string lessonCode;	// Unique course code
		string description;	// Course description
		unsigned int semester;	// Teaching semester
		Professor* lessonProfessor;	// Assigned professor (non-owning)
		
		
	public:
	
		// Constructor with all attributes
		Lesson(string code, string desc, unsigned int sem, Professor* prof);

		// Copy constructor
		Lesson(const Lesson& other);
		
		// Copy assignment operator
		Lesson& operator=(const Lesson& other);

		// Destructor
		~Lesson();

		// Getters
		string getLessonCode() const;
		string getDescription() const;
		unsigned int getSemester() const;
		Professor* getLessonProfessor() const;

		// Setters
		void setLessonCode(string code);
		void setDescription(string desc);
		void setSemester(unsigned int sem);
		void setLessonProfessor(Professor* prof);

		// Print course details to the given output stream
		void print(ostream& out) const;
};

#endif