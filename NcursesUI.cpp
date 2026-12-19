#include "NcursesUI.h"

#include <ncursesw/ncurses.h>
#include <locale.h>

#include <sstream>
#include <stdexcept>
#include <exception>
#include <memory>

using namespace std;

NcursesUI::NcursesUI(Foithtologio& app) : app(app) {

} 

void NcursesUI::init() {
    setlocale(LC_ALL, "");

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void NcursesUI::shutdown() {
    endwin();
}

void NcursesUI::run() {
  init();
  mainMenu();
  shutdown();
}

int NcursesUI::showMenu(const string& title, const vector<string>& options) {
  int choice = 0;
  int ch;

  while (true) {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    box(stdscr, 0, 0);

    mvprintw(2, 4, "%s", title.c_str());

    for (int i = 0; i < (int)options.size(); i++) {
      if (i == choice) {
        attron(A_REVERSE);
        mvprintw(5 + i, 6, "%s", options[i].c_str());
        attroff(A_REVERSE);
      } else {
        mvprintw(5 + i, 6, "%s", options[i].c_str());
      }
    }

    mvprintw(height - 2, 3, "Use arrow keys to navigate, Enter to confirm");

    refresh();
    ch = getch();

    if (ch == KEY_UP) {
      choice--;

      if (choice < 0) {
        choice = options.size() - 1;
      }

    } else if (ch == KEY_DOWN) {
      choice++;

      if (choice >= (int)options.size()) {
        choice = 0;
      }

    } else if (ch == 10) {
      return choice;
    }
  }
}

// Menu views

void NcursesUI::mainMenu() {
  bool running = true;

  while (running) {
    
    vector<string> options = {
      "Manage Students",
      "Manage Professors",
      "Manage Courses",
      "Save / Load CSV",
      "Help",
      "Application Information",
      "Exit"
    };

    int choice = showMenu("Student Registry", options);

    switch (choice) {
      case 0:
        studentMenu();
        break;
      case 1:
        professorMenu();
        break;
      case 2:
        lessonMenu();
        break;
      case 3:
        csvMenu();
        break;
      case 4:
        showHelp();
        break;
      case 5:
        showInfo();
        break;
      case 6:
        if (confirm("Are you sure you want to exit the application?")) {
          running = false;
        }
        break;
    }
  }
}

void NcursesUI::studentMenu() {

  bool returnBack = false;

  while (!returnBack) {
    vector<string> options = {
      "Add Student",
      "Find Student",
      "Update Student",
      "Delete Student",
      "Enroll Student in Course",
      "Remove Student from Course",
      "Simulate Email to Students",
      "List All Students",
      "Back to Main Menu"
    };

    int choice = showMenu("Manage Students", options);

    switch (choice) {
      case 0:
        addStudent();
        break;
      case 1:
        findStudent();
        break;
      case 2:
        updateStudent();
        break;
      case 3:
        deleteStudent();
        break;
      case 4:
        addLessonToStudent();
        break;
      case 5:
        removeLessonFromStudent();
        break;
      case 6:
        sendEmailToStudents();
        break;
      case 7:
        printAllStudents();
        break;
      case 8:
        returnBack = true;
        break;
    }
  }
}

void NcursesUI::professorMenu() {

  bool returnBack = false;

  while (!returnBack) {
    vector<string> options = {
      "Add Professor",
      "Find Professor",
      "Update Professor",
      "Delete Professor",
      "Simulate Email to Professors",
      "List All Professors",
      "Back to Main Menu"
    };

    int choice = showMenu("Manage Professors", options);

    switch (choice) {
      case 0:
        addProfessor();
        break;
      case 1:
        findProfessor();
        break;
      case 2:
        updateProfessor();
        break;
      case 3:
        deleteProfessor();
        break;
      case 4:
        sendEmailToProfessors();
        break;
      case 5:
        printAllProfessors();
        break;
      case 6:
        returnBack = true;
        break;
    }
  }
}

void NcursesUI::lessonMenu() {

  bool returnBack = false;

  while (!returnBack) {
    vector<string> options = {
      "Add Course",
      "Find Course",
      "Update Course",
      "Delete Course",
      "List All Courses",
      "Back to Main Menu"
    };

    int choice = showMenu("Manage Courses", options);

    switch (choice) {
      case 0:
        addLesson();
        break;
      case 1:
        findLesson();
        break;
      case 2:
        updateLesson();
        break;
      case 3:
        deleteLesson();
        break;
      case 4:
        printAllLessons();
        break;
      case 5:
        returnBack = true;
        break;
    }
  }
}

void NcursesUI::csvMenu() {

  bool returnBack = false;

  while (!returnBack) {
    vector<string> options = {
      "Save Data to CSV",
      "Load Data from CSV",
      "Back to Main Menu"
    };

    int choice = showMenu("Save / Load CSV", options);

    switch (choice) {
      case 0:
        saveToCSV();
        break;
      case 1:
        loadFromCSV();
        break;
      case 2:
        returnBack = true;
        break;
    }
  }
}

// Input helpers

string NcursesUI::inputString(const string& label) {
  clear();

  box(stdscr, 0, 0);

  mvprintw(2, 4, "%s", label.c_str());
  mvprintw(4, 4, "> ");

  echo();
  curs_set(1);

  char buffer[256];
  getnstr(buffer, 255);

  noecho();
  curs_set(0);

  return string(buffer);
}

unsigned int NcursesUI::inputUnsignedInt(const string& label) {
  while (true) {
    string input = inputString(label);

    try {
      int value = stoi(input);

      if (value <= 0) {
        throw invalid_argument("The value must be a positive integer.");
      } else {
        return (unsigned int)value;
      }

    } catch (const exception&) {
      showMessage("Please enter a valid number.");
    }
  }
}

char NcursesUI::inputGender(const string& label) {
  string value = inputString(label + " (M/F)");

  if (value.empty()) {
    return '-';
  }
  return value[0];
}

// Student operations

void NcursesUI::addStudent() {

  try {
    string am = inputString("Enter student ID:");
    string fullname = inputString("Enter student full name:");
    char gender = inputGender("Enter student gender:");
    unsigned int semester = inputUnsignedInt("Enter student semester:");

    auto student = std::make_unique<Student>(
    am.c_str(), fullname, gender, semester);

    app.addStudent(student.get());
    student.release();

    showMessage("Student added successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::findStudent() {

  try {
    string am = inputString("Enter student ID to search:");

    Student* student = app.findStudent(am.c_str());

    if (student == nullptr) {
      showMessage("Student not found.");
      return;
    }

    stringstream ss;
    student->print(ss);

    showText("Student Information", ss.str());

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::updateStudent() {

  try {
    string am = inputString("Enter student ID to update:");

    Student* student = app.findStudent(am.c_str());

    if (student == nullptr) {
      showMessage("Student not found.");
      return;
    }

    string fullname = inputString("Enter new student full name:");
    char gender = inputGender("Enter new student gender:");
    unsigned int semester = inputUnsignedInt("Enter new student semester:");

    app.updateStudent(am.c_str(), fullname, gender, semester);

    showMessage("Student updated successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::deleteStudent() {

  try {
    string am = inputString("Enter student ID to delete:");

    if (!confirm("Are you sure you want to delete student with ID " + am + "?")) {
      showMessage("Deletion cancelled.");
      return;
    }

    app.deleteStudent(am.c_str());
    showMessage("Student deleted successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::addLessonToStudent() {

  try {
    string am = inputString("Enter student ID:");

    Student* student = app.findStudent(am.c_str());

    if (student == nullptr) {
      showMessage("Student not found.");
      return;
    }

    string lessonCode = inputString("Enter course code:");

    Lesson* lesson = app.findLesson(lessonCode);

    if (lesson == nullptr) {
      showMessage("Course not found.");
      return;
    }

    student->addLesson(lesson);

    showMessage("Course added successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::removeLessonFromStudent() {

  try {
    string am = inputString("Enter student ID:");

    Student* student = app.findStudent(am.c_str());

    if (student == nullptr) {
      showMessage("Student not found.");
      return;
    }

    string lessonCode = inputString("Enter course code:");

    Lesson* lesson = app.findLesson(lessonCode);

    if (lesson == nullptr) {
      showMessage("Course not found.");
      return;
    }

    student->removeLesson(lesson);

    showMessage("Course removed successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::sendEmailToStudents() {
  
  try {
    string message = inputString("Enter a message to simulate for all students:");

    app.sendEmailToStudents(message);

    showMessage("Email simulation for all students completed!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::printAllStudents() {
  
  try {
    stringstream ss;
    app.printAllStudents(ss);
    showText("All Students", ss.str());

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

// Professor operations

void NcursesUI::addProfessor() {

  try {
    string code = inputString("Enter professor code:");
    string fullname = inputString("Enter professor full name:");
    char gender = inputGender("Enter professor gender:");
    string speciality = inputString("Enter professor specialty:");

    auto professor = std::make_unique<Professor>(
    code.c_str(), fullname, gender, speciality);

    app.addProfessor(professor.get());
    professor.release();

    showMessage("Professor added successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::findProfessor() {

  try {
    string code = inputString("Enter professor code to search:");

    Professor* professor = app.findProfessor(code.c_str());

    if (professor == nullptr) {
      showMessage("Professor not found.");
      return;
    }

    stringstream ss;
    professor->print(ss);

    showText("Professor Information", ss.str());

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::updateProfessor() {

  try {
    string code = inputString("Enter professor code to update:");

    Professor* professor = app.findProfessor(code.c_str());

    if (professor == nullptr) {
      showMessage("Professor not found.");
      return;
    }

    string fullname = inputString("Enter new professor full name:");
    char gender = inputGender("Enter new professor gender:");
    string speciality = inputString("Enter new professor specialty:");

    app.updateProfessor(code.c_str(), fullname, gender, speciality);

    showMessage("Professor updated successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::deleteProfessor() {

  try {
    string code = inputString("Enter professor code to delete:");

    if (!confirm("Are you sure you want to delete professor with code " + code + "?")) {
      showMessage("Deletion cancelled.");
      return;
    }

    app.deleteProfessor(code.c_str());
    showMessage("Professor deleted successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::sendEmailToProfessors() {
  
  try {
    string message = inputString("Enter a message to simulate for all professors:");

    app.sendEmailToProfessors(message);

    showMessage("Email simulation for all professors completed!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::printAllProfessors() {
  
  try {
    stringstream ss;
    app.printAllProfessors(ss);
    showText("All Professors", ss.str());
    
  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

// Course operations

void NcursesUI::addLesson() {

  try {
    string lessonCode = inputString("Enter course code:");
    string description = inputString("Enter course description:");
    unsigned int semester = inputUnsignedInt("Enter course semester:");
    string professorCode = inputString("Enter assigned professor code:");

    Professor* professor = app.findProfessor(professorCode.c_str());

    if (professor == nullptr) {
      showMessage("Professor with code " + professorCode + " was not found.");
      return;
    }

    auto lesson = std::make_unique<Lesson>(
    lessonCode, description, semester, professor);

    app.addLesson(lesson.get());
    lesson.release();

    showMessage("Course added successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::findLesson() {

  try {
    string lessonCode = inputString("Enter course code:");

    Lesson* lesson = app.findLesson(lessonCode);

    if (lesson == nullptr) {
      showMessage("Course not found.");
      return;
    }

    stringstream ss;
    lesson->print(ss);

    showText("Course Information", ss.str());

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::updateLesson() {

  try {
    string lessonCode = inputString("Enter course code to update:");

    Lesson* lesson = app.findLesson(lessonCode);

    if (lesson == nullptr) {
      showMessage("Course not found.");
      return;
    }

    string description = inputString("Enter new course description:");
    unsigned int semester = inputUnsignedInt("Enter new course semester:");
    string professorCode = inputString("Enter new assigned professor code:");

    Professor* professor = app.findProfessor(professorCode.c_str());

    if (professor == nullptr) {
      showMessage("Professor with code " + professorCode + " was not found.");
      return;
    }

    app.updateLesson(lessonCode, description, semester, professor);

    showMessage("Course updated successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::deleteLesson() {

  try {
    string lessonCode = inputString("Enter course code to delete:");

    Lesson* lesson = app.findLesson(lessonCode);

    if (lesson == nullptr) {
      showMessage("Course not found.");
      return;
    }

    if (!confirm("Are you sure you want to delete course with code " + lessonCode + "?")) {
      showMessage("Deletion cancelled.");
      return;
    }

    app.deleteLesson(lessonCode);
    showMessage("Course deleted successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::printAllLessons() {
  
  try {
    stringstream ss;
    app.printAllLessons(ss);
    showText("All Courses", ss.str());

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

// CSV operations

void NcursesUI::saveToCSV() {

  try {
    app.saveToCSV();
    showMessage("Data saved to CSV files successfully!");
  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

void NcursesUI::loadFromCSV() {

  try {
    
    if (!confirm("Loading valid CSV data will replace all current records. Continue?")) {
      showMessage("Loading cancelled.");
      return;
    }

    app.loadFromCSV();
    showMessage("Data loaded from CSV files successfully!");

  } catch (const exception& e) {
    showMessage(string("Error: ") + e.what());
  }
}

// Help and application information

void NcursesUI::showHelp() {

  stringstream ss;

  ss << "Help" << endl;
  ss << endl;
  ss << "Recommended Workflow" << endl;
  ss << endl;
  ss << "1. Add a professor" << endl;
  ss << endl;
  ss << "2. Add a course and assign its professor" << endl;
  ss << endl;
  ss << "3. Add students" << endl;
  ss << endl;
  ss << "4. Search, update or delete records" << endl;
  ss << endl;
  ss << "--------------------------------------------------" << endl;
  ss << endl;
  ss << "Important" << endl;
  ss << endl;
  ss << "Add a professor before creating a new course." << endl;
  ss << endl;
  ss << "A confirmation prompt appears before deletion." << endl;
  ss << endl;
  ss << "CSV files are read and written in the current working directory." << endl;
  ss << endl;

  showText("Help", ss.str());
}

void NcursesUI::showInfo() {

  stringstream ss;

  ss << "Application Information" << endl;
  ss << endl;
  ss << "Student Registry v1.0" << endl;
  ss << "Runtime environment: Linux terminal" << endl;
  ss << "Library: ncurses" << endl;
  ss << endl;
  ss << "Developed as coursework for Application Development in a Linux Environment." << endl;
  ss << endl;
  ss << "Main Features:" << endl;
  ss << "- Create and manage student, professor and course records" << endl;
  ss << "- Search and update records" << endl;
  ss << "- Save and load records using CSV files" << endl;
  ss << "- Simulated email notifications (no email is sent)" << endl;
  ss << endl;
  ss << "Registry Statistics" << endl;
  ss << endl;
  ss << "Total students: " << app.getStudentCount() << endl;
  ss << "Total professors: " << app.getProfessorCount() << endl;
  ss << "Total courses: " << app.getLessonCount() << endl;

  showText("Application Information", ss.str());
}

// Email simulation and message display

void NcursesUI::showMessage(const string& message) {
  clear();

  int height, width;
  getmaxyx(stdscr, height, width);

  box(stdscr, 0, 0);

  mvprintw(height / 2, 4, "%s", message.c_str());
  mvprintw(height - 2, 3, "Press any key to continue...");

  refresh();
  getch();
}

void NcursesUI::showText(const string& title, const string& text) {
  clear();

  int height, width;
  getmaxyx(stdscr, height, width);

  box(stdscr, 0, 0);

  mvprintw(2, 4, "%s", title.c_str());

  stringstream ss(text);
  string line;

  int row = 5;

  while (getline(ss, line) && row < height - 2) {
    mvprintw(row, 4, "%s", line.c_str());
    row++;
  }

  mvprintw(height - 2, 3, "Press any key to continue...");

  refresh();
  getch();
}

bool NcursesUI::confirm(const string& message) {

  vector<string> options = {
    "Yes",
    "No"
  };

  int choice = showMenu(message, options);

  return choice == 0;
}