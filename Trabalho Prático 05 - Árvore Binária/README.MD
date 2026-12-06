# Trabalho Prático 05 - Árvore Binária

## Integrantes

- Cauã Matheus Habermann Pereira - SC3051544

## Descrição

Implementação em C da TAD `t_binary_tree`, uma árvore binária onde cada nó guarda uma letra. A árvore é criada a partir da representação textual em parênteses, por exemplo `(A,(B,(),()),(C,(F,(),()),()))`.

Na operação `create` a expressão é verificada: se os parênteses não estiverem corretamente aninhados (ou se faltar alguma parte), é impresso `invalid` e a árvore anterior é mantida.

A altura de um nó é contada em arestas, então um nó folha tem altura 0.

## Como compilar

```
make
```

Para apagar o executável:

```
make clean
```

## Como executar

Comandos de entrada:

- `create <expressão>`: cria a árvore a partir da expressão em parênteses
- `pre`: imprime os nós em pré-ordem
- `in`: imprime os nós em in-ordem
- `post`: imprime os nós em pós-ordem
- `height <n>`: imprime a altura do nó n
- `print`: imprime a árvore em modo texto (raiz à esquerda, filho direito acima e filho esquerdo abaixo)
- `exit`: sai do programa

```
./main
create (A,(B,(),()),(C,(F,(),()),()))
print
pre
in
post
height C
exit
```

Saída:

```
    C
        F
A
    B
A B C F
B A F C
B F C A
1
```
