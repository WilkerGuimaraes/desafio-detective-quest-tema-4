#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para um nó da árvore de pistas (BST)
struct PistaNode {
    char pista[100];            // Conteúdo da pista
    struct PistaNode *esquerda; // Subárvore esquerda
    struct PistaNode *direita;  // Subárvore direita
};

// Estrutura que representa uma sala da mansão
struct Sala {
    char nome[50];              // Nome da sala
    char pista[100];            // Pista encontrada na sala (pode ser vazia)
    struct Sala *esquerda;      // Ponteiro para sala à esquerda
    struct Sala *direita;       // Ponteiro para sala à direita
};

// Protótipos das funções
struct Sala* criarSala(const char* nome, const char* pista);
struct PistaNode* criarNoPista(const char* pista);
struct PistaNode* inserirPista(struct PistaNode* raiz, const char* pista);
void explorarSalasComPistas(struct Sala* raiz, struct PistaNode** arvorePistas);
void exibirPistas(struct PistaNode* raiz);
void liberarArvoreSalas(struct Sala* raiz);
void liberarArvorePistas(struct PistaNode* raiz);
void exibirMapaComPistas(struct Sala* raiz, int nivel);

int main() {
    printf("=== DETECTIVE QUEST - SISTEMA DE COLETA DE PISTAS ===\n");
    printf("Explore a mansao e colete pistas para resolver o misterio!\n\n");
    
    // Criação do mapa da mansão com pistas
    printf("Montando o mapa da mansao com pistas...\n");
    
    // Nível 0: Hall de entrada (raiz) - sem pista
    struct Sala* hall = criarSala("Hall de Entrada", "");
    
    // Nível 1: Salas conectadas ao Hall
    hall->esquerda = criarSala("Sala de Estar", "Livro aberto na pagina 42");
    hall->direita = criarSala("Corredor Principal", "Pingente de ouro no chao");
    
    // Nível 2: Salas conectadas à Sala de Estar
    hall->esquerda->esquerda = criarSala("Biblioteca", "Carta rasgada na lareira");
    hall->esquerda->direita = criarSala("Varanda", "Marcas de lama incomuns");
    
    // Nível 2: Salas conectadas ao Corredor Principal
    hall->direita->esquerda = criarSala("Cozinha", "Faca desaparecida do bloco");
    hall->direita->direita = criarSala("Escritorio", "Computador ainda ligado");
    
    // Nível 3: Salas mais profundas
    hall->esquerda->esquerda->esquerda = criarSala("Sala Secreta", "Cofre aberto e vazio");
    hall->esquerda->direita->direita = criarSala("Jardim de Inverno", "Terra revolvida perto das rosas");
    hall->direita->esquerda->esquerda = criarSala("Despensa", "Garrafa de veneno meio vazia");
    hall->direita->direita->direita = criarSala("Suite Master", "Relogio parado as 3:15");
    
    // Nível 4: Salas finais
    hall->esquerda->esquerda->esquerda->direita = criarSala("Tesouro Escondido", "Diamante faltando na colecao");
    hall->direita->direita->direita->esquerda = criarSala("Banheiro Suite", "Toalha com manchas vermelhas");
    
    printf("Mapa montado com sucesso!\n\n");
    
    // Exibe a estrutura da árvore para referência
    printf("=== MAPA DA MANSAO COM PISTAS ===\n");
    exibirMapaComPistas(hall, 0);
    printf("\n");
    
    // Árvore BST para armazenar pistas coletadas
    struct PistaNode* arvorePistas = NULL;
    
    // Inicia a exploração interativa com coleta de pistas
    explorarSalasComPistas(hall, &arvorePistas);
    
    // Exibe todas as pistas coletadas em ordem alfabética
    printf("\n=== RELATORIO FINAL DE PISTAS ===\n");
    if (arvorePistas == NULL) {
        printf("Nenhuma pista foi coletada.\n");
    } else {
        printf("Pistas coletadas (ordem alfabetica):\n");
        printf("-----------------------------------\n");
        exibirPistas(arvorePistas);
        printf("-----------------------------------\n");
        printf("Total de pistas: Verifique no relatorio acima\n");
    }
    
    // Libera a memória alocada
    liberarArvoreSalas(hall);
    liberarArvorePistas(arvorePistas);
    
    printf("\nCaso encerrado. Boa sorte na investigacao!\n");
    return 0;
}

/**
 * Cria uma nova sala dinamicamente com pista opcional
 * @param nome: nome da sala a ser criada
 * @param pista: pista encontrada na sala (pode ser string vazia)
 * @return: ponteiro para a sala criada
 */
struct Sala* criarSala(const char* nome, const char* pista) {
    struct Sala* novaSala = (struct Sala*)malloc(sizeof(struct Sala));
    
    if (novaSala == NULL) {
        printf("Erro: Falha na alocacao de memoria para sala!\n");
        exit(1);
    }
    
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * Cria um novo nó para a árvore de pistas
 * @param pista: conteúdo da pista a ser armazenada
 * @return: ponteiro para o nó criado
 */
struct PistaNode* criarNoPista(const char* pista) {
    struct PistaNode* novoNo = (struct PistaNode*)malloc(sizeof(struct PistaNode));
    
