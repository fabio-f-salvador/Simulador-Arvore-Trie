#include "trie.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static TrieNode *criar_no(void) {
    TrieNode *no = (TrieNode *)calloc(1, sizeof(TrieNode));
    return no;
}

static void liberar_subarvore(TrieNode *no) {
    if (!no) return;
    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i]) {
            liberar_subarvore(no->filhos[i]);
        }
    }
    free(no);
}

static bool tem_filhos(const TrieNode *no) {
    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i] != NULL) return true;
    }
    return false;
}

static int char_para_indice(unsigned char c) {
    int lower = tolower(c);
    if (lower < 'a' || lower > 'z') return -1;
    return lower - 'a';
}

static bool validar_texto(const char *texto) {
    if (!texto || texto[0] == '\0') return false;
    size_t len = 0;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (char_para_indice((unsigned char)texto[i]) < 0) return false;
        len++;
        if (len >= TRIE_MAX_PALAVRA) return false;
    }
    return true;
}

Trie *trie_criar(void) {
    Trie *trie = (Trie *)malloc(sizeof(Trie));
    if (!trie) return NULL;

    trie->raiz = criar_no();
    if (!trie->raiz) {
        free(trie);
        return NULL;
    }

    trie->total_palavras = 0;
    trie->total_nos = 1;
    return trie;
}

void trie_destruir(Trie *trie) {
    if (!trie) return;
    liberar_subarvore(trie->raiz);
    free(trie);
}

void trie_limpar(Trie *trie) {
    if (!trie) return;
    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (trie->raiz->filhos[i]) {
            liberar_subarvore(trie->raiz->filhos[i]);
            trie->raiz->filhos[i] = NULL;
        }
    }
    trie->raiz->fim_de_palavra = false;
    trie->total_palavras = 0;
    trie->total_nos = 1;
}

bool trie_inserir(Trie *trie, const char *palavra) {
    if (!trie || !validar_texto(palavra)) return false;

    TrieNode *atual = trie->raiz;
    for (size_t i = 0; palavra[i] != '\0'; i++) {
        int idx = char_para_indice((unsigned char)palavra[i]);
        if (!atual->filhos[idx]) {
            atual->filhos[idx] = criar_no();
            if (!atual->filhos[idx]) return false;
            trie->total_nos++;
        }
        atual = atual->filhos[idx];
    }

    if (!atual->fim_de_palavra) {
        atual->fim_de_palavra = true;
        trie->total_palavras++;
    }
    return true;
}

static const TrieNode *navegar(const Trie *trie, const char *texto) {
    if (!trie || !validar_texto(texto)) return NULL;

    const TrieNode *atual = trie->raiz;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        int idx = char_para_indice((unsigned char)texto[i]);
        if (!atual->filhos[idx]) return NULL;
        atual = atual->filhos[idx];
    }
    return atual;
}

bool trie_buscar(const Trie *trie, const char *palavra) {
    const TrieNode *no = navegar(trie, palavra);
    return no != NULL && no->fim_de_palavra;
}

bool trie_existe_prefixo(const Trie *trie, const char *prefixo) {
    return navegar(trie, prefixo) != NULL;
}

/* Remove recursivamente e retorna true se o no atual deve ser podado pelo pai */
static bool remover_rec(Trie *trie, TrieNode *no, const char *palavra, size_t pos, bool *removida) {
    if (!no) return false;

    if (palavra[pos] == '\0') {
        if (!no->fim_de_palavra) return false;
        no->fim_de_palavra = false;
        trie->total_palavras--;
        *removida = true;
        return !tem_filhos(no);
    }

    int idx = char_para_indice((unsigned char)palavra[pos]);
    if (!no->filhos[idx]) return false;

    bool deve_podar_filho = remover_rec(trie, no->filhos[idx], palavra, pos + 1, removida);
    if (deve_podar_filho) {
        free(no->filhos[idx]);
        no->filhos[idx] = NULL;
        trie->total_nos--;
        return !no->fim_de_palavra && !tem_filhos(no);
    }
    return false;
}

bool trie_remover(Trie *trie, const char *palavra) {
    if (!trie || !validar_texto(palavra)) return false;
    bool removida = false;
    remover_rec(trie, trie->raiz, palavra, 0, &removida);
    return removida;
}

