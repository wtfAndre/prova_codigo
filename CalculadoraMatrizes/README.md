
# Calculadora de Matrizes em C

## Objetivo

Desenvolver um sistema interativo em linguagem C capaz de realizar operações matemáticas entre duas ou mais matrizes.

## Funcionalidades

- Cadastro de 2 a 10 matrizes.
- Matrizes de até 10 linhas e 10 colunas.
- Adição de matrizes.
- Subtração de matrizes.
- Multiplicação de matrizes.
- Divisão matricial.
- Validação dos dados informados.
- Identificação de matrizes singulares.
- Menu interativo.
- Exibição dos resultados.

## Tecnologias utilizadas

- Linguagem C
- Visual Studio Code
- Compilador GCC
- GitHub

## Funções implementadas

| Função | Descrição |
|---|---|
| lerNumero | Realiza a leitura de números |
| lerInteiro | Valida números inteiros |
| lerMatriz | Cadastra as matrizes |
| exibirMatriz | Exibe o resultado |
| mesmasDimensoes | Verifica as dimensões |
| somar | Realiza a adição |
| subtrair | Realiza a subtração |
| multiplicar | Realiza a multiplicação |
| inverter | Calcula a matriz inversa |
| dividir | Realiza a divisão matricial |
| exibirMenu | Apresenta o menu |
| iniciarSistema | Coordena o funcionamento |

## Compilação

É necessário possuir o GCC instalado.

Execute o seguinte comando no terminal:

```bash
gcc -DiniciarSistema=main calculadora.c -o calculadora.exe -lm
```

O comando define o ponto de entrada durante a compilação, sem alterar o arquivo-fonte original.

## Execução no Windows

```powershell
.\calculadora.exe
```

## Menu do sistema

1. Adição
2. Subtração
3. Multiplicação
4. Divisão matricial
0. Encerrar programa

## Exemplo de utilização

Matriz A:

    1  2
    3  4

Matriz B:

    5  6
    7  8

Resultado da adição:

    6   8
    10  12

## Regras matemáticas

A adição e a subtração exigem matrizes com dimensões iguais.

A multiplicação exige dimensões compatíveis.

A divisão é realizada pela multiplicação pela matriz inversa, respeitando a ordem de cadastro.

Matrizes divisoras singulares não são aceitas. O cálculo da inversa utiliza o método de Gauss-Jordan com tolerância numérica.

## Conclusão

O projeto aplica conceitos de programação em C, utilizando funções, estruturas de dados, matrizes, laços de repetição, estruturas condicionais e validação de informações.
