#include <time.h>
#include "no.h"
#include "leitor_token.h"
#include "arquivo_binario.h"
#include "arquivo_arvore.h"
#include "decodificador.h"

#define caracter 0
#define palavra 1

clock_t inicio;

void marca_tempo() {
    inicio = clock();
}

void imprime_tempo() {
    clock_t fim = clock();
    double ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("%.0f ms\n", ms);
}

// ============== COMPACTAÇÃO POR CARACTER ==============
int compactar_caracter(char nome_arquivo_entrada[], char nome_arquivo_saida[]) {
    ESCRITOR escritor;
    abrir_escritor_binario(&escritor, nome_arquivo_saida);

    LEITOR_TOKEN leitor;
    abrir_leitor_token(&leitor, nome_arquivo_entrada);

    NO* arvore = NULL;
    char token[256];

    printf("\n=== COMPACTACAO POR CARACTER ===\n");
    
    printf("\nContando frequencia ");
    marca_tempo();
    for (;;) {
        int conseguiu = prox_char(&leitor, token);
        if (!conseguiu) break;
        arvore = conta_token(arvore, token);
    }
    imprime_tempo();

    printf("\nTransformando Arvore em Lista ");
    marca_tempo();
    NO* lista = NULL;
    lista = insere_arvore_lista(arvore, lista);
    imprime_tempo();

    printf("\nGerando arvore huffman ");
    marca_tempo();
    arvore = converter_lista_em_arvore_huffman2(lista);
    imprime_tempo();

    printf("\nDistribuindo binarios ");
    marca_tempo();
    char binario[256] = "";
    distribuir_binarios(arvore, binario, 0);
    imprime_tempo();

    printf("\nGravando informações no arquivo ");
    marca_tempo();
    grava_int(&escritor, caracter); // Tipo: caracter
    grava_int(&escritor, arvore->contador); // Tamanho
    imprime_tempo();

    printf("\nGravando arvore huffman ");
    marca_tempo();
    grava_arvore_huffman(&escritor, arvore);
    imprime_tempo();

    printf("\nConvertendo Huffman em Arvore de Busca ");
    marca_tempo();
    arvore = insere_Huffman_em_busca(arvore, NULL);
    imprime_tempo();

    printf("\nCodificando arquivo ");
    marca_tempo();
    reiniciar_leitor(&leitor);
    for (;;) {
        int conseguiu = prox_char(&leitor, token);
        if (!conseguiu) break;
        NO* temp = busca_no_por_token(arvore, token);
        grava_binario(&escritor, temp->binario);
    }
    fechar_escritor_binario(&escritor);
    imprime_tempo();
    
    printf("\nCompactacao por caracter concluida!\n");
    return 1;
}

// ============== DESCOMPACTAÇÃO POR CARACTER ==============
int descompactar_caracter(char nome_arquivo_entrada[], char nome_arquivo_saida[]) {
    FILE *f = fopen(nome_arquivo_saida, "wb");
    if (f == NULL) {
        printf("Erro ao abrir arquivo de saída!\n");
        return 0;
    }
    
    LEITOR leitor, *l = &leitor;
    abrir_leitor_binario(l, nome_arquivo_entrada);
    
    printf("\n=== DESCOMPACTACAO POR CARACTER ===\n");
    
    printf("\nLendo informações do arquivo ");
    marca_tempo();
    // Verifica se é realmente compactação por caracter
    int tipo_compactacao = ler_int(l);
    if (tipo_compactacao != caracter) {
        printf("ERRO: Este arquivo não foi compactado por caracter!\n");
        printf("Tipo encontrado: %s\n", (tipo_compactacao == palavra) ? "palavra" : "desconhecido");
        fclose(f);
        fechar_leitor_binario(l);
        return 0;
    }
    
    int tamanho = ler_int(l);
    imprime_tempo();
    
    printf("\nLendo arvore huffman ");
    marca_tempo();
    char str[256];
    NO* arvore = ler_arvore_huffman(l);
    imprime_tempo();
    
    printf("\nDecodificando %d caracteres ", tamanho);
    marca_tempo();
    for(int i = 0; i < tamanho; i++){
        decodifica_proximo_token(l, arvore, str);
        fprintf(f, "%s", str);
    }
    imprime_tempo();
    
    fclose(f);
    fechar_leitor_binario(l);
    
    printf("\nDescompactacao por caracter concluida!\n");
    return 1;
}

