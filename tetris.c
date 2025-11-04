#include <stdio.h>
#include <stdlib.h> // Para rand(), srand() e system()
#include <time.h>   // Para time()
#include <locale.h> // Para acentuação em português

// --- Definições Globais e Constantes ---

#define TAM_FILA 5  // Tamanho fixo da fila
#define MAX_PILHA 3 // Capacidade máxima da pilha

// Variável global para garantir IDs únicos
int proximoId = 0;

// --- Estrutura das Peças ---

/**
 * @brief Define a estrutura de uma Peça.
 * Cada peça tem um nome (tipo) e um ID único.
 */
typedef struct {
    char nome;
    int id;
} Peca;

// --- Estrutura da Pilha Linear (Stack) ---

/**
 * @brief Define a Pilha (LIFO - Last In, First Out).
 * Usamos uma implementação linear baseada em array.
 */
typedef struct {
    Peca itens[MAX_PILHA];
    int topo; // Indica o índice do elemento no topo. -1 se vazia.
} Pilha;

/**
 * @brief Define a Fila Circular (FIFO - First In, First Out).
 * Usamos uma implementação circular baseada em array para otimizar espaço.
 */
typedef struct {
    Peca itens[TAM_FILA];
    int inicio;   // Índice do primeiro elemento
    int fim;      // Índice da próxima posição livre
    int contador; // Número de elementos atualmente na fila
} Fila;

// --- Protótipos das Funções (Interface) ---

// Funções utilitárias
void limparTela();
void pausar();

// Funções da Peça
Peca gerarPeca();

// Funções da Pilha
void inicializarPilha(Pilha *p);
int isPilhaVazia(Pilha *p);
int isPilhaCheia(Pilha *p);
int push(Pilha *p, Peca peca); // Empilhar
int pop(Pilha *p, Peca *peca); // Desempilhar

// Funções da Fila
void inicializarFila(Fila *f);
int isFilaVazia(Fila *f);
int isFilaCheia(Fila *f);
int enqueue(Fila *f, Peca peca); // Enfileirar
int dequeue(Fila *f, Peca *peca); // Desenfileirar

// Funções do Jogo (Lógica Principal)
void reabastecerFila(Fila *f);
void exibirEstado(Fila *f, Pilha *p);
void exibirMenu();

// --- Implementação das Funções ---

/**
 * @brief Limpa o console (compatível com Windows e Unix).
 */
void limparTela() {
    system("cls || clear");
}

/**
 * @brief Pausa o programa até o usuário pressionar Enter.
 */
void pausar() {
    printf("\nPressione Enter para continuar...");
    // Limpa o buffer de entrada (consome o '\n' pendente)
    while (getchar() != '\n'); 
    getchar(); // Espera pelo Enter
}

/**
 * @brief Gera uma nova peça com tipo aleatório e ID sequencial.
 */
Peca gerarPeca() {
    Peca p;
    char tipos[] = "IOTL"; // Tipos de peças possíveis
    p.nome = tipos[rand() % 4]; // Sorteia um dos 4 tipos
    p.id = proximoId++;         // Atribui o ID global e incrementa
    return p;
}

// --- Funções da Pilha ---

/**
 * @brief Inicializa a pilha definindo o topo como -1 (vazia).
 */
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

/**
 * @brief Verifica se a pilha está vazia.
 * @return 1 (true) se vazia, 0 (false) caso contrário.
 */
int isPilhaVazia(Pilha *p) {
    return p->topo == -1;
}

/**
 * @brief Verifica se a pilha está cheia.
 * @return 1 (true) se cheia, 0 (false) caso contrário.
 */
