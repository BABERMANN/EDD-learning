#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "huffman.h"



t_node * create_node(unsigned char letra, int freq){
    t_node * node = malloc(sizeof(t_node));
    if (node == NULL) return NULL;
    node->letra = letra;
    node->menor_letra = letra;
    node->freq = freq;
    node->dir = NULL;
    node->esq = NULL;
    return node;
}



void destroy_branch(t_node * node){
    if (node == NULL) return;
    destroy_branch(node->esq);
    destroy_branch(node->dir);
    free(node);
}

int is_leaf(t_node * node){
    return node->esq == NULL && node->dir == NULL;
}

unsigned char menor_letra_entre(t_node * a, t_node * b){
    if (b != NULL && b->menor_letra < a->menor_letra) return b->menor_letra;
    return a->menor_letra;
}


t_node * create_parent(t_node * esq, t_node * dir){
    t_node * pai = create_node(0, esq->freq);
    if (pai == NULL){
        destroy_branch(esq);
        destroy_branch(dir);
        return NULL;
    }
    pai->esq = esq;
    pai->dir = dir;
    pai->menor_letra = menor_letra_entre(esq, dir);
    if (dir != NULL) pai->freq += dir->freq;
    return pai;
}



int is_less(t_node * a, t_node * b){
    if (a->freq != b->freq) return a->freq < b->freq;
    return a->menor_letra < b->menor_letra;
}

t_node * remove_menor(t_node ** fila, int * qtd){
    int menor = 0;
    for (int i = 1; i < *qtd; i++){
        if (is_less(fila[i], fila[menor])) menor = i;
    }
    t_node * node = fila[menor];
    fila[menor] = fila[*qtd - 1];
    (*qtd)--;
    return node;
}

void destroy_fila(t_node ** fila, int qtd){
    for (int i = 0; i < qtd; i++){
        destroy_branch(fila[i]);
    }
}


int fill_fila(int * freq, t_node ** fila){
    int qtd = 0;
    for (int i = 0; i < ALFABETO_SIZE; i++){
        if (freq[i] <= 0) continue;
        fila[qtd] = create_node(i, freq[i]);
        if (fila[qtd] == NULL){
            destroy_fila(fila, qtd);
            return -1;
        }
        qtd++;
    }
    return qtd;
}

t_node * merge_fila(t_node ** fila, int qtd){
    while (qtd > 1){
        t_node * esq = remove_menor(fila, &qtd);
        t_node * dir = remove_menor(fila, &qtd);
        t_node * pai = create_parent(esq, dir);
        if (pai == NULL){
            destroy_fila(fila, qtd);
            return NULL;
        }
        fila[qtd] = pai;
        qtd++;
    }
    return fila[0];
}

int build_huffman_tree(int * freq, t_node ** root){
    t_node * fila[ALFABETO_SIZE];
    int qtd = fill_fila(freq, fila);

    *root = NULL;
    if (qtd < 0) return 0;
    if (qtd == 0) return 1;

    if (qtd == 1) *root = create_parent(fila[0], NULL);
    else *root = merge_fila(fila, qtd);

    return *root != NULL;
}



int has_code(t_codigo * codigo){
    return codigo->bits[0] != '\0';
}

void clear_codes(t_huffman * huffman){
    destroy_branch(huffman->root);
    huffman->root = NULL;
    for (int i = 0; i < ALFABETO_SIZE; i++){
        huffman->codigos[i].freq = 0;
        huffman->codigos[i].bits[0] = '\0';
    }
}

void fill_codes(t_node * node, t_codigo * codigos, char * caminho, int nivel){
    if (node == NULL) return;

    if (is_leaf(node)){
        caminho[nivel] = '\0';
        strcpy(codigos[node->letra].bits, caminho);
        codigos[node->letra].freq = node->freq;
        return;
    }

    caminho[nivel] = '0';
    fill_codes(node->esq, codigos, caminho, nivel + 1);
    caminho[nivel] = '1';
    fill_codes(node->dir, codigos, caminho, nivel + 1);
}



t_huffman * create_huffman(){
    t_huffman * huffman = malloc(sizeof(t_huffman));
    if (huffman == NULL) return NULL;
    huffman->root = NULL;
    clear_huffman(huffman);
    return huffman;
}

void destroy_huffman(t_huffman * huffman){
    if (huffman == NULL) return;
    destroy_branch(huffman->root);
    free(huffman);
}

void clear_huffman(t_huffman * huffman){
    for (int i = 0; i < ALFABETO_SIZE; i++){
        huffman->freq[i] = 0;
    }
    clear_codes(huffman);
}

int add_frequency(t_huffman * huffman, char letra, int freq){
    if (freq < 0) return 0;
    huffman->freq[(unsigned char) letra] = freq;
    return 1;
}

int calc_codes(t_huffman * huffman){
    char caminho[CODIGO_MAX];

    clear_codes(huffman);
    if (!build_huffman_tree(huffman->freq, &huffman->root)) return 0;
    fill_codes(huffman->root, huffman->codigos, caminho, 0);
    return 1;
}

void print_codes(t_huffman * huffman){
    for (int i = 0; i < ALFABETO_SIZE; i++){
        t_codigo * codigo = &huffman->codigos[i];
        if (!has_code(codigo)) continue;
        printf("%c com frequencia %d codificado como %s\n", i, codigo->freq, codigo->bits);
    }
}


int count_bits(t_huffman * huffman, char * texto){
    int total = 0;
    for (int i = 0; texto[i] != '\0'; i++){
        t_codigo * codigo = &huffman->codigos[(unsigned char) texto[i]];
        if (!has_code(codigo)) return -1;
        total += strlen(codigo->bits);
    }
    return total;
}


void encode(t_huffman * huffman, char * texto, char * bits){
    int tamanho = 0;
    for (int i = 0; texto[i] != '\0'; i++){
        char * codigo = huffman->codigos[(unsigned char) texto[i]].bits;
        strcpy(bits + tamanho, codigo);
        tamanho += strlen(codigo);
    }
    bits[tamanho] = '\0';
}


int decode(t_huffman * huffman, char * bits, char * texto){
    t_node * atual = huffman->root;
    int tamanho = 0;

    if (atual == NULL) return 0;

    for (int i = 0; bits[i] != '\0'; i++){
        if (bits[i] != '0' && bits[i] != '1') return 0;

        atual = (bits[i] == '0') ? atual->esq : atual->dir;
        if (atual == NULL) return 0;

        if (is_leaf(atual)){
            texto[tamanho] = atual->letra;
            tamanho++;
            atual = huffman->root;
        }
    }
    texto[tamanho] = '\0';
    return atual == huffman->root;
}

int count_letras(t_huffman * huffman){
    int qtd = 0;
    for (int i = 0; i < ALFABETO_SIZE; i++){
        if (has_code(&huffman->codigos[i])) qtd++;
    }
    return qtd;
}


int get_min_bits(t_huffman * huffman){
    int qtd_letras = count_letras(huffman);
    int bits = 1;
    while ((1 << bits) < qtd_letras){
        bits++;
    }
    return bits;
}
