#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define T 2
#define MAXKEYLEN 6

typedef struct Pair {
    char key[MAXKEYLEN  + 1];
    double val;
} Pair;

typedef struct Node {
    int n;
    Pair pairs[2 * T - 1];
    struct Node* children[2 * T];
    bool isLeaf;
} Node;

typedef struct BTree {
    Node* root;
    size_t height;
} Btree;

Btree* initTree() {
    Btree* tree = malloc(sizeof(Btree));
    if (!tree) return NULL;
    return tree;
}

Node* createNode(bool isLeaf) {
    Node* node = malloc(sizeof(Node));
    if (!node) return NULL;
    node->n = 0;
    node->isLeaf = isLeaf;
    for (int i = 0; i < 2 * T; i++) {
        node->children[i] = NULL;
    }
    return node;
}

int binarySearch(Node* node, const char* key, bool* found) {
    int left = 0;
    int right = node->n - 1;
    *found = false;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(key, node->pairs[mid].key);

        if (cmp == 0) {
            *found = true;
            return mid;
        }
        if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return left;
}

void splitChild(Node *parent, int index) {
    Node* child = parent->children[index];
    Node* newChild = createNode(child->isLeaf);
    newChild->n = T - 1;

    for (int i = 0; i < T - 1; i++) {
        strcpy(newChild->pairs[i].key, child->pairs[i + T].key);
        newChild->pairs[i].val = child->pairs[i + T].val;
    }
    if (!child->isLeaf) {
        for (int i = 0; i < T; i++) {
            newChild->children[i] = child->children[i + T];
        }
    }
    child->n = T - 1;

    for (int i = parent->n; i > index; i--) {
        parent->children[i + 1] = parent->children[i];
    }
    parent->children[index + 1] = newChild;

    for (int i = parent->n - 1; i >= index; i--) {
        strcpy(parent->pairs[i + 1].key, parent->pairs[i].key);
        parent->pairs[i + 1].val = parent->pairs[i].val;
    }
    strcpy(parent->pairs[index].key, child->pairs[T - 1].key);
    parent->pairs[index].val = child->pairs[T - 1].val;
    parent->n++;
}

Node* insert(Btree* tree, Pair* data) {
    if (tree->root == NULL) {
        tree->root = createNode(true);
        if (!tree->root) return NULL;

        strcpy(tree->root->pairs[0].key, data->key);
        tree->root->pairs[0].val = data->val;
        tree->root->n = 1;
        tree->height = 1;
        return tree->root;
    }

    if (tree->root->n == 2 * T - 1) {
        Node* newRoot = createNode(false);
        if (!newRoot) return NULL;

        newRoot->children[0] = tree->root;
        tree->root = newRoot;
        splitChild(tree->root, 0);
        tree->height++;
    }

    Node* curr = tree->root;
    while (true) {
        bool found;
        int pos = binarySearch(curr, data->key, &found);

        if (found) {
            curr->pairs[pos].val = data->val;
            return curr;
        }

        if (curr->isLeaf) {
            for (int i = curr->n - 1; i >= pos; i--) {
                strcpy(curr->pairs[i + 1].key, curr->pairs[i].key);
                curr->pairs[i + 1].val = curr->pairs[i].val;
            }
            strcpy(curr->pairs[pos].key, data->key);
            curr->pairs[pos].val = data->val;
            curr->n++;
            return curr;
        }
        else {
            if (curr->children[pos]->n == 2 * T - 1) {
                splitChild(curr, pos);

                int cmp = strcmp(data->key, curr->pairs[pos].key);
                if (cmp == 0) {
                    curr->pairs[pos].val = data->val;
                    return curr;
                } else if (cmp > 0) {
                    pos++;
                }
            }
            curr = curr->children[pos];
        }
    }
}

int main() {
    Btree* tree = initTree();
    Pair root = {"a", 1};
    insert(tree, &root);
    return 0;
}
