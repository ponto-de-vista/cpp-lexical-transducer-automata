#ifndef MOORE_TRANSDUCER_HPP
#define MOORE_TRANSDUCER_HPP

#include "Automata.hpp"
#include "Token.hpp"
#include <string>
#include <vector>

/**
 * Resultado completo da análise léxica e transdução de uma cadeia/arquivo C++
 */
struct ScanResult {
    bool accepted;                        // True se nenhum TK_ERRO ocorreu
    std::vector<Token> allTokens;         // Todos os tokens (incluindo IGNORADO e TK_ERRO)
    std::vector<Token> emittedTokens;     // Pares <token, lexema> emitidos (exclui IGNORADO)
    std::vector<Token> errors;            // Lista de erros léxicos encontrados
    int totalTransitionsTraversed;        // Total de passos de transição executados
    double executionTimeMicroseconds;     // Tempo de execução em microssegundos
};

/**
 * Módulo 2: Reconhecedor e Transdutor Finito de Moore
 * T = (Q, Sigma, Delta, delta, lambda, q0)
 */
class MooreTransducer {
private:
    const DFA& dfa;

public:
    explicit MooreTransducer(const DFA& automaton);

    // Executa o reconhecimento e a transdução de Moore aplicando Maximal Munch
    ScanResult scan(const std::string& input) const;

    // Exibe o resultado detalhado com caminho de estados e pares <token, lexema>
    void printScanResult(const std::string& inputLabel, const ScanResult& res, bool showStatePaths = true) const;
};

#endif // MOORE_TRANSDUCER_HPP

