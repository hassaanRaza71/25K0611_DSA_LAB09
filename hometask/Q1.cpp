#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

struct ListNode {
    int data;
    ListNode* next;
};

ListNode* head = NULL;
ListNode* tail = NULL;

Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* insert(Node* root, int value) {
    if (root == NULL) return newNode(value);
    if (value < root->data) root->left = insert(root->left, value);
    else root->right = insert(root->right, value);
    return root;
}

void appendToList(int value) {
    ListNode* n = new ListNode;
    n->data = value;
    n->next = NULL;
    if (head == NULL) {
        head = n;
        tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
}

void inorderToList(Node* root) {
    if (root == NULL) return;
    inorderToList(root->left);
    appendToList(root->data);
    inorderToList(root->right);
}

Node* buildBalancedTree(ListNode* start, int n) {
    if (n <= 0) return NULL;
    int mid = n / 2;
    ListNode* curr = start;
    for (int i = 0; i < mid; i++) curr = curr->next;
    Node* root = newNode(curr->data);
    root->left = buildBalancedTree(start, mid);
    root->right = buildBalancedTree(curr->next, n - mid - 1);
    return root;
}

Node* balanceExistingBST(Node* root) {
    head = NULL;
    tail = NULL;
    inorderToList(root);
    int count = 0;
    for (ListNode* c = head; c != NULL; c = c->next) count++;
    return buildBalancedTree(head, count);
}

int height(Node* root) {
    if (root == NULL) return 0;
    return 1 + max(height(root->left), height(root->right));
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

int main() {
    Node* root = NULL;
    for (int i = 1; i <= 7; i++) root = insert(root, i);
    cout << "Test 1: user IDs inserted in increasing order 1 to 7" << endl;
    cout << "Height before: " << height(root) << endl;
    root = balanceExistingBST(root);
    cout << "Height after:  " << height(root) << endl;
    cout << "Inorder:  "; inorder(root); cout << endl;
    cout << "Preorder: "; preorder(root); cout << endl << endl;

    Node* root2 = NULL;
    for (int i = 15; i >= 1; i--) root2 = insert(root2, i);
    cout << "Test 2: user IDs inserted in decreasing order 15 to 1" << endl;
    cout << "Height before: " << height(root2) << endl;
    root2 = balanceExistingBST(root2);
    cout << "Height after:  " << height(root2) << endl;
    cout << "Inorder:  "; inorder(root2); cout << endl;
    cout << "Preorder: "; preorder(root2); cout << endl;
    return 0;
}
