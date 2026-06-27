#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXKEYLEN 6

typedef struct Pair {
    char key[MAXKEYLEN + 1];
    double val;
} Pair;

typedef struct Node {
    Pair data;
    int height;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
} Node;

typedef struct AVLTree {
    Node* root;
} AVLTree;

AVLTree* initTree() {
    AVLTree* tree = malloc(sizeof(AVLTree));
    if (!tree) return NULL;
    tree->root = NULL;
    return tree;
}

int height(Node* node) {
    if (!node) return 0;
    return node->height;
}

int max(int a, int b) {
    return a > b ? a : b;
}

int getBalance(Node* node) {
    if (!node) return 0;
    return height(node->left) - height(node->right);
}

void updateHeight(Node* node) {
    if (node)
        node->height = 1 + max(height(node->left), height(node->right));
}

Node* createNode(Pair* data) {
    Node* node = malloc(sizeof(Node));
    if (!node) return NULL;

    node->data = *data;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;

    return node;
}

void leftRotate(AVLTree* tree, Node* x) {
    Node* y = x->right;
    Node* beta = y->left;

    y->left = x;
    x->right = beta;

    if (beta)
        beta->parent = x;

    y->parent = x->parent;

    if (!x->parent)
        tree->root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    x->parent = y;

    updateHeight(x);
    updateHeight(y);
}

void rightRotate(AVLTree* tree, Node* y) {
    Node* x = y->left;
    Node* beta = x->right;

    x->right = y;
    y->left = beta;

    if (beta)
        beta->parent = y;

    x->parent = y->parent;

    if (!y->parent)
        tree->root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    y->parent = x;

    updateHeight(y);
    updateHeight(x);
}

void rebalance(AVLTree* tree, Node* node) {
    while (node) {
        updateHeight(node);

        int balance = getBalance(node);

        if (balance > 1) {
            if (getBalance(node->left) < 0)
                leftRotate(tree, node->left);

            rightRotate(tree, node);
        } else if (balance < -1) {
            if (getBalance(node->right) > 0)
                rightRotate(tree, node->right);

            leftRotate(tree, node);
        }

        node = node->parent;
    }
}

Node* insert(AVLTree* tree, Pair* data) {
    Node* parent = NULL;
    Node* curr = tree->root;

    while (curr) {
        parent = curr;

        int cmp = strcmp(data->key, curr->data.key);

        if (cmp == 0) {
            curr->data.val = data->val;
            return curr;
        }

        if (cmp < 0)
            curr = curr->left;
        else
            curr = curr->right;
    }

    Node* node = createNode(data);
    if (!node) return NULL;

    node->parent = parent;

    if (!parent)
        tree->root = node;
    else if (strcmp(data->key, parent->data.key) < 0)
        parent->left = node;
    else
        parent->right = node;

    rebalance(tree, parent);

    return node;
}
