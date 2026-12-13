#include <stdio.h>
#include <stdlib.h>

#define MAX_Q 100

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(int val) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

int findHeight(struct Node *root) {
    if (root == NULL) {
        return 0;
    }
    int leftH = findHeight(root->left);
    int rightH = findHeight(root->right);
    return (leftH > rightH ? leftH : rightH) + 1;
}

void levelOrder(struct Node *root) {
    if (root == NULL) return;

    struct Node *queue[MAX_Q];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Node *curr = queue[front++];
        printf("%d ", curr->data);

        if (curr->left != NULL) {
            queue[rear++] = curr->left;
        }
        if (curr->right != NULL) {
            queue[rear++] = curr->right;
        }
    }
}

int main(void) {
    struct Node *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->right = createNode(6);

    printf("Level Order Traversal: ");
    levelOrder(root);
    printf("\n");

    printf("Height of the Binary Tree: %d\n", findHeight(root));

    return 0;
}
