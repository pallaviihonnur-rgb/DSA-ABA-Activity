#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int s;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(int val) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = val;
    n->s = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

struct Node *merge(struct Node *h1, struct Node *h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    if (h1->data > h2->data) {
        struct Node *tmp = h1;
        h1 = h2;
        h2 = tmp;
    }

    h1->right = merge(h1->right, h2);

    if (h1->left == NULL) {
        h1->left = h1->right;
        h1->right = NULL;
        h1->s = 1;
    } else {
        if (h1->left->s < h1->right->s) {
            struct Node *tmp = h1->left;
            h1->left = h1->right;
            h1->right = tmp;
        }
        h1->s = h1->right->s + 1;
    }
    return h1;
}

struct Node *insert(struct Node *root, int val) {
    return merge(root, createNode(val));
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d[s=%d] ", root->data, root->s);
    preorder(root->left);
    preorder(root->right);
}

int main(void) {
    struct Node *H1 = NULL, *H2 = NULL;
    int arr1[] = {12, 7, 20, 35};
    int arr2[] = {18, 4, 24, 50};

    for (int i = 0; i < 4; i++) H1 = insert(H1, arr1[i]);
    for (int i = 0; i < 4; i++) H2 = insert(H2, arr2[i]);

    printf("Leftist Tree H1 (Preorder): ");
    preorder(H1);
    printf("\n");

    printf("Leftist Tree H2 (Preorder): ");
    preorder(H2);
    printf("\n");

    struct Node *H = merge(H1, H2);
    printf("Merged Leftist Tree H (Preorder): ");
    preorder(H);
    printf("\n");
    printf("New Root (Overall Minimum): %d\n", H->data);

    return 0;
}
