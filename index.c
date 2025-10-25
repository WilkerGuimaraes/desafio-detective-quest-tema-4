#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa uma sala da mansão
struct Sala {
    char nome[50];              // Nome da sala
    struct Sala *esquerda;      // Ponteiro para sala à esquerda
    struct Sala *direita;       // Ponteiro para sala à direita
};

// Protótipos das funções
struct Sala* criarSala(const char* nome);
void explorarSalas(struct Sala* raiz);
void liberarArvore(struct Sala* raiz);
void exibirMapa(struct Sala* raiz, int nivel);

int main() {
    printf("=== DETECTIVE QUEST - EXPLORACAO DA MANSAO ===\n");
    printf("Encontre pistas explorando os comodos da mansao!\n\n");
    
    // Criação do mapa da mansão como uma árvore binária
    printf("Montando o mapa da mansao...\n");
    
    // Nível 0: Hall de entrada (raiz)
    struct Sala* hall = criarSala("Hall de Entrada");
    
    // Nível 1: Salas conectadas ao Hall
    hall->esquerda = criarSala("Sala de Estar");
    hall->direita = criarSala("Corredor Principal");
    
    // Nível 2: Salas conectadas à Sala de Estar
    hall->esquerda->esquerda = criarSala("Biblioteca");
    hall->esquerda->direita = criarSala("Varanda");
    
    // Nível 2: Salas conectadas ao Corredor Principal
    hall->direita->esquerda = criarSala("Cozinha");
    hall->direita->direita = criarSala("Escritorio");
    
    // Nível 3: Salas mais profundas
    hall->esquerda->esquerda->esquerda = criarSala("Sala Secreta");
    hall->esquerda->direita->direita = criarSala("Jardim de Inverno");
    hall->direita->esquerda->esquerda = criarSala("Despensa");
    hall->direita->direita->direita = criarSala("Suite Master");
    
    // Nível 4: Salas finais
    hall->esquerda->esquerda->esquerda->direita = criarSala("Tesouro Escondido");
    hall->direita->direita->direita->esquerda = criarSala("Banheiro Suite");
    
    printf("Mapa montado com sucesso!\n\n");
    
    // Exibe a estrutura da árvore para referência
    printf("=== ESTRUTURA DA MANSAO ===\n");
    exibirMapa(hall, 0);
    printf("\n");
    
    // Inicia a exploração interativa
    explorarSalas(hall);
    
    // Libera a memória alocada
    liberarArvore(hall);
    
    printf("\nObrigado por jogar Detective Quest!\n");
    return 0;
}

/**
 * Cria uma nova sala dinamicamente
 * @param nome: nome da sala a ser criada
 * @return: ponteiro para a sala criada
 */
struct Sala* criarSala(const char* nome) {
    // Aloca memória para a nova sala
    struct Sala* novaSala = (struct Sala*)malloc(sizeof(struct Sala));
    
    if (novaSala == NULL) {
        printf("Erro: Falha na alocacao de memoria!\n");
        exit(1);
    }
    
    // Copia o nome para a sala
    strcpy(novaSala->nome, nome);
    
    // Inicializa os ponteiros como NULL
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * Função principal de exploração da mansão
 * Permite ao jogador navegar pela árvore de salas
 * @param raiz: ponteiro para a sala atual (inicia no Hall)
 */
void explorarSalas(struct Sala* raiz) {
    struct Sala* salaAtual = raiz;
    char escolha;
    
    printf("=== INICIANDO EXPLORACAO ===\n");
    printf("Voce esta no: %s\n\n", salaAtual->nome);
    
    // Loop principal de exploração
    while (1) {
        // Verifica se chegou a uma sala sem saídas (nó folha)
        if (salaAtual->esquerda == NULL && salaAtual->direita == NULL) {
            printf("\n🎯 VOCE CHEGOU A UM COMODO FINAL: %s\n", salaAtual->nome);
            printf("Esta sala nao tem saidas. Exploracao concluida!\n");
            break;
        }
        
        // Exibe opções disponíveis
        printf("Opcoes de exploracao:\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Ir para ESQUERDA -> %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Ir para DIREITA  -> %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair da exploracao\n");
        
        // Obtém a escolha do jogador
        printf("\nPara onde deseja ir? ");
        scanf(" %c", &escolha);
        
        // Processa a escolha
        switch(escolha) {
            case 'e':
            case 'E':
                if (salaAtual->esquerda != NULL) {
                    salaAtual = salaAtual->esquerda;
                    printf("\n>>> Voce entrou na: %s\n\n", salaAtual->nome);
                } else {
                    printf("\n❌ Nao ha sala a esquerda!\n\n");
                }
                break;
                
            case 'd':
            case 'D':
                if (salaAtual->direita != NULL) {
                    salaAtual = salaAtual->direita;
                    printf("\n>>> Voce entrou na: %s\n\n", salaAtual->nome);
                } else {
                    printf("\n❌ Nao ha sala a direita!\n\n");
                }
                break;
                
            case 's':
            case 'S':
                printf("\nSaindo da exploracao...\n");
                return;
                
            default:
                printf("\n❌ Opcao invalida! Use 'e', 'd' ou 's'.\n\n");
        }
    }
}

/**
 * Libera toda a memória alocada para a árvore
 * @param raiz: ponteiro para a raiz da árvore
 */
void liberarArvore(struct Sala* raiz) {
    if (raiz == NULL) {
        return;
    }
    
    // Libera recursivamente as subárvores
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    
    // Libera o nó atual
    free(raiz);
}

/**
 * Exibe a estrutura da árvore de forma hierárquica
 * @param raiz: ponteiro para a raiz da árvore
 * @param nivel: nível atual na árvore (para indentação)
 */
void exibirMapa(struct Sala* raiz, int nivel) {
    if (raiz == NULL) {
        return;
    }
    
    // Indentação baseada no nível
    for (int i = 0; i < nivel; i++) {
        printf("  ");
    }
    
    // Exibe a sala atual
    if (nivel == 0) {
        printf("🏠 %s (Raiz)\n", raiz->nome);
    } else {
        printf("🚪 %s\n", raiz->nome);
    }
    
    // Recursivamente exibe as subárvores
    exibirMapa(raiz->esquerda, nivel + 1);
    exibirMapa(raiz->direita, nivel + 1);
}