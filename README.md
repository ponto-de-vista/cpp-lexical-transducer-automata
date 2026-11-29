# Reconhecedor e Transdutor Léxico para C++ Baseado em Autômatos Finitos

Projeto de Pesquisa Curricularizada de Graduação (PCG) desenvolvido para o componente curricular **Linguagens Formais e Autômatos** do curso de Ciência da Computação da **Universidade Católica de Santos (UniSantos)**.

## Descrição

Implementação em C++ (sem uso de bibliotecas prontas de expressões regulares) de um analisador léxico e transdutor finito voltado para um subconjunto da linguagem C++. O sistema contempla:

1. **Construção de AFN ($\text{AFN-}\varepsilon$):** Modelagem explícita dos padrões léxicos regulares (palavras-chave, identificadores, números inteiros e em ponto flutuante com notação científica, operadores simples e compostos, delimitadores, espaços em branco e comentários de linha `//` e de bloco `/* ... */`).
2. **Conversão $\text{AFN} \rightarrow \text{AFD}$:** Implementação do algoritmo de Construção de Subconjuntos ($\text{FECHO-}\varepsilon$).
3. **Minimização de Estados:** Algoritmo de particionamento de equivalência de Moore preservando as categorias de saída $\lambda(q)$.
4. **Reconhecedor e Transdutor Finito de Moore:** Varredura determinística aplicando a regra do maior casamento (*Maximal Munch*), precedência de palavras-chave reservadas, emissão de pares `<token, lexema>` com trajetória de estados e detecção de erros léxicos (`TK_ERRO`) com linha e coluna.

## Estrutura do Projeto

```text
├── include/
│   ├── Token.hpp            # Definição dos tipos de tokens (alfabeto de saída Delta)
│   ├── Automata.hpp         # Estruturas de dados do AFN e AFD (conversão e minimização)
│   └── MooreTransducer.hpp  # Interface do reconhecedor e transdutor de Moore
├── src/
│   ├── Token.cpp            # Tabela de palavras reservadas e utilitários de token
│   ├── Automata.cpp         # Construção do AFN, Construção de Subconjuntos e Minimização
│   ├── MooreTransducer.cpp  # Simulação do AFD com Maximal Munch e saída de Moore
│   └── main.cpp             # Interface de linha de comando (CLI) e comparação experimental
└── examples/
    ├── exemplo_valido.cpp     # Código-fonte C++ lexicamente válido para teste
    └── exemplo_com_erros.cpp  # Código-fonte C++ com erros léxicos para teste de rejeição
```

## Como Compilar e Executar

Para compilar utilizando `g++` (C++17):

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/Token.cpp src/Automata.cpp src/MooreTransducer.cpp src/main.cpp -o pcg_lexer
```

Para executar:

```bash
./pcg_lexer
```

## Autores

* Anderson Ferreira de Freitas
* Bryan Pinheiro de Souza
* Fernando Costa Okada Ferreira
* Leonardo Vitor Alves Fonseca
* Murilo Folkowski
