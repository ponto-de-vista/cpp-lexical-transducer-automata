#include "../include/Token.hpp"
#include <unordered_set>

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::NONE:       return "EPSILON";
        case TokenType::TK_KW:      return "TK_KW";
        case TokenType::TK_ID:      return "TK_ID";
        case TokenType::TK_INT:     return "TK_INT";
        case TokenType::TK_FLOAT:   return "TK_FLOAT";
        case TokenType::TK_OP_COMP: return "TK_OP_COMP";
        case TokenType::TK_OP:      return "TK_OP";
        case TokenType::TK_DELIM:   return "TK_DELIM";
        case TokenType::IGNORADO:   return "IGNORADO";
        case TokenType::TK_ERRO:    return "TK_ERRO";
    }
    return "DESCONHECIDO";
}

/**
 * Define a prioridade quando um estado composto do AFD (na construção de subconjuntos)
 * contém estados finais de múltiplos padrões do AFN.Menor valor = maior prioridade.
 */
int tokenPriority(TokenType type) {
    switch (type) {
        case TokenType::IGNORADO:   return 1; // Comentários (//, /*) prevalecem sobre / isolado
        case TokenType::TK_OP_COMP: return 2;
        case TokenType::TK_FLOAT:   return 3;
        case TokenType::TK_INT:     return 4;
        case TokenType::TK_KW:      return 5;
        case TokenType::TK_ID:      return 6;
        case TokenType::TK_OP:      return 7;
        case TokenType::TK_DELIM:   return 8;
        case TokenType::TK_ERRO:    return 9;
        case TokenType::NONE:       return 100;
    }
    return 100;
}

/**
 * Tabela de palavras-chave reservadas do subconjunto C++ (Tabela 1 - Seção 3)
 */
bool isReservedKeyword(const std::string& lexeme) {
    static const std::unordered_set<std::string> keywords = {
        "int", "double", "bool", "char", "void",
        "if", "else", "while", "for", "return",
        "class", "public", "private", "true", "false", "nullptr"
    };
    return keywords.find(lexeme) != keywords.end();
}

