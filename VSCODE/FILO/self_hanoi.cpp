#include <iostream>
#include <limits>
#include <vector>

long long counter = 0;

class Stack{
    private:
        std::vector<int> stack;
    public:
        Stack(){
            stack.push_back(0);
        }

        bool isEmpty(){
            if(stack[0] == 0){
                return true;
            }
            else{
                return false;
            }
        }
        bool isFull(){
            return stack[0] == std::numeric_limits<int>::max()
                || stack.size() >= stack.max_size();
        }
        int whatIsOnTop(){
            if(!isEmpty()) return stack[stack[0]]; else return -1;
        }
        int takeFromStack(){
            if(!isEmpty()){
                int element = stack.back();
                stack.pop_back();
                stack[0]--;
                return element;
            } else return -1;
        }
        bool toStack(int element){
            if(!isFull()){
                if(isEmpty()){
                    stack.push_back(element);
                    stack[0]++;
                    return true;
                }else{
                    if(whatIsOnTop() > element){
                        stack.push_back(element);
                        stack[0]++;
                        return true;
                    } else return false;
                }
            } else return false;
        }
};

void moveDisk(Stack *source, Stack *destination, char fromName, char toName){
    int disk = source->whatIsOnTop();
    if(destination->toStack(disk)){
        source->takeFromStack();
        std::cout << "Move disk " << disk << " from " << fromName << " to " << toName << '\n';
        counter++;
    }
}

void solveHanoi(int count, Stack *source, Stack *destination, Stack *auxiliary,
                char sourceName, char destinationName, char auxiliaryName){
    if(count == 0){
        return;
    }

    solveHanoi(count - 1, source, auxiliary, destination, sourceName, auxiliaryName, destinationName);
    moveDisk(source, destination, sourceName, destinationName);
    solveHanoi(count - 1, auxiliary, destination, source, auxiliaryName, destinationName, sourceName);
}

int main() {
    Stack *stackA = new Stack();
    Stack *stackB = new Stack();
    Stack *stackC = new Stack();

    int diskCount;
    std::cout << "Enter the number of disks: ";
    if(!(std::cin >> diskCount) || diskCount <= 0){
        std::cerr << "Please enter a positive whole number that fits in an int.\n";
        delete stackA;
        delete stackB;
        delete stackC;
        return 1;
    }

    for(int disk = diskCount; disk >= 1; disk--){
        stackA->toStack(disk);
    }

    solveHanoi(diskCount, stackA, stackC, stackB, 'A', 'C', 'B');

    std::cout << "Total moves: " << counter << '\n';

    delete stackA;
    delete stackB;
    delete stackC;

    return 0;
}