static void coletar_palavras_rec(
    const TrieNode *no,
    char *buffer,
    size_t prof,
    bool imprimir,
    size_t *contador
) {
    if (!no) return;

    if (no->fim_de_palavra) {
        buffer[prof] = '\0';
        (*contador)++;
        if (imprimir) {
            printf("  - %s\n", buffer);
        }
    }

    if (prof + 1 >= TRIE_MAX_PALAVRA) return;

    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i]) {
            buffer[prof] = (char)('a' + i);
            coletar_palavras_rec(no->filhos[i], buffer, prof + 1, imprimir, contador);
        }
    }
}

size_t trie_autocompletar(const Trie *trie, const char *prefixo, bool imprimir) {
    const TrieNode *no = navegar(trie, prefixo);
    if (!no) return 0;

    char buffer[TRIE_MAX_PALAVRA];
    size_t len = strlen(prefixo);
    for (size_t i = 0; i < len; i++) {
        buffer[i] = (char)tolower((unsigned char)prefixo[i]);
    }

    size_t contador = 0;
    coletar_palavras_rec(no, buffer, len, imprimir, &contador);
    return contador;
}

void trie_listar_palavras(const Trie *trie) {
    if (!trie || trie->total_palavras == 0) {
        printf("  (nenhuma palavra armazenada)\n");
        return;
    }

    char buffer[TRIE_MAX_PALAVRA];
    size_t contador = 0;
    coletar_palavras_rec(trie->raiz, buffer, 0, true, &contador);
}

static void imprimir_arvore_rec(const TrieNode *no, const char *prefixo_visual, bool ultimo, char letra) {
    printf("%s%s%c%s\n",
           prefixo_visual,
           ultimo ? "`-- " : "|-- ",
           letra,
           no->fim_de_palavra ? " [fim]" : "");

    /* Descobre qual e o ultimo filho valido para desenhar os ramos */
    int ultimo_idx = -1;
    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i]) ultimo_idx = i;
    }
    if (ultimo_idx == -1) return;

    char proximo_prefixo[512];
    snprintf(proximo_prefixo, sizeof(proximo_prefixo), "%s%s",
             prefixo_visual,
             ultimo ? "    " : "|   ");

    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i]) {
            imprimir_arvore_rec(no->filhos[i], proximo_prefixo, i == ultimo_idx, (char)('a' + i));
        }
    }
}

void trie_imprimir_arvore(const Trie *trie) {
    if (!trie || !trie->raiz) return;

    printf("(raiz)\n");
    int ultimo_idx = -1;
    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (trie->raiz->filhos[i]) ultimo_idx = i;
    }

    if (ultimo_idx == -1) {
        printf("`-- (vazia)\n");
        return;
    }

    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (trie->raiz->filhos[i]) {
            imprimir_arvore_rec(trie->raiz->filhos[i], "", i == ultimo_idx, (char)('a' + i));
        }
    }
}

static void estatisticas_rec(const TrieNode *no, size_t prof, size_t *altura, size_t *total_chars) {
    if (!no) return;
    if (prof > *altura) *altura = prof;
    if (no->fim_de_palavra) *total_chars += prof;

    for (int i = 0; i < ALFABETO_TAM; i++) {
        if (no->filhos[i]) {
            estatisticas_rec(no->filhos[i], prof + 1, altura, total_chars);
        }
    }
}

TrieEstatisticas trie_obter_estatisticas(const Trie *trie) {
    TrieEstatisticas est = {0, 0, 0, 0, 0.0};
    if (!trie || !trie->raiz) return est;

    est.total_palavras = trie->total_palavras;
    est.total_nos = trie->total_nos;
    estatisticas_rec(trie->raiz, 0, &est.altura_maxima, &est.total_caracteres);

    size_t nos_caracteres = est.total_nos > 0 ? est.total_nos - 1 : 0;
    if (est.total_caracteres > 0 && est.total_caracteres >= nos_caracteres) {
        est.economia_percentual =
            ((double)(est.total_caracteres - nos_caracteres) / (double)est.total_caracteres) * 100.0;
    }
    return est;
}
