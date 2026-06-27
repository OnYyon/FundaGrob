#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int isNumber; // only 1 - is number, 0 - is operator
    double number;
    char op;
    struct Node* left;
    struct Node* right;
} Node;

double eval(Node* node) {
    if (node == NULL) {
        exit(1);
    }

    if (node->isNumber) {
        return node->number;
    }

    double left = eval(node->left);
    double right = eval(node->right);

    switch (node->op) {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            if (right == 0) {
                fprintf(stderr, "ZeroDivission");
                exit(1);
            }
            return left / right;
        default:
            fprintf(stderr, "UnknownOperator");
            exit(1);
    }
}
