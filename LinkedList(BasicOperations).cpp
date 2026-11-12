#include <iostream>
using namespace std;
class Node{
    public:
    int data;
    Node*next = NULL;

    //constructor--->>
    Node(int data){
        this->data = data;
        this->next = NULL;
    }
};
    void insertAtHead(int data,Node*&head,Node*&tail){
        if(head==NULL){
            Node*newNode = new Node(data);
            head = newNode;
            tail = newNode;
        }else{
            Node*newNode = new Node(data);
            newNode->next=head;
            head = newNode;

        }
        // return head;
    }
    void insertAtTail(int data,Node*&head,Node*&tail){
    if(head==NULL && tail==NULL){
        Node*newNode = new Node(data);
        head = newNode;
        tail = newNode;

    }else{
        Node*newNode = new Node(data);
        tail->next=newNode;
        tail=newNode;
        }

    }

void printlinkedlist(Node*head){
    Node*temp = head;
    while(temp!=NULL){
        cout<<temp->data<<"->";
        temp=temp->next;
    }
    cout<<"Null\n";
}
bool searchinLL(Node*head,int target){
    Node*temp= head;
    while(temp!=NULL){
        if(temp->data == target){
            cout<<"element found!!";
            return true;
        }else{
            temp = temp->next;
        }
    }
    return false;
}
int getlength(Node*head){
    int count = 0;
    Node*temp =head;
    while(temp!=NULL){
        count++;
        temp = temp->next;
    }
    return count;
}
void insertionatanypos(Node*&head,Node*&tail,int data,int length,int position){
    if(position<1 || position>length+1) return;
    if(position == 1){
        insertAtHead(data,head,tail);
        return;
    }
    else if(position==length+1){
        insertAtTail(data,head,tail);
        return;
    }else{
        Node*temp = head;
        Node*newNode = new Node(data);
     for(int i=0;i<position-2;i++){
            temp = temp->next;
        }
        newNode->next=temp->next;
        temp->next = newNode;
    }
}
void deleteAtAnyPos(Node*&head,Node*&tail,int length,int position){
    if(position<1 || position>length || head==nullptr && tail == nullptr) return;
    Node*temp = head;

    if(head==tail){
        head = nullptr;
        tail = nullptr;
        delete temp;
        return;
    }
        if(position == 1){
        head = temp->next;
        temp->next= nullptr;
        delete temp;
        return;
    }
        
     for(int i=0;i<position-2;i++){
            temp = temp->next;
        }
        Node*prev = temp;
        Node*curr = prev->next;
        Node*Forw = curr->next;

        prev->next = Forw;
        if (curr == tail) {
            tail = prev;
        }
        curr->next = nullptr;
        delete curr;
    
}

int main() {
    Node*tail=NULL;
    Node*head = NULL;
    insertAtHead(10,head,tail);
    insertAtHead(20,head,tail);
    insertAtHead(30,head,tail);
    insertAtHead(40,head,tail);
    insertAtHead(50,head,tail);
    insertAtHead(60,head,tail);
    insertAtTail(-10,head,tail);
    insertAtTail(-20,head,tail);
    // printlinkedlist(head);
    // int target = 20;
    
    // searchinLL(head,20);
    int length = getlength(head);
    insertionatanypos(head,tail,33,length,4);
    printlinkedlist(head);
    length = getlength(head);

    deleteAtAnyPos(head,tail,length,4);
    printlinkedlist(head);


    



    return 0;
}
