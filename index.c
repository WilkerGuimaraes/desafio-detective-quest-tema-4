#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_HASH 10
#define MAX_PISTAS 20

// Estrutura para um nó da árvore de pistas (BST)
struct PistaNode {
    char pista[100];            // Conteúdo da pista
    struct PistaNode *esquerda; // Subárvore esquerda
    struct PistaNode *direita;  // Subárvore direita
};

// Estrutura para um item da tabela hash
struct HashItem {
    char pista[100];            // Chave: pista
    char suspeito[50];          // Valor: suspeito
    struct HashItem *proximo;   // Encadeamento para colisões
};

// Estrutura que representa uma sala da mansão
struct Sala {
    char nome[50];              // Nome da sala
    char pista[100];            // Pista encontrada na sala
    struct Sala *esquerda;      // Ponteiro para sala à esquerda
    struct Sala *direita;       // Ponteiro para sala à direita
};

// Tabela hash global para associação pista->suspeito
struct HashItem* tabelaHash[TAMANHO_HASH];

// Protótipos das funções
struct Sala* criarSala(const char* nome, const char* pista);
struct PistaNode* criarNoPista(const char* pista);
struct HashItem* criarItemHash(const char* pista, const char* suspeito);
void inicializarTabelaHash();
unsigned int hash(const char* chave);
void inserirNaHash(const char* pista, const char* suspeito);
char* encontrarSuspeito(const char* pista);
struct PistaNode* inserirPista(struct PistaNode* raiz, const char* pista);
void explorarSalas(struct Sala* raiz, struct PistaNode** arvorePistas);
void exibirPistas(struct PistaNode* raiz);
void verificarSuspeitoFinal(struct PistaNode* arvorePistas);
int contarPistasPorSuspeito(struct PistaNode* raiz, const char* suspeito);
void liberarArvoreSalas(struct Sala* raiz);
void liberarArvorePistas(struct PistaNode* raiz);
void liberarTabelaHash();

int main() {
    printf("=== DETECTIVE QUEST - SISTEMA INVESTIGATIVO COMPLETO ===\n");
    printf("Explore, colete pistas e descubra o culpado!\n\n");
    
    // Inicializa a tabela hash
    inicializarTabelaHash();
    
    // Preenche a tabela hash com associações pista->suspeito
    printf("Inicializando banco de dados de investigacao...\n");
    inserirNaHash("Livro aberto na pagina 42", "Professor Almeida");
    inserirNaHash("Pingente de ouro no chao", "Sra. Vanderbilt");
    inserirNaHash("Carta rasgada na lareira", "Mordomo James");
    inserirNaHash("Marcas de lama incomuns", "Jardineiro Carlos");
    inserirNaHash("Faca desaparecida do bloco", "Chef Antonio");
    inserirNaHash("Computador ainda ligado", "Professor Almeida");
    inserirNaHash("Cofre aberto e vazio", "Sra. Vanderbilt");
    inserirNaHash("Terra revolvida perto das rosas", "Jardineiro Carlos");
    inserirNaHash("Garrafa de veneno meio vazia", "Mordomo James");
    inserirNaHash("Relogio parado as 3:15", "Chef Antonio");
    inserirNaHash("Diamante faltando na colecao", "Sra. Vanderbilt");
    inserirNaHash("Toalha com manchas vermelhas", "Mordomo James");
    printf("Banco de dados carregado com sucesso!\n\n");
    
    // Criação do mapa da mansão com pistas
    printf("Montando o mapa da mansao...\n");
    
    // Nível 0: Hall de entrada (raiz)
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
    
    // Árvore BST para armazenar pistas coletadas
    struct PistaNode* arvorePistas = NULL;
    
    // Inicia a exploração interativa
    explorarSalas(hall, &arvorePistas);
    
    // Fase final: acusação e verificação
    verificarSuspeitoFinal(arvorePistas);
    
    // Libera a memória alocada
    liberarArvoreSalas(hall);
    liberarArvorePistas(arvorePistas);
    liberarTabelaHash();
    
    printf("\nCaso encerrado. A justica foi servida!\n");
    return 0;
}

