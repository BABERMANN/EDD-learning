#ifndef HUFFMAN_H
#define HUFFMAN_H

#define ALFABETO_SIZE 256
#define CODIGO_MAX 257

typedef struct _node{
    unsigned char letra;
    unsigned char menor_letra;
    int freq;
    struct _node * dir;
    struct _node * esq;
}t_node;

typedef struct{
    int freq;
    char bits[CODIGO_MAX];
}t_codigo;

typedef struct{
    int freq[ALFABETO_SIZE];
    t_codigo codigos[ALFABETO_SIZE];
    t_node * root;
}t_huffman;

t_huffman * create_huffman();
void destroy_huffman(t_huffman * huffman);
void clear_huffman(t_huffman * huffman);
int add_frequency(t_huffman * huffman, char letra, int freq);
int calc_codes(t_huffman * huffman);
void print_codes(t_huffman * huffman);
int count_bits(t_huffman * huffman, char * texto);
void encode(t_huffman * huffman, char * texto, char * bits);
int decode(t_huffman * huffman, char * bits, char * texto);
int get_min_bits(t_huffman * huffman);

#endif
