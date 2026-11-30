#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Student {
private:
    std::string name;
    int age;

public:
    Student(std::string name, int age) : name(std::move(name)), age(age) {}

    std::string display() const {
        return "Name: " + name + "\nAge: " + std::to_string(age);
    }
};

class Queue {
private:
    std::vector<std::unique_ptr<Student>> students;

public:
    bool isEmpty() const {
        return students.empty();
    }

    bool addStudent(std::unique_ptr<Student> student) {
        students.push_back(std::move(student));
        return true;
    }

    const Student* frontStudent() const {
        if (students.empty()) {
            return nullptr;
        }
        return students.front().get();
    }

    bool popStudent() {
        if (students.empty()) {
            return false;
        }
        students.erase(students.begin());
        return true;
    }
};

int main() {
    Queue students;
    short decision = 0;

    do {
        std::cout << "1 - Add Student\n";
        std::cout << "2 - Get Student\n";
        std::cout << "0 - EXIT\n";
        if (!(std::cin >> decision)) {
            break;
        }

        if (decision == 1) {
            std::string name;
            std::cout << "Enter name: ";
            std::cin >> name;

            int age = 0;
            std::cout << "Enter age: ";
            std::cin >> age;

            students.addStudent(std::make_unique<Student>(name, age));
        } else if (decision == 2) {
            const Student* current = students.frontStudent();
            if (current == nullptr) {
                std::cout << "Queue is empty.\n";
            } else {
                std::cout << current->display() << '\n';
                students.popStudent();
            }
        }
    } while (decision != 0);

    return 0;
}