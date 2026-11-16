#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* left;
    Node* right;

    Node(int value){
        data = value;
        left = right = NULL;
    }
};

    Node* insert(Node* root, int value){
        if(root==NULL){
            return new Node(value);
        }
        if(value<root->data)
            root->left = insert(root->left, value);
        else if(value>root->data)
            root->right = insert(root->right, value);

        return root;
    }

    Node* balance(Node* root, int value){
        if(root==NULL)
            return NULL;

        int count=0;
        Node* temp = root;

        return root;
    }

    int countNodes(Node* root){
        if(root==NULL)
            return 0;
        
        return 1 + countNodes(root->left) + countNodes(root->right)
    }

    int height(Node* root){
        if(root==NULL)
            return 0;

        return 1 + max(height(root->left),height(root->right));
    }

    int balanceFactor(Node* root){
        if(root==NULL)
            return 0;

        return height(root->left) - height(root->right);
    }

    void storeInOrder(Node* root, int arr[],int& index){
        if(root==NULL){
            return;
        }
        
        storeInOrder(root->left, arr, index);

        arr[index] = root->data;
        index++;

        storeInOrder(root->right, arr, index);
    }

    Node* buildBalanced(int arr[], int start, int end){
        if(start>end)
            return NULL;

        int mid = start + (end-start) / 2;

        Node* root = new Node(arr[mid]);

        root->left = buildBalanced(arr, start, mid - 1);
        root->right = buildBalanced(arr, mid + 1, end);

        return root;
    }

    Node* balance(Node* root) {
        int n = countNodes(root);

        int* arr = new int[n];
        int index = 0;

        storeInOrder(root, arr, index);

        Node* newRoot = buildBalanced(arr, 0, n - 1);

        delete[] arr;

        return newRoot;
    }

    int main() {
        Node* root = NULL;

        root = insert(root, 10);
        root = insert(root, 20);
        root = insert(root, 30);
        root = insert(root, 40);
        root = insert(root, 50);
        root = insert(root, 60);
        root = insert(root, 70);

        cout << "Before balancing: "
             << balanceFactor(root) << endl;

        root = balance(root);

        cout << "After balancing: "
             << balanceFactor(root) << endl;

        return 0;
}