/**
 * Cria uma nova sala dinamicamente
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
 * Cria um novo item para a tabela hash
 */
struct HashItem* criarItemHash(const char* pista, const char* suspeito) {
    struct HashItem* novoItem = (struct HashItem*)malloc(sizeof(struct HashItem));
    
    if (novoItem == NULL) {
        printf("Erro: Falha na alocacao de memoria para item hash!\n");
        exit(1);
    }
    
    strcpy(novoItem->pista, pista);
    strcpy(novoItem->suspeito, suspeito);
    novoItem->proximo = NULL;
    
    return novoItem;
}

/**
 * Inicializa a tabela hash com valores NULL
 */
void inicializarTabelaHash() {
    for (int i = 0; i < TAMANHO_HASH; i++) {
        tabelaHash[i] = NULL;
    }
}

/**
 * Função hash simples baseada no primeiro caractere
 */
unsigned int hash(const char* chave) {
    unsigned int valor = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        valor += chave[i];
    }
    return valor % TAMANHO_HASH;
}

/**
 * Insere uma associação pista->suspeito na tabela hash
 */
void inserirNaHash(const char* pista, const char* suspeito) {
    unsigned int indice = hash(pista);
    struct HashItem* novoItem = criarItemHash(pista, suspeito);
    
    // Inserção no início da lista encadeada
    novoItem->proximo = tabelaHash[indice];
    tabelaHash[indice] = novoItem;
}

/**
 * Encontra o suspeito associado a uma pista na tabela hash
 * @return: nome do suspeito ou NULL se não encontrado
 */
char* encontrarSuspeito(const char* pista) {
    unsigned int indice = hash(pista);
    struct HashItem* atual = tabelaHash[indice];
    
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->proximo;
    }
    
    return NULL; // Pista não encontrada
}

/**
 * Insere uma pista na árvore BST em ordem alfabética
 */
struct PistaNode* inserirPista(struct PistaNode* raiz, const char* pista) {
    if (raiz == NULL) {
        return criarNoPista(pista);
    }
    
    int comparacao = strcmp(pista, raiz->pista);
    
    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    
    return raiz;
}

/**
 * Função principal de exploração com coleta de pistas
 */
void explorarSalas(struct Sala* raiz, struct PistaNode** arvorePistas) {
    struct Sala* salaAtual = raiz;
    char escolha;
    int pistasColetadas = 0;
    
    printf("=== INICIANDO INVESTIGACAO ===\n");
    printf("Voce esta no: %s\n\n", salaAtual->nome);
    
    while (1) {
        // Verifica se há pista na sala atual
        if (strlen(salaAtual->pista) > 0) {
            printf("🔍 PISTA ENCONTRADA: \"%s\"\n", salaAtual->pista);
            
            // Consulta o suspeito associado à pista
            char* suspeito = encontrarSuspeito(salaAtual->pista);
            if (suspeito != NULL) {
                printf("📋 ASSOCIACAO: Esta pista aponta para -> %s\n", suspeito);
            }
            
            // Insere a pista na árvore BST
            *arvorePistas = inserirPista(*arvorePistas, salaAtual->pista);
            pistasColetadas++;
            
            // Remove a pista da sala para não coletar novamente
            strcpy(salaAtual->pista, "");
            
            printf("✅ Pista registrada no caderno!\n\n");
        }
        
        // Exibe opções de navegação
        printf("Opcoes de exploracao:\n");
        if (salaAtual->esquerda != NULL) {
            printf("  [e] Ir para ESQUERDA -> %s\n", salaAtual->esquerda->nome);
        }
        if (salaAtual->direita != NULL) {
            printf("  [d] Ir para DIREITA  -> %s\n", salaAtual->direita->nome);
        }
        printf("  [s] Sair da exploracao e fazer acusacao\n");
        
        printf("\nPara onde deseja ir? ");
        scanf(" %c", &escolha);
        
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
                printf("\n🚨 Investigacao concluida! Coletadas %d pistas.\n", pistasColetadas);
                return;
                
            default:
                printf("\n❌ Opcao invalida! Use 'e', 'd' ou 's'.\n\n");
        }
    }
}

