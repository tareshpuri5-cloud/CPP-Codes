#include<iostream>
using namespace std;

class stack{
    public:
    int*arr;
    int size;
    int top;

    stack(int size){
        this->size = size;
        arr = new int[size];
        (*this).top = -1;
    }

    void push(int data){
        if(top == size-1){
            cout<<"stack overflow"<<endl;
            return;
        }
        else{
            top++;
            arr[top]=data;
        }
    }
    void remove(){
        if(top == -1){
            cout<<"stack underflow"<<endl;
            return;
        }else{
            top--;
        }
    }
    bool isEmpty(){
        if(top == -1){
            return true;
        }else{
            return false;
        }
    }
    int getTop(){
        if(top ==-1){
            cout<<"stack is empty"<<endl;
            return -1;
        }else{
            return arr[top];
        }
    }
    int getSize(){
        return top+1;
    }
    void print(){
        cout<<"top element is: "<<getTop()<<endl;
        cout<<"stack elements are: ";
        for (int i = 0; i <= top; i++) { // Only print active elements
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

int main(){
    stack s(7);
    s.push(10);
    s.push(20);
    s.push(30);
    s.print();

    s.isEmpty();
    s.getSize();
    s.getTop();
    s.remove();
    s.print();
    if(s.isEmpty()){
        cout<<"stack is empty"<<endl;
    }else{
        cout<<"stack is not empty"<<endl;   
    }


    return 0;
}