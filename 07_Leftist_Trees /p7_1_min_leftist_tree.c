#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int s;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->s = 1;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node *merge(struct Node *h1, struct Node *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->data > h2->data) {
        struct Node *temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (h1->left == NULL) {
        h1->left = h1->right;
        h1->right = NULL;
        h1->s = 1;
    } else {
        if (h1->left->s < h1->right->s) {
            struct Node *temp = h1->left;
            h1->left = h1->right;
            h1->right = temp;
        }
        h1->s = h1->right->s + 1;
    }
    return h1;
}

struct Node *insert(struct Node *root, int val) {
    struct Node *newNode = createNode(val);
    return merge(root, newNode);
}

struct Node *deleteMin(struct Node *root) {
    if (root == NULL) {
        printf("Leftist Tree is empty!\n");
        return NULL;
    }
    printf("Deleted Minimum Element: %d\n", root->data);
    struct Node *newRoot = merge(root->left, root->right);
    free(root);
    return newRoot;
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d(s=%d) ", root->data, root->s);
    inorder(root->right);
}

int main(void) {
    struct Node *root = NULL;
    int elements[] = {15, 10, 25, 5, 30, 8};

    for (int i = 0; i < 6; i++) {
        root = insert(root, elements[i]);
    }

    printf("Min-Leftist Tree Inorder (with s-values): ");
    inorder(root);
    printf("\n");

    root = deleteMin(root);
    printf("After Delete-Min, Inorder: ");
    inorder(root);
    printf("\n");

    return 0;
}