/**
 * Exibe as pistas em ordem alfabética
 */
void exibirPistas(struct PistaNode* raiz) {
    if (raiz == NULL) {
        return;
    }
    
    exibirPistas(raiz->esquerda);
    printf("• %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

/**
 * Conta quantas pistas apontam para um suspeito específico
 */
int contarPistasPorSuspeito(struct PistaNode* raiz, const char* suspeito) {
    if (raiz == NULL) {
        return 0;
    }
    
    int count = 0;
    
    // Verifica a pista atual
    char* suspeitoAtual = encontrarSuspeito(raiz->pista);
    if (suspeitoAtual != NULL && strcmp(suspeitoAtual, suspeito) == 0) {
        count++;
    }
    
    // Soma as contagens das subárvores
    count += contarPistasPorSuspeito(raiz->esquerda, suspeito);
    count += contarPistasPorSuspeito(raiz->direita, suspeito);
    
    return count;
}

/**
 * Fase final: acusação e verificação do culpado
 */
void verificarSuspeitoFinal(struct PistaNode* arvorePistas) {
    if (arvorePistas == NULL) {
        printf("\n❌ Nenhuma pista coletada! Nao e possivel fazer uma acusacao.\n");
        return;
    }
    
    printf("\n=== FASE DE ACUSACAO ===\n");
    printf("Pistas coletadas (ordem alfabetica):\n");
    printf("-----------------------------------\n");
    exibirPistas(arvorePistas);
    printf("-----------------------------------\n");
    
    // Lista de suspeitos possíveis
    printf("\n🎭 LISTA DE SUSPEITOS:\n");
    printf("1. Professor Almeida\n");
    printf("2. Sra. Vanderbilt\n");
    printf("3. Mordomo James\n");
    printf("4. Jardineiro Carlos\n");
    printf("5. Chef Antonio\n");
    
    char suspeitoEscolhido[50];
    printf("\n🔎 Digite o nome completo do suspeito que voce acusa: ");
    getchar(); // Limpa o buffer
    fgets(suspeitoEscolhido, 50, stdin);
    suspeitoEscolhido[strcspn(suspeitoEscolhido, "\n")] = 0; // Remove \n
    
    // Verifica se há pelo menos 2 pistas apontando para o suspeito
    int pistasConfirmatorias = contarPistasPorSuspeito(arvorePistas, suspeitoEscolhido);
    
    printf("\n=== VERIFICACAO DE EVIDENCIAS ===\n");
    printf("Suspeito acusado: %s\n", suspeitoEscolhido);
    printf("Pistas confirmatorias encontradas: %d\n", pistasConfirmatorias);
    
    if (pistasConfirmatorias >= 2) {
        printf("\n🎉 PARABENS! ACUSACAO BEM SUCEDIDA!\n");
        printf("Voce reuniu evidencias suficientes para incriminar %s!\n", suspeitoEscolhido);
        printf("A policia foi acionada para efetuar a prisao.\n");
    } else {
        printf("\n❌ ACUSACAO INSUFICIENTE!\n");
        printf("Voce nao reuniu evidencias suficientes contra %s.\n", suspeitoEscolhido);
        printf("Necessario pelo menos 2 pistas confirmatorias. Voce tinha apenas %d.\n", pistasConfirmatorias);
        printf("O verdadeiro culpado escapou da justica...\n");
    }
}

/**
 * Libera a memória das estruturas
 */
void liberarArvoreSalas(struct Sala* raiz) {
    if (raiz == NULL) return;
    liberarArvoreSalas(raiz->esquerda);
    liberarArvoreSalas(raiz->direita);
    free(raiz);
}

void liberarArvorePistas(struct PistaNode* raiz) {
    if (raiz == NULL) return;
    liberarArvorePistas(raiz->esquerda);
    liberarArvorePistas(raiz->direita);
    free(raiz);
}

void liberarTabelaHash() {
    for (int i = 0; i < TAMANHO_HASH; i++) {
        struct HashItem* atual = tabelaHash[i];
        while (atual != NULL) {
            struct HashItem* proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
    }
}