    if (novoNo == NULL) {
        printf("Erro: Falha na alocacao de memoria para pista!\n");
        exit(1);
    }
    
    strcpy(novoNo->pista, pista);
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    
    return novoNo;
}

/**
 * Insere uma pista na árvore BST em ordem alfabética
 * @param raiz: raiz da árvore de pistas
 * @param pista: pista a ser inserida
 * @return: ponteiro para a raiz da árvore atualizada
 */
struct PistaNode* inserirPista(struct PistaNode* raiz, const char* pista) {
    // Caso base: árvore vazia
    if (raiz == NULL) {
        return criarNoPista(pista);
    }
    
    // Comparação para decidir se vai para esquerda ou direita
    int comparacao = strcmp(pista, raiz->pista);
    
    if (comparacao < 0) {
        // Pista vem antes na ordem alfabética - vai para esquerda
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        // Pista vem depois na ordem alfabética - vai para direita
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    // Se comparacao == 0, a pista já existe (não insere duplicatas)
    
    return raiz;
}

/**
 * Função principal de exploração com coleta de pistas
 * Permite ao jogador navegar pela árvore de salas e coletar pistas
 * @param raiz: ponteiro para a sala atual (inicia no Hall)
 * @param arvorePistas: ponteiro para a árvore BST de pistas
 */
void explorarSalasComPistas(struct Sala* raiz, struct PistaNode** arvorePistas) {
    struct Sala* salaAtual = raiz;
    char escolha;
    int pistasColetadas = 0;
    
    printf("=== INICIANDO EXPLORACAO DETETIVE ===\n");
    printf("Voce esta no: %s\n\n", salaAtual->nome);
    
    // Loop principal de exploração
    while (1) {
        // Verifica se há pista na sala atual e se ainda não foi coletada
        if (strlen(salaAtual->pista) > 0) {
            printf("🔍 PISTA ENCONTRADA: \"%s\"\n", salaAtual->pista);
            
            // Insere a pista na árvore BST
            *arvorePistas = inserirPista(*arvorePistas, salaAtual->pista);
            pistasColetadas++;
            
            // Remove a pista da sala para não coletar novamente
            strcpy(salaAtual->pista, "");
            
            printf("✅ Pista adicionada ao seu caderno!\n\n");
        }
        
        // Exibe opções disponíveis
        printf("Opcoes de exploracao:\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Ir para ESQUERDA -> %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Ir para DIREITA  -> %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair da exploracao e ver relatorio\n");
        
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
                printf("\nExploracao concluida! Coletadas %d pistas.\n", pistasColetadas);
                return;
                
            default:
                printf("\n❌ Opcao invalida! Use 'e', 'd' ou 's'.\n\n");
        }
    }
}

/**
 * Exibe as pistas em ordem alfabética (percurso in-order na BST)
 * @param raiz: raiz da árvore de pistas
 */
void exibirPistas(struct PistaNode* raiz) {
    if (raiz == NULL) {
        return;
    }
    
    // Percurso in-order: esquerda -> raiz -> direita
    exibirPistas(raiz->esquerda);
    printf("• %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

/**
 * Libera toda a memória alocada para a árvore de salas
 * @param raiz: ponteiro para a raiz da árvore
 */
void liberarArvoreSalas(struct Sala* raiz) {
    if (raiz == NULL) {
        return;
    }
    
    liberarArvoreSalas(raiz->esquerda);
    liberarArvoreSalas(raiz->direita);
    free(raiz);
}

/**
 * Libera toda a memória alocada para a árvore de pistas
 * @param raiz: ponteiro para a raiz da árvore
 */
void liberarArvorePistas(struct PistaNode* raiz) {
    if (raiz == NULL) {
        return;
    }
    
    liberarArvorePistas(raiz->esquerda);
    liberarArvorePistas(raiz->direita);
    free(raiz);
}

/**
 * Exibe a estrutura da árvore de salas com pistas
 * @param raiz: ponteiro para a raiz da árvore
 * @param nivel: nível atual na árvore (para indentação)
 */
void exibirMapaComPistas(struct Sala* raiz, int nivel) {
    if (raiz == NULL) {
        return;
    }
    
    // Indentação baseada no nível
    for (int i = 0; i < nivel; i++) {
        printf("  ");
    }
    
    // Exibe a sala atual e sua pista
    if (nivel == 0) {
        printf("🏠 %s", raiz->nome);
    } else {
        printf("🚪 %s", raiz->nome);
    }
    
    // Mostra se tem pista
    if (strlen(raiz->pista) > 0) {
        printf(" [TEM PISTA]");
    }
    printf("\n");
    
    // Recursivamente exibe as subárvores
    exibirMapaComPistas(raiz->esquerda, nivel + 1);
    exibirMapaComPistas(raiz->direita, nivel + 1);
}