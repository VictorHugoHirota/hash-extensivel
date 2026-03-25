#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/hash_ext.h"

typedef struct {
    int key;
    int value;
} Entry;

typedef struct Bucket {
    int local_depth;
    int count;
    Entry* entries;
} Bucket;

struct HashExt {
    int global_depth;
    size_t bucket_size;
    Bucket** directory;
};

static int hash_func(int key) {
    return key;
}

static Bucket* bucket_create(int depth, size_t size) {
    Bucket* b = malloc(sizeof(Bucket));
    b->local_depth = depth;
    b->count = 0;
    b->entries = malloc(sizeof(Entry) * size);
    return b;
}

HashExt* hash_create(size_t bucket_size) {
    HashExt* h = malloc(sizeof(HashExt));

    h->global_depth = 1;
    h->bucket_size = bucket_size;

    int size = 1 << h->global_depth;

    h->directory = malloc(sizeof(Bucket*) * size);

    for (int i = 0; i < size; i++) {
        h->directory[i] = bucket_create(1, bucket_size);
    }

    return h;
}

static void double_directory(HashExt* h) {
    int old_size = 1 << h->global_depth;
    h->global_depth++;

    int new_size = 1 << h->global_depth;
    h->directory = realloc(h->directory, sizeof(Bucket*) * new_size);

    for (int i = 0; i < old_size; i++) {
        h->directory[i + old_size] = h->directory[i];
    }
}

static void split_bucket(HashExt* h, int index) {
    Bucket* old = h->directory[index];
    int depth = old->local_depth;

    if (depth == h->global_depth) {
        double_directory(h);
    }

    Bucket* new_bucket = bucket_create(depth + 1, h->bucket_size);
    old->local_depth++;

    int dir_size = 1 << h->global_depth;

    for (int i = 0; i < dir_size; i++) {
        if (h->directory[i] == old &&
            ((i >> depth) & 1)) {
            h->directory[i] = new_bucket;
        }
    }

    Entry temp[100];
    int count = old->count;

    memcpy(temp, old->entries, sizeof(Entry) * count);
    old->count = 0;

    for (int i = 0; i < count; i++) {
        hash_insert(h, temp[i].key, temp[i].value);
    }
}

int hash_insert(HashExt* h, int key, int value) {
    int hash = hash_func(key);
    int index = hash & ((1 << h->global_depth) - 1);

    Bucket* b = h->directory[index];

    for (int i = 0; i < b->count; i++) {
        if (b->entries[i].key == key) {
            b->entries[i].value = value;
            return 0;
        }
    }

    if ((size_t)b->count < h->bucket_size) {
        b->entries[b->count++] = (Entry){key, value};
        return 0;
    }

    split_bucket(h, index);
    return hash_insert(h, key, value);
}

int hash_search(HashExt* h, int key, int* value_out) {
    int hash = hash_func(key);
    int index = hash & ((1 << h->global_depth) - 1);

    Bucket* b = h->directory[index];

    for (int i = 0; i < b->count; i++) {
        if (b->entries[i].key == key) {
            *value_out = b->entries[i].value;
            return 1;
        }
    }

    return 0;
}

int hash_remove(HashExt* h, int key) {
    int hash = hash_func(key);
    int index = hash & ((1 << h->global_depth) - 1);

    Bucket* b = h->directory[index];

    for (int i = 0; i < b->count; i++) {
        if (b->entries[i].key == key) {
            b->entries[i] = b->entries[b->count - 1];
            b->count--;
            return 1;
        }
    }

    return 0;
}

void hash_destroy(HashExt* h) {
    int size = 1 << h->global_depth;

    for (int i = 0; i < size; i++) {
        if (h->directory[i]) {
            free(h->directory[i]->entries);
            free(h->directory[i]);
        }
    }

    free(h->directory);
    free(h);
}

void hash_print(HashExt* h) {
    int size = 1 << h->global_depth;

    printf("Global depth: %d\n", h->global_depth);

    for (int i = 0; i < size; i++) {
        Bucket* b = h->directory[i];
        printf("[%d] -> (depth %d): ", i, b->local_depth);

        for (int j = 0; j < b->count; j++) {
            printf("(%d:%d) ", b->entries[j].key, b->entries[j].value);
        }
        printf("\n");
    }
}