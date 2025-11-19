#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ==================== DEFINIÇÕES DE STRUCTS E CONSTANTES ====================

#define MAX_COMPONENTES 20
#define COMPONENTE_CHAVE "chip central"

// Struct para representar um componente da torre
struct Componente {
    char nome[30];
    char tipo[20];
    int prioridade;
};

// ==================== VARIÁVEIS GLOBAIS ====================

struct Componente componentes[MAX_COMPONENTES];
int totalComponentes = 0;
int comparacoes = 0;
int ordenadoPorNome = 0; // Flag para verificar se está ordenado por nome

// ==================== PROTÓTIPOS DE FUNÇÕES ====================

// Funções principais
void cadastrarComponentes();
void menuPrincipal();
void mostrarComponentes();

// Algoritmos de ordenação
void bubbleSortNome();
void insertionSortTipo();
void selectionSortPrioridade();

// Funções de busca e utilidades
void buscaBinariaPorNome();
void medirDesempenho(void (*algoritmo)(), char* nomeAlgoritmo);
void limparBuffer();
void reiniciarSistema();

// ==================== FUNÇÕES DE ORDENAÇÃO ====================

void bubbleSortNome() {
    printf("\n=== ORDENANDO POR NOME (BUBBLE SORT) ===\n");
    comparacoes = 0;
    clock_t inicio = clock();
    
    if (totalComponentes == 0) {
        printf("Nenhum componente para ordenar!\n");
        return;
    }
    
    int trocas;
    for (int i = 0; i < totalComponentes - 1; i++) {
        trocas = 0;
        for (int j = 0; j < totalComponentes - i - 1; j++) {
            comparacoes++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                // Troca os componentes
                struct Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
                trocas++;
            }
        }
        // Otimização: se não houve trocas, o vetor já está ordenado
        if (trocas == 0) break;
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("Ordenação concluída!\n");
    printf("Comparações realizadas: %d\n", comparacoes);
    printf("Tempo de execução: %.6f segundos\n", tempo);
    
    ordenadoPorNome = 1;
    mostrarComponentes();
}