int isPilhaCheia(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

/**
 * @brief Adiciona uma peça ao topo da pilha (push).
 * @param p Ponteiro para a pilha.
 * @param peca Peça a ser adicionada.
 * @return 1 (sucesso) ou 0 (falha - pilha cheia).
 */
int push(Pilha *p, Peca peca) {
    if (isPilhaCheia(p)) {
        return 0; // Falha: Pilha cheia
    }
    p->topo++;
    p->itens[p->topo] = peca;
    return 1; // Sucesso
}

/**
 * @brief Remove uma peça do topo da pilha (pop).
 * @param p Ponteiro para a pilha.
 * @param peca Ponteiro para onde a peça removida será armazenada.
 * @return 1 (sucesso) ou 0 (falha - pilha vazia).
 */
int pop(Pilha *p, Peca *peca) {
    if (isPilhaVazia(p)) {
        return 0; // Falha: Pilha vazia
    }
    *peca = p->itens[p->topo];
    p->topo--;
    return 1; // Sucesso
}

// --- Funções da Fila Circular ---

/**
 * @brief Inicializa a fila circular.
 */
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->contador = 0;
}

/**
 * @brief Verifica se a fila está vazia.
 */
int isFilaVazia(Fila *f) {
    return f->contador == 0;
}

/**
 * @brief Verifica se a fila está cheia.
 */
int isFilaCheia(Fila *f) {
    return f->contador == TAM_FILA;
}

/**
 * @brief Adiciona uma peça ao final da fila (enqueue).
 * @param f Ponteiro para a fila.
 * @param peca Peça a ser adicionada.
 * @return 1 (sucesso) ou 0 (falha - fila cheia).
 */
int enqueue(Fila *f, Peca peca) {
    if (isFilaCheia(f)) {
        return 0; // Falha: Fila cheia
    }
    f->itens[f->fim] = peca;
    f->fim = (f->fim + 1) % TAM_FILA; // Lógica circular
    f->contador++;
    return 1; // Sucesso
}

/**
 * @brief Remove uma peça do início da fila (dequeue).
 * @param f Ponteiro para a fila.
 * @param peca Ponteiro para onde a peça removida será armazenada.
 * @return 1 (sucesso) ou 0 (falha - fila vazia).
 */
int dequeue(Fila *f, Peca *peca) {
    if (isFilaVazia(f)) {
        return 0; // Falha: Fila vazia
    }
    *peca = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA; // Lógica circular
    f->contador--;
    return 1; // Sucesso
}

// --- Funções do Jogo ---

/**
 * @brief Garante que a fila esteja sempre cheia, se possível.
 * Esta função é chamada após qualquer remoção da fila.
 */
void reabastecerFila(Fila *f) {
    while (!isFilaCheia(f)) {
        enqueue(f, gerarPeca());
    }
}

/**
 * @brief Exibe o estado atual da Fila e da Pilha.
 */
void exibirEstado(Fila *f, Pilha *p) {
    printf("--- Estado Atual ---\n\n");

    // Exibe a Fila (do início para o fim)
    printf("Fila de peças:   ");
    if (isFilaVazia(f)) {
        printf("(Vazia)");
    } else {
        int i = f->inicio;
        for (int c = 0; c < f->contador; c++) {
            printf("[%c %d] ", f->itens[i].nome, f->itens[i].id);
            i = (i + 1) % TAM_FILA; // Move o índice circularmente
        }
    }
    printf("\n");

    // Exibe a Pilha (do topo para a base)
    printf("Pilha de reserva (Topo -> base): ");
    if (isPilhaVazia(p)) {
        printf("(Vazia)");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
        }
    }
    printf("\n\n--------------------\n");
}

/**
 * @brief Exibe o menu de opções do jogador.
 */
