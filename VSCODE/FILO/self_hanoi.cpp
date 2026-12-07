#include <iostream>
#include <limits>
#include <vector>

// Counts all disk moves made while solving the puzzle.
long long counter = 0;

// Stores the disks in one Tower of Hanoi peg.
class Stack{
    private:
        // Index zero stores the number of disks; the remaining elements are the disks.
        std::vector<int> stack;
    public:
        // Start with an empty stack. The first element reserves space for the disk count.
        Stack(){
            stack.push_back(0);
        }

        // A peg is empty when its disk count is zero.
        bool isEmpty(){
            if(stack[0] == 0){
                return true;
            }
            else{
                return false;
            }
        }
        // Prevent integer overflow and protect against exceeding vector capacity limits.
        bool isFull(){
            return stack[0] == std::numeric_limits<int>::max()
                || stack.size() >= stack.max_size();
        }
        // Return the top disk, or -1 when the peg is empty.
        int whatIsOnTop(){
            if(!isEmpty()) return stack[stack[0]]; else return -1;
        }
        // Remove and return the top disk.
        int takeFromStack(){
            if(!isEmpty()){
                int element = stack.back();
                stack.pop_back();
                stack[0]--;
                return element;
            } else return -1;
        }
        // Add a disk only if the peg has room and the disk is smaller than the top disk.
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

// Move the top disk between two pegs when that move is valid.
void moveDisk(Stack *source, Stack *destination, char fromName, char toName){
    int disk = source->whatIsOnTop();
    if(destination->toStack(disk)){
        source->takeFromStack();
        std::cout << "Move disk " << disk << " from " << fromName << " to " << toName << '\n';
        counter++;
    }
}

// Recursively solve the puzzle by moving count disks from source to destination.
void solveHanoi(int count, Stack *source, Stack *destination, Stack *auxiliary,
                char sourceName, char destinationName, char auxiliaryName){
    if(count == 0){
        return;
    }

    // Move all disks except the largest to the auxiliary peg.
    solveHanoi(count - 1, source, auxiliary, destination, sourceName, auxiliaryName, destinationName);
    // Move the largest disk to the destination peg.
    moveDisk(source, destination, sourceName, destinationName);
    // Move the remaining disks from the auxiliary peg to the destination peg.
    solveHanoi(count - 1, auxiliary, destination, source, auxiliaryName, destinationName, sourceName);
}

int main() {
    // Create three peg objects: source A, auxiliary B, and destination C.
    Stack *stackA = new Stack();
    Stack *stackB = new Stack();
    Stack *stackC = new Stack();

    int diskCount;
    std::cout << "Enter the number of disks: ";
    // Reject missing input, non-numeric input, and non-positive disk counts.
    if(!(std::cin >> diskCount) || diskCount <= 0){
        std::cerr << "Please enter a positive whole number that fits in an int.\n";
        delete stackA;
        delete stackB;
        delete stackC;
        return 1;
    }

    // Place the largest disk first and smaller disks on top.
    for(int disk = diskCount; disk >= 1; disk--){
        stackA->toStack(disk);
    }

    // Solve the puzzle and then report the exact number of moves.
    solveHanoi(diskCount, stackA, stackC, stackB, 'A', 'C', 'B');

    std::cout << "Total moves: " << counter << '\n';

    delete stackA;
    delete stackB;
    delete stackC;

    return 0;
}