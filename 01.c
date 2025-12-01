/*
  ============================================================
  SISTEMA DE INVENTÁRIO - JOGO DE SOBREVIVÊNCIA
  ============================================================
  
  Descrição: Implementação de um sistema de inventário para
  um jogo de sobrevivência em C, com estruturas de dados
  compostas (structs) e operações em vetores.
  
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// DEFINIÇÃO DA STRUCT ITEM
// Agregador de dados que representa um item do inventário
typedef struct {
    char nome[30];        // Nome do item (ex: "Pistola")
    char tipo[20];        // Tipo do item (arma, munição, cura, ferramenta)
    int quantidade;       // Quantidade disponível do item
} Item;

// DEFINIÇÃO DE CONSTANTES
#define CAPACIDADE_MOCHILA 10
#define TAMANHO_NOME 30
#define TAMANHO_TIPO 20

// VARIÁVEIS GLOBAIS
Item mochila[CAPACIDADE_MOCHILA];  // Vetor que armazena os itens
int totalItens = 0;                 // Contador de itens cadastrados

void exibirMenu();
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void limparBuffer();

// ============================================================
// FUNÇÃO: limparBuffer
// Descrição: Limpa o buffer de entrada para evitar leitura de caracteres residuais após scanf()

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ============================================================
// FUNÇÃO: exibirMenu
// Descrição: Exibe o menu principal com todas as opções disponíveis ao jogador

void exibirMenu() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║      SISTEMA DE INVENTÁRIO - MOCHILA DE LOOT         ║\n");
    printf("║                                                        ║\n");
    printf("║  [1] Cadastrar item na mochila                        ║\n");
    printf("║  [2] Remover item da mochila                          ║\n");
    printf("║  [3] Listar todos os itens                            ║\n");
    printf("║  [4] Buscar item específico                           ║\n");
    printf("║  [0] Sair do jogo                                     ║\n");
    printf("║                                                        ║\n");
    printf("║  Itens cadastrados: %d/%d                               ║\n", 
           totalItens, CAPACIDADE_MOCHILA);
    printf("╚════════════════════════════════════════════════════════╝\n");
    printf("\nEscolha uma opção: ");
}

// ============================================================
// FUNÇÃO: inserirItem
// Descrição: Permite ao jogador cadastrar um novo item na
//            mochila com nome, tipo e quantidade
// Validações:
//  - Verifica se ainda há espaço na mochila
//  - Valida comprimento de strings
//  - Verifica quantidade positiva

void inserirItem() {
    // Verifica capacidade da mochila
    if (totalItens >= CAPACIDADE_MOCHILA) {
        printf("\n❌ ERRO: A mochila está cheia! Máximo de %d itens atingido.\n",
               CAPACIDADE_MOCHILA);
        return;
    }

    Item novoItem;

    // Leitura do nome do item
    printf("\n═══ CADASTRAR NOVO ITEM ═══\n");
    printf("Digite o nome do item (máx 29 caracteres): ");
    fgets(novoItem.nome, TAMANHO_NOME, stdin);
    
    // Remove a quebra de linha do fgets
    size_t len = strlen(novoItem.nome);
    if (len > 0 && novoItem.nome[len - 1] == '\n') {
        novoItem.nome[len - 1] = '\0';
    }

    // Validação: nome não pode estar vazio
    if (strlen(novoItem.nome) == 0) {
        printf("❌ Erro: Nome não pode estar vazio!\n");
        return;
    }

    // Leitura do tipo de item
    printf("Digite o tipo de item (arma/munição/cura/ferramenta): ");
    fgets(novoItem.tipo, TAMANHO_TIPO, stdin);
    
    // Remove a quebra de linha do fgets
    len = strlen(novoItem.tipo);
    if (len > 0 && novoItem.tipo[len - 1] == '\n') {
        novoItem.tipo[len - 1] = '\0';
    }

    // Validação: tipo não pode estar vazio
    if (strlen(novoItem.tipo) == 0) {
        printf("❌ Erro: Tipo não pode estar vazio!\n");
        return;
    }

    // Leitura da quantidade
    printf("Digite a quantidade: ");
    if (scanf("%d", &novoItem.quantidade) != 1) {
        printf("❌ Erro: Digite um número válido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    // Validação: quantidade deve ser positiva
    if (novoItem.quantidade <= 0) {
        printf("❌ Erro: A quantidade deve ser um número positivo!\n");
        return;
    }

    // Adiciona o item ao vetor de mochila
    mochila[totalItens] = novoItem;
    totalItens++;

    printf("\n✅ Item '%s' cadastrado com sucesso!\n", novoItem.nome);
    printf("   Tipo: %s | Quantidade: %d\n", novoItem.tipo, novoItem.quantidade);
}

// ============================================================
// FUNÇÃO: removerItem
// Descrição: Remove um item da mochila procurando pelo nome.
//            Usa busca sequencial para encontrar o item.
// Validações:
//  - Verifica se mochila não está vazia
//  - Confirma remoção com o usuário
// Parâmetros: nenhum
// Retorno: void
// ============================================================
void removerItem() {
    // Verifica se há itens para remover
    if (totalItens == 0) {
        printf("\n❌ ERRO: A mochila está vazia! Nenhum item para remover.\n");
        return;
    }

    printf("\n═══ REMOVER ITEM ═══\n");
    printf("Digite o nome do item a remover: ");
    
    char nomeRemover[TAMANHO_NOME];
    fgets(nomeRemover, TAMANHO_NOME, stdin);
    
    // Remove a quebra de linha
    size_t len = strlen(nomeRemover);
    if (len > 0 && nomeRemover[len - 1] == '\n') {
        nomeRemover[len - 1] = '\0';
    }

    // BUSCA SEQUENCIAL: Percorre o vetor procurando o item
    int indiceEncontrado = -1;
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeRemover) == 0) {
            indiceEncontrado = i;
            break;  // Encontrou, sai do loop
        }
    }

    // Se não encontrou o item
    if (indiceEncontrado == -1) {
        printf("❌ Item '%s' não encontrado na mochila!\n", nomeRemover);
        return;
    }

    // Confirma remoção
    printf("\n⚠️  Tem certeza que deseja remover '%s' (Quantidade: %d)? ",
           mochila[indiceEncontrado].nome,
           mochila[indiceEncontrado].quantidade);
    printf("[S/N]: ");
    
    char confirmacao;
    scanf("%c", &confirmacao);
    limparBuffer();

    if (confirmacao != 'S' && confirmacao != 's') {
        printf("❌ Operação cancelada.\n");
        return;
    }

    // REMOÇÃO: Desloca todos os itens após o removido uma posição para a esquerda
    for (int i = indiceEncontrado; i < totalItens - 1; i++) {
        mochila[i] = mochila[i + 1];
    }
    totalItens--;

    printf("✅ Item removido com sucesso!\n");
}

// ============================================================
// FUNÇÃO: listarItens
// Descrição: Exibe todos os itens cadastrados na mochila
//            com seus dados formatados em uma tabela clara
// Parâmetros: nenhum
// Retorno: void
// ============================================================
void listarItens() {
    // Verifica se há itens para listar
    if (totalItens == 0) {
        printf("\n⚠️  A mochila está vazia! Nenhum item cadastrado.\n");
        return;
    }

    printf("\n╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                    INVENTÁRIO DA MOCHILA                      ║\n");
    printf("╠════════════════════════════════════════════════════════════════╣\n");
    printf("║ # │ Nome                    │ Tipo            │ Quantidade    ║\n");
    printf("╠════════════════════════════════════════════════════════════════╣\n");

    // PERCURSO SEQUENCIAL: Itera por todos os itens cadastrados
    for (int i = 0; i < totalItens; i++) {
        printf("║ %d │ %-23s │ %-15s │ %13d ║\n",
               i + 1,
               mochila[i].nome,
               mochila[i].tipo,
               mochila[i].quantidade);
    }

    printf("╠════════════════════════════════════════════════════════════════╣\n");
    printf("║ Total de itens: %-52d ║\n", totalItens);
    printf("╚════════════════════════════════════════════════════════════════╝\n");
}

// ============================================================
// FUNÇÃO: buscarItem
// Descrição: Implementa busca sequencial para localizar um
//            item específico na mochila pelo nome
// Algoritmo:
//  1. Recebe o nome do item a buscar
//  2. Percorre o vetor sequencialmente
//  3. Compara cada nome com o procurado
//  4. Se encontrar, exibe os dados do item
//  5. Se não encontrar, informa ao usuário

void buscarItem() {
    // Verifica se há itens para buscar
    if (totalItens == 0) {
        printf("\n❌ ERRO: A mochila está vazia! Nada a buscar.\n");
        return;
    }

    printf("\n═══ BUSCA SEQUENCIAL ═══\n");
    printf("Digite o nome do item a buscar: ");
    
    char nomeBuscar[TAMANHO_NOME];
    fgets(nomeBuscar, TAMANHO_NOME, stdin);
    
    // Remove a quebra de linha
    size_t len = strlen(nomeBuscar);
    if (len > 0 && nomeBuscar[len - 1] == '\n') {
        nomeBuscar[len - 1] = '\0';
    }

    // ALGORITMO DE BUSCA SEQUENCIAL
    printf("\nBuscando '%s' na mochila...\n", nomeBuscar);
    int encontrado = 0;

    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBuscar) == 0) {
            printf("\n✅ Item encontrado!\n");
            printf("╔═══════════════════════════════════╗\n");
            printf("║ Nome:        %-20s ║\n", mochila[i].nome);
            printf("║ Tipo:        %-20s ║\n", mochila[i].tipo);
            printf("║ Quantidade:  %-20d ║\n", mochila[i].quantidade);
            printf("║ Posição:     #%d de %d             ║\n", i + 1, totalItens);
            printf("╚═══════════════════════════════════╝\n");
            encontrado = 1;
            break;  // Encerra a busca após encontrar
        }
    }

    // Se não encontrou
    if (!encontrado) {
        printf("❌ Item '%s' não encontrado na mochila!\n", nomeBuscar);
    }
}

// ============================================================
// FUNÇÃO: main
// Descrição: Função principal que controla o fluxo de
//            execução do programa
// Loop Principal:
//  1. Exibe o menu
//  2. Recebe a escolha do usuário
//  3. Executa a operação solicitada
//  4. Repete até sair

int main() {
    // Mensagem de boas-vindas
    printf("\n╔════════════════════════════════════════════════════════╗\n");
    printf("║                                                        ║\n");
    printf("║  BEM-VINDO AO JOGO DE SOBREVIVÊNCIA!                 ║\n");
    printf("║                                                        ║\n");
    printf("║  Sua mochila foi iniciada.                           ║\n");
    printf("║  Colete recursos e organize-os estrategicamente!     ║\n");
    printf("║                                                        ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");

    int opcao;
    int executando = 1;

    // LOOP PRINCIPAL: Mantém o programa rodando até o usuário escolher sair
    while (executando) {
        exibirMenu();
        
        // Validação de entrada
        if (scanf("%d", &opcao) != 1) {
            printf("❌ Entrada inválida! Digite um número de 0 a 4.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        // ESTRUTURA DE DECISÃO: Processa a opção do usuário
        switch (opcao) {
            case 1:
                // Opção: Cadastrar item
                inserirItem();
                break;

            case 2:
                // Opção: Remover item
                removerItem();
                break;

            case 3:
                // Opção: Listar itens
                listarItens();
                break;

            case 4:
                // Opção: Buscar item
                buscarItem();
                break;

            case 0:
                // Opção: Sair
                printf("\n╔════════════════════════════════════════════════════════╗\n");
                printf("║  Obrigado por jogar! Até a próxima aventura! 🎮      ║\n");
                printf("╚════════════════════════════════════════════════════════╝\n\n");
                executando = 0;
                break;

            default:
                // Entrada inválida
                printf("❌ Opção inválida! Digite um número de 0 a 4.\n");
        }
    }

    return 0;
}