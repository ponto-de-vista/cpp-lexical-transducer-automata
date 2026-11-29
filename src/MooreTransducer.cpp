#include "../include/MooreTransducer.hpp"
#include <chrono>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>

MooreTransducer::MooreTransducer(const DFA& automaton) : dfa(automaton) {}

ScanResult MooreTransducer::scan(const std::string& input) const {
    auto startClock = std::chrono::high_resolution_clock::now();

    ScanResult result;
    result.accepted = true;
    result.totalTransitionsTraversed = 0;

    std::size_t pos = 0;
    const std::size_t n = input.size();
    int line = 1;
    int col = 1;

    auto advanceLineCol = [](char c, int& l, int& co) {
        if (c == '\n') {
            l++;
            co = 1;
        } else {
            co++;
        }
    };

    while (pos < n) {
        int tokenStartLine = line;
        int tokenStartCol = col;

        int currState = dfa.startState;
        std::vector<int> currentPath;
        currentPath.push_back(currState);

        int lastAcceptState = -1;
        std::size_t lastAcceptPos = pos;
        std::vector<int> lastAcceptPath;

        std::size_t scanPos = pos;

        // Varredura determinística aplicando a Regra do Maior Casamento (Maximal Munch)
        while (scanPos < n) {
            char c = input[scanPos];
            int nextState = dfa.getNextState(currState, c);
            if (nextState == -1) {
                break;
            }
            result.totalTransitionsTraversed++;
            currState = nextState;
            currentPath.push_back(currState);
            scanPos++;

            if (dfa.states[currState].isAccepting) {
                lastAcceptState = currState;
                lastAcceptPos = scanPos;
                lastAcceptPath = currentPath;
            }
        }

        // Caso especial 1: O autômato chegou ao fim da cadeia preso dentro de um comentário de bloco aberto (CT09)
        if (dfa.states[currState].isUnclosedCommentTrap) {
            std::string badLexeme = input.substr(pos, scanPos - pos);
            Token errTok;
            errTok.type = TokenType::TK_ERRO;
            errTok.lexeme = badLexeme;
            errTok.line = tokenStartLine;
            errTok.column = tokenStartCol;
            errTok.statePath = currentPath;
            errTok.errorDetail = "Fim de entrada em estado intermediario (comentario de bloco /* nao fechado)";

            result.accepted = false;
            result.allTokens.push_back(errTok);
            result.emittedTokens.push_back(errTok);
            result.errors.push_back(errTok);

            while (pos < scanPos) {
                advanceLineCol(input[pos], line, col);
                pos++;
            }
            continue;
        }

        // Caso especial 2: Número de ponto flutuante malformado, ex.: "12." ou "1.5e" ou "1.5e+" (CT07)
        // Na regra do maior casamento pura, "12." teria ultimo estado final em "12" (TK_INT) e pararia em q_ponto,
        // ou quando um "." ou "e/E" sucede um número sem dígitos válidos após o ponto/expoente.
        if (lastAcceptState != -1 && scanPos > lastAcceptPos) {
            const std::string& stuckStateName = dfa.states[currState].name;
            if (stuckStateName == "q_ponto" || stuckStateName == "q_exp" || stuckStateName == "q_sinal") {
                // O autômato consumiu "." ou "e/E[+-]" como continuação de número mas falhou antes de completar o float
                std::string badLexeme = input.substr(pos, scanPos - pos);
                Token errTok;
                errTok.type = TokenType::TK_ERRO;
                errTok.lexeme = badLexeme;
                errTok.line = tokenStartLine;
                errTok.column = tokenStartCol;
                errTok.statePath = currentPath;
                errTok.errorDetail = "Numero de ponto flutuante malformado (parou no estado intermediario " + stuckStateName + ")";

                result.accepted = false;
                result.allTokens.push_back(errTok);
                result.emittedTokens.push_back(errTok);
                result.errors.push_back(errTok);

                while (pos < scanPos) {
                    advanceLineCol(input[pos], line, col);
                    pos++;
                }
                continue;
            }
        }

        // Caso 3: Nenhum estado de aceitação foi alcançado (ex.: símbolo "@" fora do alfabeto - CT08)
        if (lastAcceptState == -1) {
            std::size_t errEnd = (scanPos > pos) ? scanPos : (pos + 1);
            std::string badLexeme = input.substr(pos, errEnd - pos);

            Token errTok;
            errTok.type = TokenType::TK_ERRO;
            errTok.lexeme = badLexeme;
            errTok.line = tokenStartLine;
            errTok.column = tokenStartCol;
            errTok.statePath = currentPath;
            if (!NFA::isValidCppAlphabetChar(input[pos])) {
                errTok.errorDetail = std::string("Simbolo '") + input[pos] + "' fora do alfabeto valido do subconjunto C++";
            } else {
                errTok.errorDetail = "Sequencia lexica invalida sem transicao para estado final";
            }

            result.accepted = false;
            result.allTokens.push_back(errTok);
            result.emittedTokens.push_back(errTok);
            result.errors.push_back(errTok);

            while (pos < errEnd) {
                advanceLineCol(input[pos], line, col);
                pos++;
            }
            continue;
        }

        // Caso 4: Casamento válido! Consulta a função de saída de Moore lambda(q) do último estado final
        std::string lexeme = input.substr(pos, lastAcceptPos - pos);
        TokenType mooreOut = dfa.states[lastAcceptState].mooreOutput;

        // Regra de Precedência de Palavras-Chave (Seção 3 e Seção 5.2):
        // Se lambda(q) == TK_ID e o lexema pertence à tabela de palavras reservadas, promove para TK_KW
        if (mooreOut == TokenType::TK_ID && isReservedKeyword(lexeme)) {
            mooreOut = TokenType::TK_KW;
        }

        Token tok;
        tok.type = mooreOut;
        tok.lexeme = lexeme;
        tok.line = tokenStartLine;
        tok.column = tokenStartCol;
        tok.statePath = lastAcceptPath;

        result.allTokens.push_back(tok);
        if (mooreOut != TokenType::IGNORADO) {
            result.emittedTokens.push_back(tok);
        }

        while (pos < lastAcceptPos) {
            advanceLineCol(input[pos], line, col);
            pos++;
        }
    }

    auto endClock = std::chrono::high_resolution_clock::now();
    result.executionTimeMicroseconds =
        std::chrono::duration<double, std::micro>(endClock - startClock).count();

    return result;
}

