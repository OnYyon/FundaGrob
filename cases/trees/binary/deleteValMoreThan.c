#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node* left;
    struct Node* right;
} Node;

void deleteLeaves(Node* node, int k) {
    if (node == NULL) {
        return;
    }

    if (node->left != NULL) {
        if (node->left->left == NULL && node->left->right == NULL) {
            if (abs(node->val - node->left->val) > k) {
                free(node->left);
                node->left = NULL;
            }
        } else {
            deleteLeaves(node->left, k);
        }
    }

    if (node->right != NULL) {
        if (node->right->left == NULL && node->right->right == NULL) {
            if (abs(node->val - node->right->val) > k) {
                free(node->right);
                node->right = NULL;
            }
        } else {
            deleteLeaves(node->right, k);
        }
    }
}
