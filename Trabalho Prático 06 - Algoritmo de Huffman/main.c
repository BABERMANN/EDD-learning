#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

#define COMANDO_SIZE 16
#define TEXTO_MAX 4096
#define BITS_MAX 65536
#define BITS_POR_LETRA 8

void run_add(t_huffman * huffman){
    char letra;
    int freq;

    if (scanf(" %c %d", &letra, &freq) != 2 || !add_frequency(huffman, letra, freq)){
        printf("invalid\n");
    }
}

void run_calc(t_huffman * huffman){
    if (!calc_codes(huffman)) printf("out of memory\n");
}

void print_encoded(t_huffman * huffman, char * texto, char * bits){
    double bits_codificados = strlen(bits);
    double taxa_8bits = bits_codificados * 100 / (strlen(texto) * BITS_POR_LETRA);
    double taxa_minimo = bits_codificados * 100 / (strlen(texto) * get_min_bits(huffman));

    printf("%s %.2f%% %.2f%%\n", bits, taxa_8bits, taxa_minimo);
}

void run_cod(t_huffman * huffman){
    char texto[TEXTO_MAX];

    if (scanf("%4095s", texto) != 1) return;

    int qtd_bits = count_bits(huffman, texto);
    if (qtd_bits < 0){
        printf("invalid\n");
        return;
    }

    char * bits = malloc(qtd_bits + 1);
    if (bits == NULL) return;

    encode(huffman, texto, bits);
    print_encoded(huffman, texto, bits);
    free(bits);
}

void run_dec(t_huffman * huffman){
    char bits[BITS_MAX];

    if (scanf("%65535s", bits) != 1) return;

    char * texto = malloc(strlen(bits) + 1);
    if (texto == NULL) return;

    if (decode(huffman, bits, texto)) printf("%s\n", texto);
    else printf("invalid\n");
    free(texto);
}

int run_command(t_huffman * huffman, char * comando){
    if (strcmp(comando, "add") == 0) run_add(huffman);
    else if (strcmp(comando, "calc") == 0) run_calc(huffman);
    else if (strcmp(comando, "print") == 0) print_codes(huffman);
    else if (strcmp(comando, "cod") == 0) run_cod(huffman);
    else if (strcmp(comando, "dec") == 0) run_dec(huffman);
    else if (strcmp(comando, "clear") == 0) clear_huffman(huffman);
    else if (strcmp(comando, "exit") == 0) return 0;
    return 1;
}

int main(){
    char comando[COMANDO_SIZE];
    t_huffman * huffman = create_huffman();

    if (huffman == NULL) return 1;

    while (scanf("%15s", comando) == 1){
        if (!run_command(huffman, comando)) break;
    }

    destroy_huffman(huffman);
    return 0;
}
