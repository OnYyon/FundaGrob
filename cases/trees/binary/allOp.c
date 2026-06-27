#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100
#define EMPTY -1

#define LEFT(i) (2 * (i) + 1)
#define RIGHT(i) (2 * (i) + 2)
#define PARENT(i) (((i) - 1) / 2)

typedef struct {
    int data[MAXSIZE];
    size_t size;
} Tree;

Tree* initTree() {
    Tree* tree = malloc(sizeof(Tree));
    if (!tree) return NULL;

    tree->size = 0;
    for (size_t i = 0; i < MAXSIZE; i++) {
        tree->data[i] = EMPTY;
    }

    return tree;
}

int insertElement(Tree* tree, int value) {
    if (!tree || value == EMPTY || tree->size == MAXSIZE) {
        return 0;
    }

    for (size_t i = 0; i < MAXSIZE; i++) {
        if (tree->data[i] == EMPTY && (i == 0 || tree->data[PARENT(i)] != EMPTY)) {
            tree->data[i] = value;
            tree->size++;
            return 1;
        }
    }

    return 0;
}

int searchElement(Tree* tree, int value) {
    if (!tree || value == EMPTY) {
        return -1;
    }

    for (size_t i = 0; i < MAXSIZE; i++) {
        if (tree->data[i] == value) {
            return (int)i;
        }
    }

    return -1;
}

void deleteSubtree(Tree* tree, size_t index) {
    if (!tree || index >= MAXSIZE || tree->data[index] == EMPTY) {
        return;
    }

    deleteSubtree(tree, LEFT(index));
    deleteSubtree(tree, RIGHT(index));

    tree->data[index] = EMPTY;
    tree->size--;
}

int deleteElement(Tree* tree, int value) {
    if (!tree || value == EMPTY || tree->size == 0) {
        return 0;
    }

    int index = searchElement(tree, value);
    if (index == -1) {
        return 0;
    }

    deleteSubtree(tree, (size_t)index);
    return 1;
}

void printArray(Tree* tree) {
    if (!tree) {
        return;
    }

    printf("size = %zu\n", tree->size);

    for (size_t i = 0; i < MAXSIZE; i++) {
        if (tree->data[i] != EMPTY) {
            printf("[%zu]=%d ", i, tree->data[i]);
        }
    }
    printf("\n");
}

void printTreeInfo(Tree* tree) {
    if (!tree) {
        return;
    }

    for (size_t i = 0; i < MAXSIZE; i++) {
        if (tree->data[i] == EMPTY) {
            continue;
        }

        printf("node[%zu] = %d", i, tree->data[i]);

        if (i != 0 && tree->data[PARENT(i)] != EMPTY) {
            printf(", parent[%zu] = %d", PARENT(i), tree->data[PARENT(i)]);
        }

        if (LEFT(i) < MAXSIZE && tree->data[LEFT(i)] != EMPTY) {
            printf(", left[%zu] = %d", LEFT(i), tree->data[LEFT(i)]);
        }

        if (RIGHT(i) < MAXSIZE && tree->data[RIGHT(i)] != EMPTY) {
            printf(", right[%zu] = %d", RIGHT(i), tree->data[RIGHT(i)]);
        }

        printf("\n");
    }
}

int main(void) {
    Tree* tree = initTree();
    if (!tree) {
        return 1;
    }

    insertElement(tree, 8);
    insertElement(tree, 3);
    insertElement(tree, 10);
    insertElement(tree, 1);
    insertElement(tree, 6);
    insertElement(tree, 14);
    insertElement(tree, 4);

    printf("Array tree:\n");
    printArray(tree);

    printf("\nTree connections:\n");
    printTreeInfo(tree);

    int value = 6;
    int index = searchElement(tree, value);
    if (index != -1) {
        printf("\nElement %d found at index %d\n", value, index);
    } else {
        printf("\nElement %d not found\n", value);
    }

    deleteElement(tree, 3);

    printf("\nAfter deleting 3:\n");
    printArray(tree);
    printTreeInfo(tree);

    free(tree);
    return 0;
}
