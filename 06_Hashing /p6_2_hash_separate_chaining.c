#include <stdio.h>
#include <stdlib.h>

#define SIZE 7

struct Node {
    int data;
    struct Node *next;
};

struct Node *chain[SIZE];

void init(void) {
    for (int i = 0; i < SIZE; i++) {
        chain[i] = NULL;
    }
}

void insert(int key) {
    int index = key % SIZE;
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = key;
    newNode->next = chain[index];
    chain[index] = newNode;
}

void deleteKey(int key) {
    int index = key % SIZE;
    struct Node *curr = chain[index];
    struct Node *prev = NULL;

    while (curr != NULL) {
        if (curr->data == key) {
            if (prev == NULL)
                chain[index] = curr->next;
            else
                prev->next = curr->next;
            free(curr);
            printf("Deleted key %d from bucket %d.\n", key, index);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Key %d not found.\n", key);
}

void display(void) {
    printf("\n--- Hash Table (Separate Chaining) ---\n");
    for (int i = 0; i < SIZE; i++) {
        printf("Bucket %d: ", i);
        struct Node *temp = chain[i];
        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main(void) {
    init();
    int keys[] = {15, 11, 27, 8, 12, 22};
    for (int i = 0; i < 6; i++) {
        insert(keys[i]);
    }

    display();

    printf("\nDeleting 8...\n");
    deleteKey(8);
    display();

    return 0;
}
