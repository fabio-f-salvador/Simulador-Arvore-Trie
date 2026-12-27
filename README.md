<div align="center">

# 🌳 Simulador de Árvore Trie

**Visualizador interativo, animado e autocontido de Árvore Trie (Árvore de Prefixos) desenvolvido em HTML, CSS e JavaScript puro.**

[![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white)](https://developer.mozilla.org/pt-BR/docs/Web/HTML)
[![CSS3](https://img.shields.io/badge/CSS3-1572B6?style=for-the-badge&logo=css3&logoColor=white)](https://developer.mozilla.org/pt-BR/docs/Web/CSS)
[![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)](https://developer.mozilla.org/pt-BR/docs/Web/JavaScript)
[![Zero Dependencies](https://img.shields.io/badge/Dependências-Zero-228653?style=for-the-badge)](#como-usar)
[![Licença MIT](https://img.shields.io/badge/Licença-MIT-9b123b?style=for-the-badge)](#licença)

[Sobre](#-sobre-o-projeto) •
[Preview](#-preview-da-interface) •
[Funcionalidades](#-funcionalidades) •
[Como funciona](#-como-funciona-uma-árvore-trie) •
[Complexidade](#-análise-de-complexidade) •
[Como usar](#-como-usar) •
[Publicar no GitHub Pages](#-publicar-no-github-pages)

</div>

---

## 🖼️ Preview da Interface

<div align="center">
  <img src="./assets/interface.svg" alt="Preview da interface do Simulador de Árvore Trie" width="100%" />
</div>

---

## 📖 Sobre o Projeto

O **Simulador de Árvore Trie** é uma ferramenta educacional interativa que permite explorar, passo a passo, como uma **Trie** (também conhecida como *Árvore de Prefixos*) armazena palavras compartilhando prefixos comuns na memória.

Todo o projeto vive em um único arquivo [`index.html`](./index.html) **sem nenhuma dependência externa**, pronto para ser aberto diretamente no navegador, hospedado no GitHub Pages ou embutido via `<iframe>` em plataformas de ensino (com ajuste automático de altura).

---

## ✨ Funcionalidades

### 🔎 Operações da Estrutura de Dados
- **Inserção individual ou em lote**: adicione uma palavra por vez ou várias separadas por vírgula/espaço (ex.: `casa, casar, caso, cama`), com suporte completo a caracteres acentuados em português (`pt-BR`).
- **Busca exata**: percorre a árvore destacando nós e arestas visitadas, diferenciando palavras completas (`✓`) de meros prefixos.
- **Busca por prefixo (Autocomplete)**: localiza o nó do prefixo, destaca toda a subárvore alcançável em azul e realça todas as palavras correspondentes.
- **Remoção com poda visual**: remove a marcação de fim de palavra (`✓`) e elimina apenas os nós órfãos de baixo para cima, preservando prefixos compartilhados.
- **Desfazer (`Undo`)**: histórico de até 30 estados para reverter qualquer alteração instantaneamente.

### 🎓 Recursos Didáticos
- **Pseudocódigo sincronizado ao vivo**: acompanha e destaca linha por linha o algoritmo em execução (`inserir`, `buscar`, `buscarPrefixo`, `remover`).
- **Modo Passo a Passo & Controle de Velocidade**: escolha entre *Lento*, *Normal*, *Rápido*, *Direto* ou avance manualmente cada etapa com o botão **Próximo →**.
- **Métricas em tempo real**: acompanhe quantidade de palavras, total de nós (incluindo a raiz `ε`), altura máxima e **porcentagem de economia de memória** obtida pelo compartilhamento de prefixos.
- **Histórico de operações**: registro das ações realizadas com contagem de nós criados, podados ou resultados encontrados.

### 🎨 Visualização e Interatividade
- **Animações fluidas em 60 fps**: nós circulares limpos e curvas Bézier em SVG sincronizadas durante inserções e podas.
- **Zoom, Pan e Exportação SVG**: arraste o quadro para navegar, aproxime/afaste com precisão, centralize a árvore com um clique e exporte a visualização como arquivo `.svg`.
- **Inspeção interativa**: passe o mouse sobre qualquer nó para ver prefixo acumulado, profundidade, quantidade de filhos e palavras na subárvore; clique em um nó para destacar seu prefixo.
- **Chips clicáveis & Autocomplete ao vivo**: sugestões dinâmicas enquanto você digita e lista de palavras interativa (clique para buscar ou no `×` para remover).
- **Tema Claro e Escuro**: alternância instantânea com preferência salva no `localStorage`.

---

## 🌿 Como funciona uma Árvore Trie

Diferente de árvores binárias de busca que comparam chaves inteiras em cada nó, uma **Trie** armazena **um caractere por nível**. Palavras com o mesmo início compartilham o mesmo caminho a partir da raiz (`ε`):

```mermaid
graph TD
    R(("ε (raiz)")) --> G(("g"))
    R --> P(("p"))

    G --> GA(("a"))
    GA --> GAT(("t"))
    GAT --> GATO(("o ✓"))
    GA --> GAL(("l"))
    GAL --> GALO(("o ✓"))

    P --> PA(("a"))
    PA --> PAT(("t"))
    PAT --> PATO(("o ✓"))
    PAT --> PATA(("a ✓"))

    style R fill:#9b123b,color:#fff,stroke:#9b123b
    style GATO fill:#228653,color:#fff,stroke:#228653
    style GALO fill:#228653,color:#fff,stroke:#228653
    style PATO fill:#228653,color:#fff,stroke:#228653
    style PATA fill:#228653,color:#fff,stroke:#228653
```

> **Exemplo acima (`gato`, `galo`, `pato`, `pata`)**: juntas essas 4 palavras possuem **16 letras**, mas a Trie precisa de apenas **10 nós de caracteres** — uma economia imediata de **38%** pelo compartilhamento dos prefixos `ga` e `pat`.

---

## 📊 Análise de Complexidade

Considere:
- **`m`** = comprimento da palavra ou prefixo consultado
- **`k`** = número total de caracteres nas palavras retornadas pelo prefixo
- **`N`** = soma dos comprimentos de todas as palavras inseridas (pior caso, sem prefixos em comum)

| Operação | Complexidade de Tempo | Observação |
| :--- | :---: | :--- |
| **Inserção** | `O(m)` | Cria ou percorre exatamente um nó por letra |
| **Busca Exata** | `O(m)` | Independente do número total de palavras na Trie |
| **Busca por Prefixo** | `O(m + k)` | `O(m)` até o prefixo + travessia da subárvore |
| **Remoção** | `O(m)` | Desmarca o terminal e poda nós órfãos no caminho de volta |
| **Espaço** | `O(N)` | Reduzido proporcionalmente ao compartilhamento de prefixos |

---

## 🚀 Como Usar

### Opção 1 — Abrir direto no navegador (mais simples)
1. Faça o download ou clone este repositório:
   ```bash
   git clone https://github.com/fabio-f-salvador/Simulador-Arvore-Trie.git
   cd Simulador-Arvore-Trie
   ```
2. Abra o arquivo `index.html` com um duplo clique no seu navegador favorito.

### Opção 2 — Executar com servidor local (opcional)
```bash
# Usando Python 3
python -m http.server 8000

# Ou usando Node.js (npx)
npx serve .
```
Depois, acesse `http://localhost:8000`.

---

## ⌨️ Atalhos e Interações

| Ação / Atalho | O que faz |
| :--- | :--- |
| `Enter` no campo de texto | Insere a(s) palavra(s) digitada(s) |
| `Ctrl + Scroll` no canvas | Aplica zoom no ponto do cursor |
| Arrastar o canvas | Move a visualização da árvore (*pan*) |
| Passar o mouse em um nó | Exibe tooltip com prefixo, profundidade, filhos e palavras abaixo |
| Clicar em um nó | Executa busca por prefixo a partir daquele nó |
| Clicar em um chip de palavra | Executa a busca animada da palavra |
| Clicar no `×` do chip | Remove a palavra com animação de poda |
| `→` ou `Espaço` (no modo passo a passo) | Avança para o próximo passo do algoritmo |
