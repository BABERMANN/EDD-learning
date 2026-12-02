# Trabalho Prático 03 - QuickSort não recursivo

## Integrantes

- Cauã Matheus Habermann Pereira - SC3051544

## Descrição

Implementação em C do algoritmo QuickSort de forma iterativa. No lugar da
recursão, as partições que ainda faltam ordenar ficam guardadas em uma pilha
(TAD `t_stack`).

A partição maior é empilhada antes da menor, então a menor é processada
primeiro. Partições com menos de 2 elementos não entram na pilha. Com isso, a
pilha cresce no máximo O(log n).

## Como compilar

```
make
```

Para apagar o executável:

```
make clean
```

## Como executar

A entrada tem duas linhas: a quantidade de elementos N e os N números inteiros.

```
./main
6
5 2 8 1 0 3
```

Saída:

```
0 1 2 3 5 8
```
