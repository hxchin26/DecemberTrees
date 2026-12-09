#include <iostream>
using namespace std;

struct Node{

    int value;
    Node *leftChild;
    Node *rightChild;
    int height;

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

void travel(Node *current, int h, int &finalHeight){

    if((current->leftChild)!= nullptr){
        h=h+1;
        cout<<"\nat travel( "<<current->value<<" ), height increased to "<<
        h<<" ,because "<<current-> value<<" has a left child\n";
        travel(current->leftChild, h, finalHeight);
    }

    if((current->leftChild)!=nullptr && (current->rightChild)!=nullptr){
        h = h-1;
        cout<<"\nsubtracting h by 1 before entering the rightChild of because "<<
        current -> value<<" had a leftChild and we increased h by 1 previously which is"<<
        " now irrelevant because we are done traveling the leftChild subtrees path of the "
        <<current-> value<<" node. And now we're interested in traveling the rightChild "
        <<"subtree path\n";
    }

    if((current->rightChild)!= nullptr){
        h = h + 1;
        cout<<"\nat travel( "<<current->value<<" ), height increased to "<<
        h<<" ,because "<<current-> value<<" has a right child\n";
        travel(current->rightChild, h, finalHeight);
    }

    if((current->leftChild)== nullptr && (current -> rightChild)==nullptr){
        if(h>finalHeight){
            finalHeight = h;
            cout<<"at leaf "<<current->value<<": ";
            cout<<"\nMax height is now updated to be: "<<h<<"\n";
        }
    }

}

void batchInsert(Node *&r, vector<int> allValues){
    for(int number: allValues){
        insert(r, number);
    }

}

void preorderTraversal(Node *cur){
    
    //cout<< cur -> value<<" ";
    travel(cur, 0, cur->height);
    cout<<"\n"<<cur->value<<"'s height is now "<<cur->height;

    if((cur->leftChild)!= nullptr){
        preorderTraversal(cur->leftChild);
    }
    if((cur->rightChild)!=nullptr){
        preorderTraversal(cur->rightChild);
    }

}

int main(){

    Node *root = new Node(5);
    vector<int> allValues = {3,4,8,6,9,12};
    batchInsert(root, allValues);

    printTree(root, 0);
    cout<<"\n";
    travel(root, 0, root->height);
    cout<<"height: "<<root-> height;

    travel(root->rightChild, 0, (root->rightChild)->height);
    cout<<"\nheight of 8: "<<((root->rightChild)->height);

    cout<<"\n";
    preorderTraversal(root);

    return 0;
}