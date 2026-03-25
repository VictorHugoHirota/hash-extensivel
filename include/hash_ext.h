#ifndef HASH_EXT_H
#define HASH_EXT_H

#include <stddef.h>

/*
 * Estrutura opaca do hash
 */
typedef struct HashExt HashExt;

/*
 * Cria uma tabela hash extensível
 * bucket_size: número máximo de elementos por bucket
 *
 * Retorna: ponteiro para a estrutura ou NULL em erro
 */
HashExt* hash_create(size_t bucket_size);

/*
 * Libera toda a memória da hash
 */
void hash_destroy(HashExt* hash);

/*
 * Insere chave-valor
 * Retorna:
 * 0 -> sucesso
 * -1 -> erro
 */
int hash_insert(HashExt* hash, int key, int value);

/*
 * Busca valor pela chave
 * Retorna:
 * 1 -> encontrado
 * 0 -> não encontrado
 */
int hash_search(HashExt* hash, int key, int* value_out);

/*
 * Remove uma chave
 * Retorna:
 * 1 -> removido
 * 0 -> não encontrado
 */
int hash_remove(HashExt* hash, int key);

/*
 * Debug: imprime estrutura interna
 */
void hash_print(HashExt* hash);

#endif