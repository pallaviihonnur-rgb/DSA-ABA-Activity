#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void init(void) {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = -1;
    }
}

void insert(int key) {
    int index = key % SIZE;
    for (int i = 0; i < SIZE; i++) {
        int probeIndex = (index + i) % SIZE;
        if (hashTable[probeIndex] == -1) {
            hashTable[probeIndex] = key;
            printf("Inserted key %d at index %d\n", key, probeIndex);
            return;
        }
    }
    printf("Hash Table Overflow! Could not insert %d\n", key);
}

int search(int key) {
    int index = key % SIZE;
    for (int i = 0; i < SIZE; i++) {
        int probeIndex = (index + i) % SIZE;
        if (hashTable[probeIndex] == key) {
            return probeIndex;
        }
        if (hashTable[probeIndex] == -1) {
            return -1;
        }
    }
    return -1;
}

void display(void) {
    printf("\n--- Hash Table (Linear Probing) ---\n");
    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i] != -1)
            printf("Index %d -> %d\n", i, hashTable[i]);
        else
            printf("Index %d -> EMPTY\n", i);
    }
}

int main(void) {
    init();
    int keys[] = {23, 43, 13, 27, 89};
    for (int i = 0; i < 5; i++) {
        insert(keys[i]);
    }

    display();

    int target = 13;
    int pos = search(target);
    if (pos != -1)
        printf("\nKey %d found at index %d.\n", target, pos);
    else
        printf("\nKey %d not found.\n", target);

    return 0;
}