void insertionSortTipo() {
    printf("\n=== ORDENANDO POR TIPO (INSERTION SORT) ===\n");
    comparacoes = 0;
    clock_t inicio = clock();
    
    if (totalComponentes == 0) {
        printf("Nenhum componente para ordenar!\n");
        return;
    }
    
    for (int i = 1; i < totalComponentes; i++) {
        struct Componente chave = componentes[i];
        int j = i - 1;
        
        // Move elementos maiores que a chave uma posição à frente
        while (j >= 0) {
            comparacoes++;
            if (strcmp(componentes[j].tipo, chave.tipo) > 0) {
                componentes[j + 1] = componentes[j];
                j--;
            } else {
                break;
            }
        }
        componentes[j + 1] = chave;
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("Ordenação concluída!\n");
    printf("Comparações realizadas: %d\n", comparacoes);
    printf("Tempo de execução: %.6f segundos\n", tempo);
    
    ordenadoPorNome = 0;
    mostrarComponentes();
}

void selectionSortPrioridade() {
    printf("\n=== ORDENANDO POR PRIORIDADE (SELECTION SORT) ===\n");
    comparacoes = 0;
    clock_t inicio = clock();
    
    if (totalComponentes == 0) {
        printf("Nenhum componente para ordenar!\n");
        return;
    }
    
    for (int i = 0; i < totalComponentes - 1; i++) {
        int min_idx = i;
        
        // Encontra o índice do componente com menor prioridade
        for (int j = i + 1; j < totalComponentes; j++) {
            comparacoes++;
            if (componentes[j].prioridade < componentes[min_idx].prioridade) {
                min_idx = j;
            }
        }
        
        // Troca o componente encontrado com o primeiro não ordenado
        if (min_idx != i) {
            struct Componente temp = componentes[i];
            componentes[i] = componentes[min_idx];
            componentes[min_idx] = temp;
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("Ordenação concluída!\n");
    printf("Comparações realizadas: %d\n", comparacoes);
    printf("Tempo de execução: %.6f segundos\n", tempo);
    
    ordenadoPorNome = 0;
    mostrarComponentes();
}

// ==================== FUNÇÕES DE BUSCA ====================

void buscaBinariaPorNome() {
    printf("\n=== BUSCA BINÁRIA POR NOME ===\n");
    
    if (totalComponentes == 0) {
        printf("Nenhum componente para buscar!\n");
        return;
    }
    
    if (!ordenadoPorNome) {
        printf("AVISO: Os componentes não estão ordenados por nome!\n");
        printf("Deseja ordenar antes da busca? (1-Sim / 0-Não): ");
        int opcao;
        scanf("%d", &opcao);
        limparBuffer();
        
        if (opcao == 1) {
            bubbleSortNome();
        } else {
            printf("Busca binária requer ordenação por nome. Operação cancelada.\n");
            return;
        }
    }
    
    char nomeBusca[30];
    printf("Digite o nome do componente a ser buscado: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    comparacoes = 0;
    clock_t inicio = clock();
    
    int esquerda = 0;
    int direita = totalComponentes - 1;
    int encontrado = -1;
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        comparacoes++;
        
        int resultado = strcmp(componentes[meio].nome, nomeBusca);
        
        if (resultado == 0) {
            encontrado = meio;
            break;
        } else if (resultado < 0) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    
    printf("\n--- RESULTADO DA BUSCA ---\n");
    printf("Comparações realizadas: %d\n", comparacoes);
    printf("Tempo de execução: %.6f segundos\n", tempo);
    
    if (encontrado != -1) {
        printf("✅ COMPONENTE ENCONTRADO!\n");
        printf("Nome: %s\n", componentes[encontrado].nome);
        printf("Tipo: %s\n", componentes[encontrado].tipo);
        printf("Prioridade: %d\n", componentes[encontrado].prioridade);
        printf("Posição na lista: %d\n", encontrado + 1);
        
        // Verificação especial para componente chave
        if (strcmp(nomeBusca, COMPONENTE_CHAVE) == 0) {
            printf("\n🎉 COMPONENTE-CHAVE ENCONTRADO! TORRE DE RESGATE ATIVADA!\n");
            printf("Sistema de fuga pronto para ativação!\n");
        }
    } else {
        printf("❌ Componente '%s' não encontrado.\n", nomeBusca);
    }
}

// ==================== FUNÇÕES AUXILIARES ====================

void cadastrarComponentes() {
    printf("\n=== CADASTRO DE COMPONENTES DA TORRE ===\n");
    printf("Capacidade máxima: %d componentes\n", MAX_COMPONENTES);
    
    if (totalComponentes >= MAX_COMPONENTES) {
        printf("Capacidade máxima atingida! Não é possível adicionar mais componentes.\n");
        return;
    }
    
    int quantos;
    printf("Quantos componentes deseja cadastrar? (disponível: %d): ", 
           MAX_COMPONENTES - totalComponentes);
    scanf("%d", &quantos);
    limparBuffer();
    
    if (quantos <= 0 || quantos > (MAX_COMPONENTES - totalComponentes)) {
        printf("Quantidade inválida!\n");
        return;
    }
    
    for (int i = 0; i < quantos; i++) {
        printf("\n--- Componente %d/%d ---\n", i + 1, quantos);
        
        printf("Nome do componente: ");
        fgets(componentes[totalComponentes].nome, 30, stdin);
        componentes[totalComponentes].nome[strcspn(componentes[totalComponentes].nome, "\n")] = '\0';
        
        printf("Tipo (controle/suporte/propulsao/energia): ");
        fgets(componentes[totalComponentes].tipo, 20, stdin);
        componentes[totalComponentes].tipo[strcspn(componentes[totalComponentes].tipo, "\n")] = '\0';
        
        printf("Prioridade (1-10, onde 10 é mais importante): ");
        scanf("%d", &componentes[totalComponentes].prioridade);
        limparBuffer();
        
        // Validação da prioridade
        if (componentes[totalComponentes].prioridade < 1) {
            componentes[totalComponentes].prioridade = 1;
        } else if (componentes[totalComponentes].prioridade > 10) {
            componentes[totalComponentes].prioridade = 10;
        }
        
        totalComponentes++;
        printf("✅ Componente cadastrado com sucesso!\n");
    }
    
    printf("\nTotal de componentes cadastrados: %d\n", totalComponentes);
    ordenadoPorNome = 0;
}

void mostrarComponentes() {
    printf("\n=== LISTA DE COMPONENTES DA TORRE ===\n");
    
    if (totalComponentes == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }
    
    printf("Total: %d componente(s)\n", totalComponentes);
    printf("┌─────┬──────────────────────────────┬────────────────────┬────────────┐\n");
    printf("│  #  │            Nome              │        Tipo        │ Prioridade │\n");
    printf("├─────┼──────────────────────────────┼────────────────────┼────────────┤\n");
    
    for (int i = 0; i < totalComponentes; i++) {
        printf("│ %3d │ %-28s │ %-18s │ %10d │\n", 
               i + 1, componentes[i].nome, componentes[i].tipo, componentes[i].prioridade);
    }
    
    printf("└─────┴──────────────────────────────┴────────────────────┴────────────┘\n");
}

void medirDesempenho(void (*algoritmo)(), char* nomeAlgoritmo) {
    printf("\n=== MEDIÇÃO DE DESEMPENHO: %s ===\n", nomeAlgoritmo);
    
    if (totalComponentes == 0) {
        printf("Nenhum componente para testar!\n");
        return;
    }
    
    // Cria uma cópia do array para não afetar os dados originais
    struct Componente copia[MAX_COMPONENTES];
    memcpy(copia, componentes, sizeof(componentes));
    
    // Executa o algoritmo na cópia
    algoritmo();
    
    // Restaura os dados originais
    memcpy(componentes, copia, sizeof(copia));
    
    printf("Teste de desempenho concluído!\n");
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void reiniciarSistema() {
    totalComponentes = 0;
    comparacoes = 0;
    ordenadoPorNome = 0;
    printf("\n=== SISTEMA REINICIADO ===\n");
    printf("Todos os componentes foram removidos.\n");
    printf("Pronto para nova missão!\n");
}

void menuPrincipal() {
    int opcao;
    
    do {
        printf("\n=== 🚀 SISTEMA DE MONTAGEM DA TORRE DE RESGATE ===\n");
        printf("===         FASE FINAL - ZONA SEGURA            ===\n");
        printf("Componentes cadastrados: %d/%d\n", totalComponentes, MAX_COMPONENTES);
        printf("Estado: %s\n", ordenadoPorNome ? "Ordenado por NOME" : "Não ordenado/Não pronto para busca binária");
        printf("\n1. Cadastrar componentes\n");
        printf("2. Mostrar todos os componentes\n");
        printf("3. Ordenar por NOME (Bubble Sort)\n");
        printf("4. Ordenar por TIPO (Insertion Sort)\n");
        printf("5. Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("6. Busca binária por nome\n");
        printf("7. Testar desempenho de todos os algoritmos\n");
        printf("8. Buscar componente-chave ('%s')\n", COMPONENTE_CHAVE);
        printf("9. Reiniciar sistema\n");
        printf("0. Sair do sistema\n");
        printf("\nEscolha uma opção: ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1:
                cadastrarComponentes();
                break;
            case 2:
                mostrarComponentes();
                break;
            case 3:
                bubbleSortNome();
                break;
            case 4:
                insertionSortTipo();
                break;
            case 5:
                selectionSortPrioridade();
                break;
            case 6:
                buscaBinariaPorNome();
                break;
            case 7:
                printf("\n=== TESTE COMPARATIVO DE DESEMPENHO ===\n");
                medirDesempenho(bubbleSortNome, "BUBBLE SORT (Nome)");
                medirDesempenho(insertionSortTipo, "INSERTION SORT (Tipo)");
                medirDesempenho(selectionSortPrioridade, "SELECTION SORT (Prioridade)");
                break;
            case 8:
                // Busca direta pelo componente chave
                if (totalComponentes > 0) {
                    char nomeBusca[30];
                    strcpy(nomeBusca, COMPONENTE_CHAVE);
                    printf("\n🔍 BUSCANDO COMPONENTE-CHAVE: '%s'\n", COMPONENTE_CHAVE);
                    
                    // Prepara para busca binária
                    if (!ordenadoPorNome) {
                        printf("Ordenando componentes por nome...\n");
                        bubbleSortNome();
                    }
                    
                    // Simula a busca
                    int encontrado = 0;
                    for (int i = 0; i < totalComponentes; i++) {
                        if (strcmp(componentes[i].nome, COMPONENTE_CHAVE) == 0) {
                            encontrado = 1;
                            break;
                        }
                    }
                    
                    if (encontrado) {
                        printf("🎉 COMPONENTE-CHAVE ENCONTRADO! TORRE ATIVADA!\n");
                        printf("Sistema de fuga pronto para decolagem!\n");
                    } else {
                        printf("❌ Componente-chave não encontrado.\n");
                        printf("A torre não pode ser ativada sem este componente vital!\n");
                    }
                } else {
                    printf("Nenhum componente cadastrado!\n");
                }
                break;
            case 9:
                reiniciarSistema();
                break;
            case 0:
                printf("\n=== SISTEMA ENCERRADO ===\n");
                printf("Boa sorte na sua fuga, soldado! 🚀\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
        
    } while (opcao != 0);
}

// ==================== FUNÇÃO PRINCIPAL ====================

int main() {
    printf("==================================================\n");
    printf("🚀 SISTEMA DE MONTAGEM DA TORRE DE RESGATE\n");
    printf("           MISSÃO FINAL - ZONA SEGURA\n");
    printf("==================================================\n");
    printf("Componente-chave necessário: '%s'\n", COMPONENTE_CHAVE);
    printf("Ordenação e busca eficiente são cruciais para o sucesso!\n");
    printf("==================================================\n");
    
    menuPrincipal();
    
    return 0;
}