#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *createTree(void) {
    int val;
    printf("Enter data (-1 for no node): ");
    scanf("%d", &val);

    if (val == -1) {
        return NULL;
    }

    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;

    printf("Enter left child of %d:\n", val);
    newNode->left = createTree();

    printf("Enter right child of %d:\n", val);
    newNode->right = createTree();

    return newNode;
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

int main(void) {
    printf("--- Create Binary Tree ---\n");
    struct Node *root = createTree();

    printf("\nInorder Traversal:   ");
    inorder(root);

    printf("\nPreorder Traversal:  ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);
    printf("\n");

    return 0;
}
