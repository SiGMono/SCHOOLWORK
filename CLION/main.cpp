#include <iostream>
#include <String>

class Student {
    private:
        std::string name;
        int age;
    public:
        Student(std::string name, int age) : name(name), age(age) {}
        std::string display() {
            return "Name: " + name + "\nAge: " + std::to_string(age);
        }
};

int main() {

}