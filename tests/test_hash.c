#include <stdio.h>
#include <assert.h>
#include "../include/hash_ext.h"

void test_insert_search() {
    HashExt* h = hash_create(2);

    assert(hash_insert(h, 10, 100) == 0);
    assert(hash_insert(h, 20, 200) == 0);

    int value;

    assert(hash_search(h, 10, &value) == 1);
    assert(value == 100);

    assert(hash_search(h, 20, &value) == 1);
    assert(value == 200);

    hash_destroy(h);
    printf("test_insert_search OK\n");
}

void test_remove() {
    HashExt* h = hash_create(2);

    hash_insert(h, 5, 50);

    assert(hash_remove(h, 5) == 1);
    assert(hash_remove(h, 5) == 0);

    hash_destroy(h);
    printf("test_remove OK\n");
}

void test_expand() {
    HashExt* h = hash_create(2);

    for (int i = 0; i < 10; i++) {
        hash_insert(h, i, i * 10);
    }

    int value;
    for (int i = 0; i < 10; i++) {
        assert(hash_search(h, i, &value) == 1);
        assert(value == i * 10);
    }

    hash_destroy(h);
    printf("test_expand OK\n");
}

int main() {
    test_insert_search();
    test_remove();
    test_expand();

    printf("Todos os testes passaram!\n");
    return 0;
}