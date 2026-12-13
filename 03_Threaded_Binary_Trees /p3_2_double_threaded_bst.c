#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int lthread;
    int rthread;
};

struct Node *insert(struct Node *root, int key) {
    struct Node *ptr = root;
    struct Node *parent = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) return root;
        parent = ptr;
        if (key < ptr->data) {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        } else {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->lthread = 1;
    newNode->rthread = 1;

    if (parent == NULL) {
        root = newNode;
        newNode->left = NULL;
        newNode->right = NULL;
    } else if (key < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = 0;
        parent->left = newNode;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = 0;
        parent->right = newNode;
    }
    return root;
}

void reverseInorder(struct Node *root) {
    if (root == NULL) return;
    struct Node *curr = root;

    while (curr->rthread == 0) {
        curr = curr->right;
    }

    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->lthread == 1) {
            curr = curr->left;
        } else {
            curr = curr->left;
            while (curr != NULL && curr->rthread == 0) {
                curr = curr->right;
            }
        }
    }
}

int main(void) {
    struct Node *root = NULL;
    int keys[] = {45, 25, 65, 15, 35, 55, 75};

    for (int i = 0; i < 7; i++) {
        root = insert(root, keys[i]);
    }

    printf("Reverse Inorder Traversal (Descending Order): ");
    reverseInorder(root);
    printf("\n");

    return 0;
}
