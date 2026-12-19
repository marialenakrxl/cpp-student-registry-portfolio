// University coursework
// Member.h

#ifndef MEMBER_H
#define MEMBER_H

#include <iostream>
#include <string>

using namespace std;

// Abstract base class for university members
class Member {
	
	public:
	
		virtual ~Member() {}
		
		virtual string getFullName() const = 0;
		virtual char getGender() const = 0;
		
		virtual void print(ostream& out) const = 0;
		virtual void sendEmail(string message) const = 0;
		
		virtual string getMemberType() const = 0;	
};

#endif