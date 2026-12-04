# Trabalho Prático 04 - Fila do banco

## Integrantes

- Cauã Matheus Habermann Pereira - SC3051544

## Descrição

Simulação em C de uma fila de banco com duas filas de clientes: uma geral e uma de prioridades. As filas usam a TAD `t_queue`, implementada de forma estática circular, com capacidade de 100 clientes cada.

Quando um caixa é liberado, o próximo cliente é chamado:

- Se a fila de prioridades está vazia, é chamado o primeiro da fila geral.
- Se a fila de prioridades não está vazia, é chamado um cliente prioritário, desde que não tenham sido chamados três prioritários seguidos. Depois de três seguidos, é chamado um cliente da fila geral.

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

- `p <nome>`: cliente prioritário entra na fila
- `g <nome>`: cliente geral entra na fila
- `s`: um caixa foi liberado e o próximo cliente é chamado
- `f`: fim do expediente, imprime a ordem em que os clientes foram atendidos

```
./main
p Luana
p Joaquim
g Manoel
s
s
p Caio
p Nair
g Gustavo
s
s
s
s
f
```

Saída:

```
Luana
Joaquim
Caio
Manoel
Nair
Gustavo
```
