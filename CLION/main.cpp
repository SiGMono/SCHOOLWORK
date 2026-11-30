#include <iostream>
#include <string>
#include <vector>

class Student {
    private:
        std::string name;
        int age;
    public:
        Student(std::string name, int age) {
            this->name = name;
            this->age = age;
        }
        std::string display() {
            return "Name: " + name + "\nAge: " + std::to_string(age);
        }
};

class Queue {
private:
    std::vector<Student*> students;
public:
    bool addStudent(Student *student) {
        students.push_back(student);
        return true;
    };
    Student* getStudent() {
        return students.front();
    };
};

int main() {
    short decision;
    do {
        Queue students;

        std::cout << "1 - Add Student" <<std::endl;
        std::cout << "2 - Get Student" <<std::endl;
        std::cout << "0 - EXIT" <<std::endl;
        std::cin >> decision;

        if (decision == 1) {
            std::string name;
            std::cout<<"Enter name: ";
            std::cin>>name;

            int age = 0;
            std::cout<<"Enter age: ";
            std::cin>>age;

            students.addStudent(new Student(name,age));
        }else if (decision == 2) {
            std::cout << students.getStudent();
        }
    }while (decision != 0);
}