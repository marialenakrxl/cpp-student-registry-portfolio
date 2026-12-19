#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#include "Member.h"

using namespace std;

class Lesson;

class Student : public Member {

	private:

		char* AM; // Dynamically allocated C-string student ID
		string fullName;  // Student full name
		char gender;  // 'M' = male, 'F' = female
		unsigned int semester;	// Current semester
		vector<Lesson*> lessons; // Non-owning references to enrolled courses

	public:

		// Constructor with student ID and full name
		Student(const char* am, string name);

		// Constructor with all attributes
		Student(const char* am, string name, char gen, unsigned int sem);

		// Copy constructor for the dynamically allocated student ID
		Student(const Student& other);
		Student& operator=(const Student& other);

		// Destructor to release dynamically allocated memory
		~Student();

		// Getters
		const char* getAM() const;
		string getFullName() const override;
		char getGender() const override;
		unsigned int getSemester() const;
		const vector<Lesson*>& getLessons() const;
		string getMemberType() const;

		// Setters
		void setAM(const char* am);
		void setFullName(string name);
		void setGender(char g);
		void setSemester(unsigned int sem);
		
		void addLesson(Lesson* lesson);
		void removeLesson(Lesson* lesson);
		void printLessons(ostream& out) const;
		void sendEmail(string message) const override;

		// Print student details to the given output stream
		void print(ostream& out) const override;

		// Operators
		Student& operator++();	// Prefix increment: ++student
		Student operator++(int);	// Postfix increment: student++

		Student& operator+=(int value);	// Increase semester
		Student& operator-=(int value);	// Decrease semester

		Student& operator-();	// Toggle gender
		
};

#endif