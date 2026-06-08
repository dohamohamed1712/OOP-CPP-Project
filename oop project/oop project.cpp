#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <limits>
using namespace std;

// ======== Person =========
class Person {
protected:
    int id;
    string name;
public:
    Person(int id, string name) {
        this->id = id;
        this->name = name;
    }
    int getId() { return id; }
    string getName() { return name; }
};

// ======== Course =========
class Course {
    int id;
    string name;
    int credits;
public:
    Course(int id, string name, int credits) {
        this->id = id;
        this->name = name;
        this->credits = credits;
    }
    int getId() const { return id; }
    string getName() const { return name; }
    int getCredits() const { return credits; }
};

// ======== Student =========
class Student : public Person {
protected:
    string password;
    vector<Course> Courses;
public:
    Student(int id, string name, string password) : Person(id, name) {
        this->password = password;
    }
    string getPassword() { return password; }
    vector<Course>& getCourses() { return Courses; }
    void addCourse(const Course& course) {
        Courses.push_back(course);
    }
    void removeCourseById(int courseId) {
        for (auto t = Courses.begin(); t != Courses.end(); ++t) {
            if (t->getId() == courseId) {
                Courses.erase(t);
                cout << "Course removed successfully.\n";
                return;
            }
        }
        cout << "Course not found!\n";
    }
};

// ======== Interfaces =========
class IService {
public:
    virtual void execute(vector<Student>& students) = 0;
    virtual ~IService() = default;
};

class IAuthenticationService {
public:
    virtual Student* login(vector<Student>& students) = 0;
    virtual ~IAuthenticationService() = default;
};
class LoginService : public IAuthenticationService {
public:
    Student* login(vector<Student>& students) override {
        int enteredId;
        string enteredPass;
        cout << "===== Student Login =====\n";
        cout << "Enter your ID: ";
        while (!(cin >> enteredId) || enteredId <= 0) {
            cout << "Invalid ID. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore();
        cout << "Enter your Password: ";
        getline(cin, enteredPass);

        for (auto& student : students) {
            if (student.getId() == enteredId && student.getPassword() == enteredPass) {
                cout << "Login successful. Welcome, " << student.getName() << endl;
                return &student;
            }
        }

        cout << "Login failed. Exiting...\n";
        return nullptr;
    }
};

class AddStudentService : public IService {
public:
    void execute(vector<Student>& students) override {
        int id;
        string name, password;

        cout << "Enter Student ID: ";
        while (!(cin >> id) || id <= 0) {
            cout << "Invalid ID. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore();

        for (auto& s : students) {
            if (s.getId() == id) {
                cout << "Student with this ID already exists.\n";
                return;
            }
        }

        cout << "Enter Student Name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        cout << "Enter Password (min 4 characters): ";
        getline(cin, password);
        if (password.length() < 4) {
            cout << "Password too short.\n";
            return;
        }

        students.push_back(Student(id, name, password));
        cout << "Student added successfully.\n";
    }
};

class EnrollCourseService : public IService {
    const vector<Course>& allCourses;
public:
    EnrollCourseService(const vector<Course>& courses) : allCourses(courses) {}

