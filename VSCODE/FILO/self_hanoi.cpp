#include <iostream>

class Stack{
    private:
        int stack[11];
    public:
        Stack(){
            stack[0] = 0;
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
            if(!isEmpty()) return stack[0]; else return -1;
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

int main() {
    Stack *stackA = new Stack();
    Stack *stackB = new Stack();
    Stack *stackC = new Stack();

    

    return 0;
}