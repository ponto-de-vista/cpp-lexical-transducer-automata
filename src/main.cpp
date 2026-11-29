#include "../include/Automata.hpp"
#include "../include/MooreTransducer.hpp"
#include "../include/Token.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

static void runComparison(const DFA& rawDfa, const DFA& minDfa, const std::string& code) {
    MooreTransducer rawTransducer(rawDfa);
    MooreTransducer minTransducer(minDfa);

    ScanResult rawRes = rawTransducer.scan(code);
    ScanResult minRes = minTransducer.scan(code);

    std::cout << "\n--- Comparacao: AFD Nao Minimizado vs. AFD Minimizado ---\n";
    std::cout << "AFD Nao Minimizado: " << rawDfa.states.size() << " estados, "
              << rawDfa.countTransitions() << " transicoes | Tempo: "
              << std::fixed << std::setprecision(2) << rawRes.executionTimeMicroseconds << " us\n";
    std::cout << "AFD Minimizado:     " << minDfa.states.size() << " estados, "
              << minDfa.countTransitions() << " transicoes | Tempo: "
              << std::fixed << std::setprecision(2) << minRes.executionTimeMicroseconds << " us\n\n";

    minTransducer.printScanResult("Resultado da Analise (AFD Minimizado)", minRes, true);
}

int main() {
    // Modulo 1: Construcao do AFN, Conversao (Subconjuntos) e Minimizacao
    NFA nfa = NFA::buildCppSubsetNFA();
    DFA rawDfa = DFA::fromNFA(nfa);
    DFA minDfa = rawDfa.minimize();

    std::cout << "====================================================================\n";
    std::cout << " RECONHECEDOR E TRANSDUTOR LEXICO PARA C++ (AUTOMATOS / MOORE)\n";
    std::cout << "====================================================================\n";
    std::cout << " AFN construido:          " << nfa.states.size() << " estados\n";
    std::cout << " AFD nao minimizado:      " << rawDfa.states.size() << " estados (" << rawDfa.countTransitions() << " transicoes)\n";
    std::cout << " AFD minimizado (Moore):  " << minDfa.states.size() << " estados (" << minDfa.countTransitions() << " transicoes)\n";
    std::cout << "====================================================================\n";

    while (true) {
        std::cout << "\n[1] Analisar cadeia C++ digitada\n";
        std::cout << "[2] Analisar arquivo .cpp\n";
        std::cout << "[0] Sair\n";
        std::cout << "Opcao: ";

        std::string opt;
        if (!std::getline(std::cin, opt) || opt == "0") {
            break;
        }

        if (opt == "1") {
            std::cout << "Digite a cadeia de entrada: ";
            std::string code;
            if (std::getline(std::cin, code)) {
                runComparison(rawDfa, minDfa, code);
            }
        } else if (opt == "2") {
            std::cout << "Caminho do arquivo (ex: examples/exemplo_valido.cpp): ";
            std::string path;
            if (std::getline(std::cin, path)) {
                std::ifstream ifs(path);
                if (!ifs.is_open()) {
                    std::cout << "Erro ao abrir o arquivo: " << path << "\n";
                } else {
                    std::ostringstream buf;
                    buf << ifs.rdbuf();
                    runComparison(rawDfa, minDfa, buf.str());
                }
            }
        } else {
            std::cout << "Opcao invalida.\n";
        }
    }

    return 0;
}
