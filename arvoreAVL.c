#include <stdio.h>

typedef struct No {
  char dado;
  int altura;
  struct No *esq;
  struct No *dir;
} No;

No *rotacaoDireita(No *y);
No *rotacaoEsquerda(No *x);

// Função para criar um raizvo nó
No *criarNo(char valor) {
  No *novoNo = (No *)malloc(sizeof(No));
  if (novoNo == NULL) {
    printf("Erro ao alocar memória.\n");
    exit(1);
  }
  novoNo->dado = valor;
  novoNo->esq = NULL;
  novoNo->dir = NULL;
  novoNo->altura = 0;
  return novoNo;
}

// Função para obter a altura de um nó
int altura(No *n) {
  if (n == NULL) {
    return 0;
  }
  return n->altura;
}

// Função p/ obter o fator de balanceamento do nó
int fatorBalanco(No *n) {
  if (n == NULL) {
    return 0;
  }
  return altura(n->esq) - altura(n->dir);
}

// Função para inserir um valor na árvore binária
No *inserirValor(No *raiz, char valor) {
  if (raiz == NULL) {
    return criarNo(valor);
  }
  if (valor < raiz->dado) {
    raiz->esq = inserirValor(raiz->esq, valor);
  } else {
    raiz->dir = inserirValor(raiz->dir, valor);
  }

      // Atualiza a altura do nó atual
      raiz->altura =
      1 + (altura(raiz->esq) > altura(raiz->dir) ? altura(raiz->esq)
                                                 : altura(raiz->dir));

  // Verifica o fator de balanceamento e
  // realiza as rotações se necessário
  int balanco = fatorBalanco(raiz);

  // Rotação Simples à Direita
  if (balanco > 1 && valor < raiz->esq->dado) {
    return rotacaoDireita(raiz);
  }

  // Rotação Simples à Esquerda
  if (balanco < -1 && valor > raiz->dir->dado) {
    return rotacaoEsquerda(raiz);
  }

  // Rotação Dupla à Esquerda
  if (balanco > 1 && valor > raiz->esq->dado) {
    raiz->esq = rotacaoEsquerda(raiz->esq);
    return rotacaoDireita(raiz);
  }

  // Rotação Dupla à Direita
  if (balanco < -1 && valor < raiz->dir->dado) {
    raiz->dir = rotacaoDireita(raiz->dir);
    return rotacaoEsquerda(raiz);
  }
  return raiz;
}

// Função para exibir a árvore de forma organizada
void imprimirArvore(No *raiz, int espaco) {
  if (raiz == NULL) {
    return;
  }
  espaco += 5;
  // Imprime a subárvore direita primeiro
  imprimirArvore(raiz->dir, espaco);
  // Imprime o nó atual com o deslocamento apropriado
  printf("\n");
  for (int i = 5; i < espaco; i++) {
    printf(" ");
  }
  printf("%c\n", raiz->dado);
  // Imprime a subárvore esquerda
  imprimirArvore(raiz->esq, espaco);
}

// Função para encontrar o nó com o meraizr valor
No *encontrarMinimo(No *raiz) {
  No *atual = raiz;
  for (; atual->esq != NULL; atual = atual->esq)
    ;
  return atual;
}

// Função rotação simples à direita
No *rotacaoDireita(No *y) {
  No *x = y->esq;
  No *T2 = x->dir;

  // Rotação
  x->dir = y;
  y->esq = T2;

  // Atualizar alturas
  y->altura =
      1 + (altura(y->esq) > altura(y->dir) ? altura(y->esq) : altura(y->dir));
  x->altura =
      1 + (altura(x->esq) > altura(x->dir) ? altura(x->esq) : altura(x->dir));

  // Retorna nova raiz
  return x;
}

// Função para realizar uma rotação simples à esquerda
No *rotacaoEsquerda(No *x) {
  No *y = x->dir;
  No *T2 = y->esq;

  // Rotação
  y->esq = x;
  x->dir = T2;

  // Atualizar alturas
  x->altura =
      1 + (altura(x->esq) > altura(x->dir) ? altura(x->esq) : altura(x->dir));
  y->altura =
      1 + (altura(y->esq) > altura(y->dir) ? altura(y->esq) : altura(y->dir));

  // Retorna nova raiz
  return y;
}

int main() {
  No *raiz = NULL;
  char valores[] = {'F', 'D', 'E', 'B', 'A', 'C', 'G', 'I', 'H'};
  int n = sizeof(valores) / sizeof(valores[0]);
  // Inserção de valores predefinidos na árvore
  for (int i = 0; i < n; i++) {
    raiz = inserirValor(raiz, valores[i]);
    printf("\nNó adicionado: %c\n", valores[i]);
    imprimirArvore(raiz, 0);
  }
  return 0;
}
