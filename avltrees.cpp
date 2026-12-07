#include <iostream>
using namespace std;

struct Node{

    int value;
    Node *leftChild;
    Node *rightChild;

    Node(int v){
        value =v;
        leftChild = nullptr;
        rightChild = nullptr;
    }

};

bool contains(Node *current , int v){
    if(current == nullptr){
        //cout<<"\nTree has not yet contained "<<v<< ".\n";
        return false;
    }
    if(v> (current -> value)){
        return contains(current ->rightChild, v);
    }else if (v< (current -> value)){
        return contains(current -> leftChild, v);
    }else{
        //cout<<"\nTree already contains value.\n";
        return true; 
    }
}

void insert(Node *current, int v){
    if(contains(current, v)){
        cout<<"\nInsertion failed. Tree already contains this value.\n";
    }else{
        if(v< (current -> value)){
            if(current->leftChild !=nullptr){
                insert(current->leftChild, v);
            }else{
                Node *newNode = new Node(v);
                current ->leftChild = newNode;
                //cout<<"Hence, "<<v<<" is added as new left child of "<<current-> value<<"\n";
            }
        }else if(v > (current -> value)){
            if(current ->rightChild != nullptr){
                insert(current ->rightChild, v);
            }else{
                Node *newNode = new Node (v);
                current ->rightChild = newNode;
                //cout<<"Hence, "<<v<<" is added as new right child of "<<current -> value<<"\n";
            }
        }
    }
}

void indent(int spaces){
    for(int i =0; i!= spaces; i++){
        cout<<"   ";
    }
}

void printTree(Node *current, int s){
    cout<<current -> value<<"\n"; 
    s = s + 1;

    if((current->leftChild)!= nullptr){
        indent(s);
        printTree(current ->leftChild, s);
    }
    if((current -> rightChild)!=nullptr){
        indent(s);
        printTree(current ->rightChild, s);
    }
}

int main(){

    Node *root = new Node(5);
    insert(root, 3);
    insert(root, 4);
    insert(root, 8);
    insert(root, 6);
    insert(root, 9);
    insert(root, 12);

    printTree(root, 0);

    return 0;
}