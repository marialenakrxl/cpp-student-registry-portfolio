# C++ Student Registry System

An object-oriented student registry application developed in C++, featuring an interactive ncurses terminal interface, CSV-based data persistence, dynamic memory management and automated regression tests.

Originally developed as an individual university coursework project for Application Development in a Linux Environment. The project was subsequently enhanced with AI-assisted maintenance, improved exception safety, automated tests and English documentation.

## Key Features

- Create, search, update and delete students, professors and courses.
- Manage student-course enrollments and professor-course assignments.
- Save and restore registry data using CSV files.
- Navigate interactive menus using keyboard controls.
- View registry statistics.
- Simulate email notifications to students and professors.

## Technical Highlights

- Object-oriented programming: encapsulation, inheritance and polymorphism.
- Dynamic memory management and the Rule of Three.
- Deep copying and copy-and-swap assignment.
- RAII and smart pointers for exception-safe object creation.
- CSV validation and non-destructive loading when an import fails.
- Referential integrity and relationship cleanup.
- Automated regression testing.

## Tech Stack

- C++17
- C++ Standard Library
- ncurses
- Linux/WSL
- GNU Make
- Git

## Architecture

| Class | Responsibility |
|---|---|
| Member | Abstract base class for university members |
| Student | Student records and course enrollments |
| Professor | Professor records and teaching assignments |
| Lesson | Course records and assigned professor |
| Foithtologio | Registry operations, object ownership and CSV persistence |
| NcursesUI | Interactive terminal interface and user input |

## Build and Run

Install the required dependencies on Ubuntu or WSL:

```bash
sudo apt install build-essential libncurses-dev
```

Compile and launch the application:

```bash
make
./build/student-registry
```

## Demo Data

The repository includes synthetic CSV records for demonstration purposes.

```bash
mkdir -p build/demo
cp examples/*.csv build/demo/
(cd build/demo && ../student-registry)
```

Select **Save / Load CSV → Load Data from CSV** in the application menu.

## Automated Testing

Run the regression tests:

```bash
make test
```

The test suite covers ten groups of behavior:

- Student semester operations
- Student deep copying
- Professor deep copying
- Registry creation and relationships
- Duplicate ID validation
- Student record updates
- CSV save/load round trip
- Data preservation after failed CSV imports
- Professor deletion
- Course deletion and relationship cleanup

All ten test groups passed during development, including a run with AddressSanitizer and UndefinedBehaviorSanitizer enabled.

## Screenshots

### Main Menu

![Main Menu](screenshots/main-menu.png)

### Student Management

![Student Records](screenshots/students.png)

### Course Management

![Course Records](screenshots/courses.png)

### Registry Statistics

![Registry Statistics](screenshots/statistics.png)

## Limitations

This is an educational application using semicolon-delimited CSV files rather than a database. General CSV quoting and embedded newlines are not supported. Email notifications are simulated; no actual emails are sent.