#ifndef HashTable_H
#define HashTable_h

#include "LinkedList.h"
#include <stdint.h>

typedef struct HashTable {
    int size;
    int count;
    LinkedList** table;
} HashTable;

uint32_t fnv1a_u32(uint32_t key);

void resize(HashTable* h);

HashTable* HashTable_create();
void remove_table(HashTable* h);

void insert(HashTable* h, int key, int value);
void remove_key(HashTable* h, int key);
Node* find(HashTable* h, int key);

void print_HashTable(HashTable* h);
#endif