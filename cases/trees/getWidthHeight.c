#include <stdlib.h>

#define MAXN 100

typedef struct Node {
    int val;
    struct Node* left;
    struct Node* right;
} Node;

int getHeight(Node* root) {
    if (!root) return 0;

    int leftH = getHeight(root->left);
    int rightH = getHeight(root->right);

    return 1 + (leftH > rightH ? leftH : rightH);
}

int getWidth(Node* root) {
    if (!root) return 0;

    Node* queue[MAXN];
    int maxWidth = 0;
    int front = 0;
    int back = 0;

    queue[back++] = root;

    while (front < back) {
        int levelSize = back - front;
        if (levelSize > maxWidth) {
            maxWidth = levelSize;
        }
        for (int i = 0; i < levelSize; i++) {
            Node* current = queue[front++];
            if (current->left != NULL) {
                queue[back++] = current->left;
            }
            if (current->right != NULL) {
                queue[back++] = current->right;
            }
        }
    }
    return maxWidth;
}
