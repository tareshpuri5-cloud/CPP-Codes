#include<iostream>
#include<stack>
using namespace std;
~
int main(){
    stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);

    cout << "stack size: " << st.size() << endl;
    cout << "stack elements (top to bottom): ";
    while (!st.empty()) {
        cout << st.top() << ' ';
        st.pop();
    }
    cout << endl;


    return 0;

}

