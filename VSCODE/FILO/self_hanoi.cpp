#include <iostream>
#include <vector>

class Stack{
    private:
        std::vector<int> stack;
    public:
        Stack(){
            stack.resize(11, 0);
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
            if(stack[0] == 10){
                return true;
            }
            else{
                return false;
            }
        }
        int whatIsOnTop(){
            if(!isEmpty()) return stack[stack[0]]; else return -1;
        }
        int takeFromStack(){
            if(!isEmpty()){
                stack[0]--;
                return stack[stack[0]+1];
            } else return -1;
        }
        bool toStack(int element){
            if(!isFull()){
                if(isEmpty()){
                    stack[0]++;
                    stack[stack[0]] = element;
                    return true;
                }else{
                    if(whatIsOnTop() > element){
                        stack[0]++;
                        stack[stack[0]] = element;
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
        std::cout << "Move disk " << disk << " from " << fromName
                  << " to " << toName << '\n';
    }
}

void solveHanoi(int count, Stack *source, Stack *destination, Stack *auxiliary,
                char sourceName, char destinationName, char auxiliaryName){
    if(count == 0){
        return;
    }

    solveHanoi(count - 1, source, auxiliary, destination,
               sourceName, auxiliaryName, destinationName);
    moveDisk(source, destination, sourceName, destinationName);
    solveHanoi(count - 1, auxiliary, destination, source,
               auxiliaryName, destinationName, sourceName);
}

int main() {
    Stack *stackA = new Stack();
    Stack *stackB = new Stack();
    Stack *stackC = new Stack();

    int diskCount;
    std::cout << "Enter the number of disks: ";
    if(!(std::cin >> diskCount) || diskCount <= 0 || diskCount > 10){
        std::cerr << "Please enter a whole number between 1 and 10.\n";
        delete stackA;
        delete stackB;
        delete stackC;
        return 1;
    }

    for(int disk = diskCount; disk >= 1; disk--){
        stackA->toStack(disk);
    }

    solveHanoi(diskCount, stackA, stackC, stackB, 'A', 'C', 'B');

    delete stackA;
    delete stackB;
    delete stackC;

    return 0;
}