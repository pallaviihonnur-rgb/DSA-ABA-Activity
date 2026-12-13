#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int rthread;
};

struct Node *insert(struct Node *root, int key) {
    struct Node *ptr = root;
    struct Node *parent = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) {
            printf("Duplicate key %d ignored.\n", key);
            return root;
        }
        parent = ptr;
        if (key < ptr->data) {
            if (ptr->left != NULL)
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
    newNode->left = NULL;
    newNode->rthread = 1;

    if (parent == NULL) {
        root = newNode;
        newNode->right = NULL;
    } else if (key < parent->data) {
        newNode->right = parent;
        parent->left = newNode;
    } else {
        newNode->right = parent->right;
        parent->rthread = 0;
        parent->right = newNode;
    }
    return root;
}

struct Node *leftmost(struct Node *node) {
    if (node == NULL) return NULL;
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

void inorder(struct Node *root) {
    struct Node *curr = leftmost(root);
    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->rthread == 1) {
            curr = curr->right;
        } else {
            curr = leftmost(curr->right);
        }
    }
}

int main(void) {
    struct Node *root = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    int n = 7;

    for (int i = 0; i < n; i++) {
        root = insert(root, keys[i]);
    }

    printf("Non-Recursive Inorder Traversal (Right-Threaded BST): ");
    inorder(root);
    printf("\n");

    return 0;
}
