#include "trie.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void carregar_exemplo(Trie *trie) {
    const char *palavras[] = {"gato", "galo", "gama", "pato", "pata"};
    size_t n = sizeof(palavras) / sizeof(palavras[0]);
    for (size_t i = 0; i < n; i++) {
        trie_inserir(trie, palavras[i]);
    }
}

static void executar_testes(void) {
    Trie *t = trie_criar();
    assert(t != NULL);
    assert(t->total_palavras == 0);
    assert(t->total_nos == 1);

    /* Insercao e duplicata */
    assert(trie_inserir(t, "gato"));
    assert(trie_inserir(t, "galo"));
    assert(trie_inserir(t, "gama"));
    assert(trie_inserir(t, "pato"));
    assert(trie_inserir(t, "pata"));
    assert(trie_inserir(t, "GATO")); /* maiuscula duplicada nao deve duplicar contagem */
    assert(!trie_inserir(t, "123")); /* entrada invalida */
    assert(t->total_palavras == 5);
    assert(t->total_nos == 14); /* raiz + 13 nos de caracteres */

    /* Busca exata e prefixo */
    assert(trie_buscar(t, "gato"));
    assert(trie_buscar(t, "Pata"));
    assert(!trie_buscar(t, "ga"));
    assert(trie_existe_prefixo(t, "ga"));
    assert(!trie_existe_prefixo(t, "xyz"));
    assert(trie_autocompletar(t, "ga", false) == 3);
    assert(trie_autocompletar(t, "pat", false) == 2);

    /* Metricas */
    TrieEstatisticas est = trie_obter_estatisticas(t);
    assert(est.total_palavras == 5);
    assert(est.total_nos == 14);
    assert(est.altura_maxima == 4);
    assert(est.total_caracteres == 20);
    assert(est.economia_percentual > 34.9 && est.economia_percentual < 35.1);

    /* Remocao com poda preservando prefixos compartilhados */
    assert(trie_remover(t, "galo"));
    assert(!trie_buscar(t, "galo"));
    assert(trie_buscar(t, "gato"));
    assert(trie_buscar(t, "gama"));
    assert(t->total_palavras == 4);
    assert(t->total_nos == 12); /* 'l' e 'o' de galo podados */

    /* Remocao de palavra inexistente ou apenas prefixo */
    assert(!trie_remover(t, "ga"));
    assert(!trie_remover(t, "inexistente"));

    /* Palavra prefixo de outra */
    assert(trie_inserir(t, "pat"));
    assert(trie_buscar(t, "pat"));
    assert(trie_remover(t, "pat"));
    assert(!trie_buscar(t, "pat"));
    assert(trie_buscar(t, "pato"));
    assert(trie_buscar(t, "pata"));

    trie_limpar(t);
    assert(t->total_palavras == 0);
    assert(t->total_nos == 1);

    trie_destruir(t);
    printf("Todos os testes unitarios da Trie em C passaram com sucesso!\n");
}

static void ler_linha(char *dest, size_t tam) {
    if (fgets(dest, (int)tam, stdin)) {
        dest[strcspn(dest, "\r\n")] = '\0';
    } else {
        dest[0] = '\0';
    }
}

static void mostrar_menu(void) {
    printf("\n=========================================\n");
    printf("        SIMULADOR DE ARVORE TRIE (C)     \n");
    printf("=========================================\n");
    printf(" 1. Inserir palavra (a-z)\n");
    printf(" 2. Buscar palavra exata\n");
    printf(" 3. Autocompletar por prefixo\n");
    printf(" 4. Remover palavra (com poda)\n");
    printf(" 5. Listar palavras ordenadas\n");
    printf(" 6. Visualizar arvore no terminal\n");
    printf(" 7. Exibir metricas\n");
    printf(" 8. Carregar exemplo padrao\n");
    printf(" 9. Limpar arvore\n");
    printf(" 0. Sair\n");
    printf("-----------------------------------------\n");
    printf("Escolha uma opcao: ");
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        executar_testes();
        return 0;
    }

    Trie *trie = trie_criar();
    if (!trie) {
        fprintf(stderr, "Erro ao alocar memoria para a Trie.\n");
        return 1;
    }

    carregar_exemplo(trie);
    printf("Exemplo inicial carregado (gato, galo, gama, pato, pata).\n");

    char entrada[128];
    int opcao = -1;

    while (opcao != 0) {
        mostrar_menu();
        ler_linha(entrada, sizeof(entrada));
        if (sscanf(entrada, "%d", &opcao) != 1) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                printf("Digite a palavra (apenas letras a-z): ");
                ler_linha(entrada, sizeof(entrada));
                if (trie_inserir(trie, entrada)) {
                    printf("Palavra \"%s\" inserida com sucesso.\n", entrada);
                } else {
                    printf("Entrada invalida! Use apenas letras de a-z sem espacos.\n");
                }
                break;

            case 2:
                printf("Digite a palavra para buscar: ");
                ler_linha(entrada, sizeof(entrada));
                if (trie_buscar(trie, entrada)) {
                    printf("Resultado: \"%s\" ENCONTRADA na arvore.\n", entrada);
                } else if (trie_existe_prefixo(trie, entrada)) {
                    printf("Resultado: \"%s\" existe apenas como PREFIXO (nao e palavra completa).\n", entrada);
                } else {
                    printf("Resultado: \"%s\" NAO encontrada.\n", entrada);
                }
                break;

            case 3:
                printf("Digite o prefixo: ");
                ler_linha(entrada, sizeof(entrada));
                printf("Sugestoes para \"%s\":\n", entrada);
                {
                    size_t qtd = trie_autocompletar(trie, entrada, true);
                    if (qtd == 0) {
                        printf("  (nenhuma palavra encontrada com esse prefixo)\n");
                    } else {
                        printf("Total: %zu sugestao(oes).\n", qtd);
                    }
                }
                break;

            case 4:
                printf("Digite a palavra para remover: ");
                ler_linha(entrada, sizeof(entrada));
                if (trie_remover(trie, entrada)) {
                    printf("Palavra \"%s\" removida (nos orfaos podados).\n", entrada);
                } else {
                    printf("Nao foi possivel remover \"%s\" (nao cadastrada).\n", entrada);
                }
                break;

            case 5:
                printf("Palavras armazenadas (ordem lexicografica):\n");
                trie_listar_palavras(trie);
                break;

            case 6:
                printf("\nEstrutura da Arvore Trie:\n");
                trie_imprimir_arvore(trie);
                break;

            case 7: {
                TrieEstatisticas est = trie_obter_estatisticas(trie);
                printf("\nMetricas da Arvore Trie:\n");
                printf("  Palavras cadastradas : %zu\n", est.total_palavras);
                printf("  Nos na Trie (c/ raiz): %zu\n", est.total_nos);
                printf("  Altura maxima        : %zu\n", est.altura_maxima);
                printf("  Letras sem Trie      : %zu\n", est.total_caracteres);
                printf("  Economia de prefixos : %.1f%%\n", est.economia_percentual);
                break;
            }

            case 8:
                trie_limpar(trie);
                carregar_exemplo(trie);
                printf("Exemplo padrao recarregado.\n");
                break;

            case 9:
                trie_limpar(trie);
                printf("Arvore limpa.\n");
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida.\n");
                break;
        }
    }

    trie_destruir(trie);
    return 0;
}
