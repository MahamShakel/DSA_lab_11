#include <iostream>
using namespace std;

// Node structure for AVL tree
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// Return height of node 
int height(Node* n) {
    if (n == nullptr) {
        return 0;
    }
    else {
        return n->height;
    }
}

// Update node height from children
void updateHeight(Node* n) {
    int hl = height(n->left);
    int hr = height(n->right);
    if (hl > hr)
        n->height = 1 + hl;
    else
        n->height = 1 + hr;
}

// Get balance factor
// BF= left height - right height 
int getBalance(Node* n) {
    if (n == nullptr) 
        return 0;
    return height(n->left)- height(n->right);
    
}

// Right rotate 
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    // rotate
    x->right = y;
    y->left = T2;
    // update heights
    updateHeight(y);
    updateHeight(x);
    return x;
}

// Left rotate 
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    // rotate
    y->left = x;
    x->right = T2;
    // update heights
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Insert a value 
Node* insert(Node* node, int key) {
    // 1. Normal BST insert
    if (node == nullptr) {
        return new Node(key);
    }
    if (key < node->data) {
        node->left = insert(node->left, key);
    }
    else if (key > node->data) {
        node->right = insert(node->right, key);
    }
    else {
        // duplicate value
        cout << "Value " << key << " already exists.\n";
        return node;
    }

    //  Update height of  node
    updateHeight(node);

    //  Get balance factor
    int balance = getBalance(node);

    //  If node is unbalanced

    // Left Left Case
    if (balance > 1 && key < node->left->data)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && key > node->right->data)
        return leftRotate(node);


    // Left Right Case
    if (balance > 1 && key > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Inorder traversal prints sorted order
void inorder(Node* root) {
    if (root == nullptr) 
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Display inorder with empty check
void displayInorder(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return;
    }
    cout << "Inorder traversal (sorted): ";
    inorder(root);
    cout << "\n";
}

// Main menu-driven program
int main() {
    Node* root = nullptr;
    int choice;
    while (true) {
        cout << "\n--- AVL Tree Menu ---\n";
        cout << "1. Insert node\n";
        cout << "2. Display inorder traversal\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }

        if (choice == 1) {
            int val;
            cout << "Enter value to insert: ";
            cin >> val;
            root = insert(root, val);
            cout << "Inserted " << val << "\n";
        }
        else if (choice == 2) {
            displayInorder(root);
        }
        else if (choice == 3) {
            cout << "Goodbye.\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
