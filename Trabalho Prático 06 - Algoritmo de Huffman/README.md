# Trabalho Prático 06 - Algoritmo de Huffman

## Integrantes

- Cauã Matheus Habermann Pereira - SC3051544

## Descrição

Implementação em C do algoritmo de Huffman para definir uma codificação mínima. As frequências dos caracteres ficam guardadas na TAD `t_huffman`, que monta a árvore de Huffman usando uma fila de prioridade (menor frequência primeiro) e gera a tabela de códigos.

Em caso de empate de frequência, é escolhido primeiro o nó cuja menor letra é menor. Assim o resultado não depende da ordem em que os caracteres foram informados com `add`.

Observações:

- A tabela de códigos só muda quando o `calc` é executado. Um `add` depois do `calc` só vale a partir do próximo `calc`.
- Se houver só um caractere, o código dele é `0`.
- `cod` com caractere sem código, ou `dec` com bits inválidos, imprime `invalid`.
- As taxas do `cod` são: bits da codificação / bits com 8 bits por caractere, e bits da codificação / bits com o número mínimo de bits para representar todos os caracteres da tabela.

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

- `add E freq`: informa a frequência do caractere E (substitui o valor anterior)
- `calc`: calcula os códigos de Huffman
- `print`: imprime a tabela de códigos
- `cod str`: imprime a codificação de str e as taxas de compactação
- `dec bits`: imprime a sequência decodificada de bits
- `clear`: zera a tabela de frequência
- `exit`: sai do programa

```
./main
add A 3
add C 2
add B 1
add D 1
calc
print
cod ABACCDA
dec 0100011111010
exit
```

Saída:

```
A com frequencia 3 codificado como 0
B com frequencia 1 codificado como 100
C com frequencia 2 codificado como 11
D com frequencia 1 codificado como 101
0100011111010 23.21% 92.86%
ABACCDA
```