    void execute(vector<Student>& students) override {
        int studentId;
        cout << "Enter Student ID to enroll in course: ";
        while (!(cin >> studentId) || studentId <= 0) {
            cout << "Invalid ID. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        Student* student = nullptr;
        for (auto& s : students) {
            if (s.getId() == studentId) {
                student = &s;
                break;
            }
        }

        if (!student) {
            cout << "Student not found!\n";
            return;
        }

        cout << "Available Courses:\n";
        for (const auto& c : allCourses) {
            cout << c.getId() << ". " << c.getName() << " (" << c.getCredits() << " credits)\n";
        }

        int courseId;
        cout << "Enter Course ID to enroll: ";
        while (!(cin >> courseId) || courseId <= 0) {
            cout << "Invalid Course ID. Try again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        const Course* selectedCourse = nullptr;
        for (const auto& c : allCourses) {
            if (c.getId() == courseId) {
                selectedCourse = &c;
                break;
            }
        }

        if (!selectedCourse) {
            cout << "Course not found.\n";
            return;
        }

        for (const auto& c : student->getCourses()) {
            if (c.getId() == selectedCourse->getId()) {
                cout << "Student already enrolled in this course.\n";
                return;
            }
        }

        student->addCourse(*selectedCourse);
        cout << "Course added successfully.\n";
    }
};

class RemoveCourseService : public IService {
public:
    void execute(vector<Student>& students) override {
        int studentId;
        cout << "Enter Student ID to remove course from: ";
        while (!(cin >> studentId) || studentId <= 0) {
            cout << "Invalid ID. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        Student* student = nullptr;
        for (auto& s : students) {
            if (s.getId() == studentId) {
                student = &s;
                break;
            }
        }

        if (student == nullptr) {
            cout << "Student not found!\n";
            return;
        }

        int courseId;
        cout << "Enter Course ID to remove: ";
        while (!(cin >> courseId) || courseId <= 0) {
            cout << "Invalid Course ID. Try again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        student->removeCourseById(courseId);
    }
};

class ShowInfoService : public IService {
public:
    void execute(vector<Student>& students) override {
        if (students.empty()) {
            cout << "No students found.\n";
            return;
        }

        for (auto& student : students) {
            cout << "------------------------\n";
            cout << "ID: " << student.getId() << "\n";
            cout << "Name: " << student.getName() << "\n";
            cout << "Courses:\n";

            vector<Course> courses = student.getCourses();
            if (courses.empty()) {
                cout << "  No courses enrolled.\n";
            }
            else {
                for (auto& course : courses) {
                    cout << "  - " << course.getName() << " (" << course.getCredits() << " credits)\n";
                }
            }
        }
    }
};

class DeleteStudentService : public IService {
public:
    void execute(vector<Student>& students) override {
        int studentId;
        string password;

        cout << "Enter Student ID to delete: ";
        while (!(cin >> studentId) || studentId <= 0) {
            cout << "Invalid ID. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore();

        cout << "Enter Password: ";
        getline(cin, password);
        if (password.empty()) {
            cout << "Password cannot be empty.\n";
            return;
        }

        for (auto t = students.begin(); t != students.end(); ++t) {
            if (t->getId() == studentId && t->getPassword() == password) {
                cout << "Are you sure you want to delete student \"" << t->getName() << "\"? (Y/N): ";
                char confirm;
                cin >> confirm;
                cin.ignore();

                if (confirm == 'Y' || confirm == 'y') {
                    students.erase(t);
                    cout << "Student and all enrollment data deleted successfully.\n";
                }
                else {
                    cout << "Deletion cancelled.\n";
                }
                return;
            }
        }
        cout << "Student not found or incorrect password!\n";
    }
};
int main() {
    int choice;
    vector<Student> students = {
        Student(1, "Doha", "1234"),
        Student(2, "Ali", "1111")
    };

    vector<Course> courses = {
        Course(1, "Math", 3),
        Course(2, "IT", 3),
        Course(3, "English", 2),
        Course(4, "Programming", 3)
    };
    
    IAuthenticationService* loginService = new LoginService();
    IService* addService = new AddStudentService();
    IService* showService = new ShowInfoService();
    IService* enrollService = new EnrollCourseService(courses);
    IService* removeService = new RemoveCourseService();
    IService* deleteService = new DeleteStudentService();

    Student* currentStudent = loginService->login(students);
    if (currentStudent == nullptr) {
        delete loginService;
        return 0;
    }

    while (true) {
        cout << "\n===== School Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Show Student Info\n";
        cout << "3. Enroll in Course\n";
        cout << "4. Remove Course\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        map<int, IService*> services = {
            {1, addService},
            {2, showService},
            {3, enrollService},
            {4, removeService},
            {5, deleteService}
        };

        if (choice == 6) {
            cout << "Exiting...\n";
            break;
        }

        if (services.count(choice)) {
            services[choice]->execute(students);
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    delete loginService;
    delete addService;
    delete showService;
    delete enrollService;
    delete removeService;
    delete deleteService;

    return 0;
}