void exibirMenu() {
    printf("Opções disponíveis:\n");
    printf("1. Jogar peça da frente da fila\n");
    printf("2. Enviar peça da fila para a pilha de reserva\n");
    printf("3. Usar peça da pilha de reserva\n");
    printf("4. Trocar peça da frente da fila com o topo da pilha\n");
    printf("5. Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
    printf("0. Sair\n\n");
    printf("Opção escolhida: ");
}

// --- Função Principal (main) ---

int main() {
    // Configura acentuação e inicializa o gerador aleatório
    setlocale(LC_ALL, "Portuguese");
    srand(time(NULL));

    Fila fila;
    Pilha pilha;
    int opcao;
    Peca pecaTemp; // Variável auxiliar para remoções

    // Prepara o jogo
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    reabastecerFila(&fila); // Preenche a fila inicial

    do {
        limparTela();
        exibirEstado(&fila, &pilha);
        exibirMenu();
        
        // Validação simples de entrada
        if (scanf("%d", &opcao) != 1) {
            // Limpa o buffer de entrada em caso de falha (ex: digitou 'a')
            while(getchar() != '\n'); 
            opcao = -1; // Força opção inválida
        }

        printf("\n");

        switch (opcao) {
            // 1. Jogar peça (Dequeue)
            case 1:
                if (dequeue(&fila, &pecaTemp)) {
                    printf("Ação: Peça [%c %d] jogada.\n", pecaTemp.nome, pecaTemp.id);
                    reabastecerFila(&fila); // Reabastece após remover
                } else {
                    printf("Ação: Fila vazia! (Isso não deveria acontecer)\n");
                }
                pausar();
                break;

            // 2. Reservar peça (Dequeue -> Push)
            case 2:
                if (isPilhaCheia(&pilha)) {
                    printf("Ação: Não foi possível reservar. Pilha de reserva cheia!\n");
                } else if (dequeue(&fila, &pecaTemp)) {
                    push(&pilha, pecaTemp);
                    printf("Ação: Peça [%c %d] enviada para a reserva.\n", pecaTemp.nome, pecaTemp.id);
                    reabastecerFila(&fila); // Reabastece após remover
                } else {
                    printf("Ação: Fila vazia!\n");
                }
                pausar();
                break;

            // 3. Usar peça reservada (Pop)
            case 3:
                if (pop(&pilha, &pecaTemp)) {
                    printf("Ação: Peça [%c %d] usada da reserva.\n", pecaTemp.nome, pecaTemp.id);
                } else {
                    printf("Ação: Pilha de reserva vazia!\n");
                }
                pausar();
                break;

            // 4. Trocar peça atual (Swap Fila-Pilha)
            case 4:
                if (isFilaVazia(&fila) || isPilhaVazia(&pilha)) {
                    printf("Ação: É preciso ter peças na fila E na pilha para trocar!\n");
                } else {
                    // Pega as peças (sem remover)
                    Peca pecaDaFila = fila.itens[fila.inicio];
                    Peca pecaDaPilha = pilha.itens[pilha.topo];

                    // Realiza a troca nos locais
                    fila.itens[fila.inicio] = pecaDaPilha;
                    pilha.itens[pilha.topo] = pecaDaFila;
                    
                    printf("Ação: Troca simples realizada.\n");
                }
                pausar();
                break;

            // 5. Troca múltipla (Swap 3 Fila - 3 Pilha)
            case 5:
                // Verifica se há pelo menos 3 na fila (contador)
                // e 3 na pilha (topo >= 2, pois é índice 0, 1, 2)
                if (fila.contador < 3 || pilha.topo < 2) {
                    printf("Ação: Ambas as estruturas devem ter pelo menos 3 peças!\n");
                } else {
                    // Troca os 3 primeiros da Fila com os 3 do topo da Pilha
                    for (int i = 0; i < 3; i++) {
                        // Índice da Fila (circular)
                        int idxFila = (fila.inicio + i) % TAM_FILA;
                        // Índice da Pilha (linear, do topo para baixo)
                        int idxPilha = pilha.topo - i;

                        // Troca
                        Peca temp = fila.itens[idxFila];
                        fila.itens[idxFila] = pilha.itens[idxPilha];
                        pilha.itens[idxPilha] = temp;
                    }
                    printf("Ação: Troca múltipla realizada entre 3 peças.\n");
                }
                pausar();
                break;

            // 0. Sair
            case 0:
                printf("Encerrando o jogo. Até logo!\n");
                break;

            // Opção inválida
            default:
                printf("Opção inválida! Tente novamente.\n");
                pausar();
                break;
        }

    } while (opcao != 0);

    return 0;
}