void MooreTransducer::printScanResult(const std::string& inputLabel, const ScanResult& res, bool showStatePaths) const {
    std::cout << "====================================================================\n";
    std::cout << " ANALISE LEXICA E TRANSDUCAO DE MOORE: " << inputLabel << "\n";
    std::cout << "====================================================================\n";
    std::cout << " Status do Reconhecedor: " << (res.accepted ? "ACEITA (Cadeia lexicamente valida)" : "REJEITA (Erro lexico detectado)") << "\n";
    std::cout << " Tokens emitidos:        " << res.emittedTokens.size()
              << " | Trechos ignorados: " << (res.allTokens.size() - res.emittedTokens.size())
              << " | Erros: " << res.errors.size() << "\n";
    std::cout << " Transicoes percorridas: " << res.totalTransitionsTraversed
              << " | Tempo: " << std::fixed << std::setprecision(2) << res.executionTimeMicroseconds << " us\n";
    std::cout << "--------------------------------------------------------------------\n";

    for (std::size_t i = 0; i < res.allTokens.size(); ++i) {
        const Token& t = res.allTokens[i];
        std::string cleanLex = t.lexeme;
        // Formata quebras de linha e tabs para visualização limpa
        std::string displayLex;
        for (char c : cleanLex) {
            if (c == '\n') displayLex += "\\n";
            else if (c == '\r') displayLex += "\\r";
            else if (c == '\t') displayLex += "\\t";
            else displayLex.push_back(c);
        }

        std::ostringstream posStr;
        posStr << "[L" << t.line << ":C" << t.column << "]";

        std::cout << " " << std::left << std::setw(10) << posStr.str();
        if (t.type == TokenType::IGNORADO) {
            std::cout << std::setw(32) << ("<IGNORADO, \"" + displayLex + "\">");
        } else if (t.type == TokenType::TK_ERRO) {
            std::cout << std::setw(32) << ("<TK_ERRO, \"" + displayLex + "\">");
        } else {
            std::cout << std::setw(32) << ("<" + tokenTypeToString(t.type) + ", " + displayLex + ">");
        }

        if (showStatePaths && !t.statePath.empty()) {
            std::cout << " Caminho: ";
            for (std::size_t k = 0; k < t.statePath.size(); ++k) {
                int stId = t.statePath[k];
                std::cout << dfa.states[stId].name;
                if (k + 1 < t.statePath.size()) std::cout << " -> ";
            }
            int finalSt = t.statePath.back();
            std::cout << " [l(" << dfa.states[finalSt].name << ")=" << tokenTypeToString(dfa.states[finalSt].mooreOutput) << "]";
        }
        std::cout << "\n";

        if (t.type == TokenType::TK_ERRO && !t.errorDetail.empty()) {
            std::cout << "           -> Motivo da Rejeicao: " << t.errorDetail << "\n";
        }
    }
    std::cout << "====================================================================\n\n";
}
