#include <stdio.h>
#include <stdlib.h>
#include "LinkedList.h"
#include "HashTable.h"
#include <stdint.h>

// This is a common hashing function called FNV-1A
// I got this from chatGPT, I did not code it myself
uint32_t fnv1a_u32(uint32_t key) {
    uint32_t hash = 2166136261u;  // FNV offset basis

    for (int i = 0; i < 4; i++) {
        uint8_t byte = (key >> (i * 8)) & 0xFF;

        hash ^= byte;
        hash *= 16777619u;        // FNV prime
    }

    return hash;
}

void resize(HashTable* h) {
    int new_size = (h->size)*2;
    int capacity = new_size - 1;
    LinkedList** new_table = calloc(new_size, sizeof(LinkedList*));
    if (!new_table) {
        return;
    }

    for(int i = 0; i < new_size; i++) {
        new_table[i] = LinkedList_create();
    }

    int old_size = h->size;

    // This loop takes all key value pairs in the old array, and rehashes them into the new array
    for(int i = 0; i < old_size; i++) {
        LinkedList* L = h->table[i];

        if (L->size == 0) {
            continue;
        }

        for (int j = 0; j < L->size; j++) {
            Node* n = get_at_index(L, j);
            uint32_t idx = fnv1a_u32(n->key) & capacity;
            add(new_table[idx], n->key, n->value);
        }
    }

    LinkedList** old_table = h->table;
    h->table = new_table;
    h->size = new_size;

    for (int i = 0; i < old_size; i++) {
        LinkedList* L = old_table[i];
        delete_list(L);
    }

    free(old_table);
}

HashTable* HashTable_create() {
    HashTable* h = malloc(sizeof(HashTable));
    if (!h) {
        return NULL;
    }

    h->size = 32;
    h->count = 0;

    h->table = calloc(h->size, sizeof(LinkedList*));
    if (!(h->table)) {
        return NULL;
    }

    for(int i = 0; i < h->size; i++) {
        h->table[i] = LinkedList_create();
    }

    return h;
}

void insert(HashTable* h, int key, int value) {
    if (!h) {
        return;
    }

    int capacity = (h->size) - 1;
    uint32_t idx = fnv1a_u32(key) & capacity;

    LinkedList* L = h->table[idx];
    add(L, key, value);

    h->count++;

    if ((float)(h->count) / (h->size) > 0.75f) {
        resize(h);
    }
}

void remove_key(HashTable* h, int key) {
    if (!h) {
        return;
    }

    int capacity = (h->size) - 1;
    uint32_t idx = fnv1a_u32(key) & capacity;

    LinkedList* L = h->table[idx];

    if (search(L, key) != NULL) {
        delete_key(L, key);
        h->count--;
    }
}

Node* find(HashTable* h, int key) {
    if (!h) {
        return NULL;
    }

    int capacity = (h->size) - 1;
    uint32_t idx = fnv1a_u32(key) & capacity;

    LinkedList* L = h->table[idx];
    Node* n = search(L, key);

    return n;
}

void remove_table(HashTable* h) {
    if (!h) {
        return;
    }

    int size = h->size;

    for(int i = 0; i < size; i++) {
        LinkedList* L = h->table[i];
        delete_list(L);
    }

    free(h->table);
    free(h);
    h = NULL;
}

void print_HashTable(HashTable* h) {
    if (!h) {
        return;
    }

    int size = h->size;
    for (int i = 0; i < size; i++) {
        printf("idx %d | ", i);
        LinkedList* L = h->table[i];
        print_list(L);
    }
}