#include <iostream>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;
};

Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int height(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

int getBalance(Node* n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

struct QueueNode {
    Node* treeNode;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;
public:
    Queue() {
        front = NULL;
        rear = NULL;
        count = 0;
    }
    bool isEmpty() {
        return front == NULL;
    }
    int size() {
        return count;
    }
    void enqueue(Node* n) {
        QueueNode* temp = new QueueNode;
        temp->treeNode = n;
        temp->next = NULL;
        if (rear == NULL) {
            front = temp;
            rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }
        count++;
    }
    Node* dequeue() {
        if (isEmpty()) return NULL;
        QueueNode* temp = front;
        Node* n = temp->treeNode;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        count--;
        return n;
    }
};

Node* insert(Node* root, int value) {
    if (root == NULL) return newNode(value);
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && value < root->left->data) return rightRotate(root);
    if (balance < -1 && value > root->right->data) return leftRotate(root);
    if (balance > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

Node* minValueNode(Node* n) {
    Node* curr = n;
    while (curr->left != NULL) curr = curr->left;
    return curr;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == NULL || root->right == NULL) {
            Node* temp = (root->left != NULL) ? root->left : root->right;
            delete root;
            return temp;
        }
        Node* temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) {
        cout << "  LL case at " << root->data << " -> rightRotate" << endl;
        return rightRotate(root);
    }
    if (balance > 1 && getBalance(root->left) < 0) {
        cout << "  LR case at " << root->data << " -> leftRotate child, then rightRotate" << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) {
        cout << "  RR case at " << root->data << " -> leftRotate" << endl;
        return leftRotate(root);
    }
    if (balance < -1 && getBalance(root->right) > 0) {
        cout << "  RL case at " << root->data << " -> rightRotate child, then leftRotate" << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void printLevelOrder(Node* root) {
    if (root == NULL) {
        cout << "Tree is empty" << endl;
        return;
    }
    Queue q;
    q.enqueue(root);
    int level = 0;
    bool balanced = true;
    while (!q.isEmpty()) {
        int nodesInLevel = q.size();
        cout << "  Level " << level << ": ";
        for (int i = 0; i < nodesInLevel; i++) {
            Node* curr = q.dequeue();
            int bf = getBalance(curr);
            if (bf < -1 || bf > 1) balanced = false;
            cout << curr->data << "(bf=" << bf << ") ";
            if (curr->left != NULL) q.enqueue(curr->left);
            if (curr->right != NULL) q.enqueue(curr->right);
        }
        cout << endl;
        level++;
    }
    cout << "  Every balance factor is -1, 0 or +1: " << (balanced ? "Yes" : "No") << endl;
}

int main() {
    Node* root = NULL;
    int values[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) root = insert(root, values[i]);
    cout << "After inserting 10 20 30 40 50:" << endl;
    printLevelOrder(root);

    cout << endl << "Delete 10" << endl;
    root = deleteNode(root, 10);
    printLevelOrder(root);

    cout << endl << "Delete 40" << endl;
    root = deleteNode(root, 40);
    printLevelOrder(root);
    return 0;
}
