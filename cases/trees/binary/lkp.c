#include <stdio.h>

typedef struct Node {
    int val;
    struct Node* left;
    struct Node* right;
} Node;

void printLRP(Node* node) {
    if (!node || (!node->left && !node->right)) {
        return;
    }

    printLRP(node->left);
    printf("%d", node->val);
    printLRP(node->right);
}
