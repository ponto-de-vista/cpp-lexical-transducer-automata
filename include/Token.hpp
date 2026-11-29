#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>
#include <vector>

/**
 * Alfabeto de saída Delta do Transdutor Finito de Moore (Seção 5.2)
 */
enum class TokenType {
    NONE = 0,       // Saída vazia (epsilon) para estados intermediários não-finais
    TK_KW,          // Palavra-chave reservada (precedência sobre TK_ID)
    TK_ID,          // Identificador
    TK_INT,         // Número inteiro
    TK_FLOAT,       // Número de ponto flutuante (com notação científica opcional)
    TK_OP_COMP,     // Operador composto (==, !=, <=, >=, &&, ||, ++, --, ::, ->, <<, >>)
    TK_OP,          // Operador simples (+, -, *, /, %, =, <, >, !)
    TK_DELIM,       // Delimitador estrutural ((, ), {, }, [, ], ;, ,, .)
    IGNORADO,       // Espaços em branco e comentários (// e /* ... */)
    TK_ERRO         // Erro léxico
};

/**
 * Estrutura de um Token emitido pelo Transdutor de Moore
 */
struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
    std::vector<int> statePath; // Sequência de estados percorridos no AFD
    std::string errorDetail;    // Motivo em caso de TK_ERRO
};

/**
 * Utilitários de formatação e prioridade de categorias léxicas
 */
std::string tokenTypeToString(TokenType type);
int tokenPriority(TokenType type);
bool isReservedKeyword(const std::string& lexeme);

#endif // TOKEN_HPP

