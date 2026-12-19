#ifndef PROFESSOR_H
#define PROFESSOR_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

#include "Member.h"

using namespace std;

class Lesson;

class Professor : public Member {

	private:
	
		char* code; // Unique dynamically allocated C-string code
		string fullName;  // Professor full name
		char gender;  // 'M' = male, 'F' = female
		string specialty; // Professor specialty
		vector<Lesson*> teachingLessons;
		
	public:

		// Constructor with code and full name
		Professor(const char* pCode, string name);

		// Constructor with all attributes
		Professor(const char* pCode, string name, char gen, string spec);

		// Copy constructor for the dynamically allocated code
		Professor(const Professor& other);
		
		// Copy assignment operator
		Professor& operator=(const Professor& other);

		// Destructor to release dynamically allocated memory
		~Professor();

		// Getters
		const char* getCode() const;
		string getFullName() const override;
		char getGender() const override;
		string getSpecialty() const;
		const vector<Lesson*>& getTeachingLessons() const;
		string getMemberType() const;

		// Setters
		void setCode(const char* pCode);
		void setFullName(string name);
		void setGender(char g);
		void setSpecialty(string spec);
		
		void addTeachingLesson(Lesson* lesson);
		void removeLesson(Lesson* lesson);
		void printTeachingLessons(ostream& out) const;
		
		void sendEmail(string message) const override;
		void print(ostream& out) const override;
};

#endif