// ============== COMPACTAÇÃO POR PALAVRA ==============
int compactar_palavra(char nome_arquivo_entrada[], char nome_arquivo_saida[]) {
    ESCRITOR escritor;
    abrir_escritor_binario(&escritor, nome_arquivo_saida);

    LEITOR_TOKEN leitor;
    abrir_leitor_token(&leitor, nome_arquivo_entrada);

    NO* arvore = NULL;
    char token[256];

    printf("\n=== COMPACTACAO POR PALAVRA ===\n");
    
    printf("\nContando frequencia ");
    marca_tempo();
    for (;;) {
        int conseguiu = prox_token(&leitor, token);
        if (!conseguiu) break;
        arvore = conta_token(arvore, token);
    }
    imprime_tempo();

    printf("\nTransformando Arvore em Lista ");
    marca_tempo();
    NO* lista = NULL;
    lista = insere_arvore_lista(arvore, lista);
    imprime_tempo();

    printf("\nGerando arvore huffman ");
    marca_tempo();
    arvore = converter_lista_em_arvore_huffman2(lista);
    imprime_tempo();

    printf("\nDistribuindo binarios ");
    marca_tempo();
    char binario[256] = "";
    distribuir_binarios(arvore, binario, 0);
    imprime_tempo();

    printf("\nGravando informações no arquivo ");
    marca_tempo();
    grava_int(&escritor, palavra); // Tipo: palavra
    grava_int(&escritor, arvore->contador); // Tamanho
    imprime_tempo();

    printf("\nGravando arvore huffman ");
    marca_tempo();
    grava_arvore_huffman(&escritor, arvore);
    imprime_tempo();

    printf("\nConvertendo Huffman em Arvore de Busca ");
    marca_tempo();
    arvore = insere_Huffman_em_busca(arvore, NULL);
    imprime_tempo();

    printf("\nCodificando arquivo ");
    marca_tempo();
    reiniciar_leitor(&leitor);
    for (;;) {
        int conseguiu = prox_token(&leitor, token);
        if (!conseguiu) break;
        NO* temp = busca_no_por_token(arvore, token);
        grava_binario(&escritor, temp->binario);
    }
    fechar_escritor_binario(&escritor);
    imprime_tempo();
    
    printf("\nCompactacao por palavra concluida!\n");
    return 1;
}

// ============== DESCOMPACTAÇÃO POR PALAVRA ==============
int descompactar_palavra(char nome_arquivo_entrada[], char nome_arquivo_saida[]) {
    FILE *f = fopen(nome_arquivo_saida, "wb");
    if (f == NULL) {
        printf("Erro ao abrir arquivo de saída!\n");
        return 0;
    }
    
    LEITOR leitor, *l = &leitor;
    abrir_leitor_binario(l, nome_arquivo_entrada);
    
    printf("\n=== DESCOMPACTACAO POR PALAVRA ===\n");
    
    printf("\nLendo informações do arquivo ");
    marca_tempo();
    // Verifica se é realmente compactação por palavra
    int tipo_compactacao = ler_int(l);
    if (tipo_compactacao != palavra) {
        printf("ERRO: Este arquivo não foi compactado por palavra!\n");
        printf("Tipo encontrado: %s\n", (tipo_compactacao == caracter) ? "caracter" : "desconhecido");
        fclose(f);
        fechar_leitor_binario(l);
        return 0;
    }
    
    int tamanho = ler_int(l);
    imprime_tempo();
    
    printf("\nLendo arvore huffman ");
    marca_tempo();
    char str[256];
    NO* arvore = ler_arvore_huffman(l);
    imprime_tempo();
    
    printf("\nDecodificando %d palavras ", tamanho);
    marca_tempo();
    for(int i = 0; i < tamanho; i++){
        decodifica_proximo_token(l, arvore, str);
    }
    imprime_tempo();
    
    fclose(f);
    fechar_leitor_binario(l);
    
    printf("\nDescompactacao por palavra concluida!\n");
    return 1;
}


// ============== FUNÇÃO PRINCIPAL ==============
void main(){
    int operacao = 0;
    char entrada[50], saida[50];
    system("cls");
    
    printf ("\n========== MENU DE OPCOES ===========\n ");
    printf("    [1] - Compactar arquivo por caracter.\n");
    printf("    [2] - Compactar arquivo por palavra.\n");
    printf("    [3] - Descompactar arquivo por caracter.\n");
    printf("    [4] - Descompactar arquivo por palavra.\n");

    printf("Entre com uma das opcoes acima: ");
    scanf("%d", &operacao);

    switch(operacao){
        case 1:
            system("cls");
            printf("=== COMPACTACAO POR CARACTER ===\n");
            printf("Entre com o nome do arquivo a ser compactado:\n");
            scanf("%s", entrada);
            printf("Entre com o nome do arquivo de saida:\n");
            scanf("%s", saida);
            compactar_caracter(entrada, saida);
            break;
            
        case 2:
            system("cls");
            printf("=== COMPACTACAO POR PALAVRA ===\n");
            printf("Entre com o nome do arquivo a ser compactado:\n");
            scanf("%s", entrada);
            printf("Entre com o nome do arquivo de saida:\n");
            scanf("%s", saida);
            compactar_palavra(entrada, saida);
            break;
            
        case 3:
            system("cls");
            printf("=== DESCOMPACTACAO POR CARACTER ===\n");
            printf("Entre com o nome do arquivo a ser descompactado:\n");
            scanf("%s", entrada);
            printf("Entre com o nome do arquivo de saida:\n");
            scanf("%s", saida);
            descompactar_caracter(entrada, saida);
            break;
            
        case 4:
            system("cls");
            printf("=== DESCOMPACTACAO POR PALAVRA ===\n");
            printf("Entre com o nome do arquivo a ser descompactado:\n");
            scanf("%s", entrada);
            printf("Entre com o nome do arquivo de saida:\n");
            scanf("%s", saida);
            descompactar_palavra(entrada, saida);
            break;
            
        default:
            printf("Valor invalido\n");
    }
}