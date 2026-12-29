#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>
#include <stddef.h>

#define ALFABETO_TAM 26
#define TRIE_MAX_PALAVRA 64

typedef struct TrieNode {
    struct TrieNode *filhos[ALFABETO_TAM];
    bool fim_de_palavra;
} TrieNode;

typedef struct {
    TrieNode *raiz;
    size_t total_palavras;
    size_t total_nos; /* inclui a raiz */
} Trie;

typedef struct {
    size_t total_palavras;
    size_t total_nos;
    size_t altura_maxima;
    size_t total_caracteres;
    double economia_percentual;
} TrieEstatisticas;

/* Ciclo de vida */
Trie *trie_criar(void);
void trie_destruir(Trie *trie);
void trie_limpar(Trie *trie);

/* Operacoes principais */
bool trie_inserir(Trie *trie, const char *palavra);
bool trie_buscar(const Trie *trie, const char *palavra);
bool trie_existe_prefixo(const Trie *trie, const char *prefixo);
bool trie_remover(Trie *trie, const char *palavra);

/* Consultas, autocompletar e visualizacao */
size_t trie_autocompletar(const Trie *trie, const char *prefixo, bool imprimir);
void trie_listar_palavras(const Trie *trie);
void trie_imprimir_arvore(const Trie *trie);
TrieEstatisticas trie_obter_estatisticas(const Trie *trie);

#endif /* TRIE_H */
