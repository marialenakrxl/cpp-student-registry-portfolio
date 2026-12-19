#ifndef NCURSESUI_H
#define NCURSESUI_H

#include <string>
#include <vector>

#include "Foithtologio.h"

using namespace std;

/*
  NcursesUI manages the terminal menus.
*/
class NcursesUI {

  private:
  
    Foithtologio& app;

    void init();  // Initialize ncurses
    void shutdown(); // Shut down ncurses

    int showMenu(const string& title, const vector<string>& options); // Display a menu and return the selection

    void mainMenu(); // Main application menu
    void studentMenu(); // Student menu
    void professorMenu(); // Professor menu
    void lessonMenu(); // Course menu
    void csvMenu(); // CSV import/export menu

    void addStudent(); // Add student
    void findStudent(); // Find student
    void updateStudent(); // Update student details
    void deleteStudent(); // Delete student
    void addLessonToStudent(); // Enroll student in a course
    void removeLessonFromStudent(); // Remove course from student
    void sendEmailToStudents(); // Simulate email to students
    void printAllStudents(); // List students

    void addProfessor(); // Add professor
    void findProfessor(); // Find professor
    void updateProfessor(); // Update professor details
    void deleteProfessor(); // Delete professor
    void sendEmailToProfessors(); // Simulate email to professors
    void printAllProfessors(); // List professors

    void addLesson(); // Add course
    void findLesson(); // Find course
    void updateLesson(); // Update course details
    void deleteLesson(); // Delete course
    void printAllLessons(); // List courses

    void saveToCSV(); // Save data to CSV
    void loadFromCSV(); // Load data from CSV

    void showHelp();  // Display help
    void showInfo();  // Display application information

    string inputString(const string& label); // Read text input
    unsigned int inputUnsignedInt(const string& label); // Read an unsigned integer
    char inputGender(const string& label); // Read gender (M/F)

    void showMessage(const string& message);  // Display a status or error message
    void showText(const string& title, const string& text); // Display text, such as a student list

    bool confirm(const string& message);  // Display a confirmation prompt and return the answer

  public:

    NcursesUI(Foithtologio& app);

    void run();
};

#endif