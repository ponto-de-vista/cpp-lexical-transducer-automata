#ifndef AUTOMATA_HPP
#define AUTOMATA_HPP

#include "Token.hpp"
#include <map>
#include <set>
#include <string>
#include <vector>

struct NFAState {
    int id;
    std::string label;
    bool isAccepting;
    TokenType tokenOutput;
    std::map<char, std::set<int>> transitions;
    std::set<int> epsilonTransitions;
};

class NFA {
public:
    int startState;
    std::vector<NFAState> states;
    std::set<char> alphabet;

    NFA();
    int addState(const std::string& label = "", bool isAccepting = false, TokenType output = TokenType::NONE);
    void addTransition(int from, char symbol, int to);
    void addClassTransition(int from, const std::string& chars, int to);
    void addEpsilonTransition(int from, int to);

    std::set<int> epsilonClosure(int state) const;
    std::set<int> epsilonClosure(const std::set<int>& stateSet) const;
    std::set<int> move(const std::set<int>& stateSet, char symbol) const;

    static NFA buildCppSubsetNFA();
    static bool isValidCppAlphabetChar(char c);
};

struct DFAState {
    int id;
    std::string name;
    bool isAccepting;
    TokenType mooreOutput; // Funcao de saida lambda(q) -> Delta
    std::map<char, int> transitions;
    std::set<int> nfaSubsets;
    bool isUnclosedCommentTrap;
};

class DFA {
public:
    int startState;
    std::vector<DFAState> states;
    std::set<char> alphabet;

    DFA();
    int getNextState(int currentState, char symbol) const;
    int countTransitions() const;

    // Conversao AFN -> AFD (Construcao de Subconjuntos)
    static DFA fromNFA(const NFA& nfa);

    // Minimizacao de Estados do AFD / Transdutor de Moore
    DFA minimize() const;
};

#endif // AUTOMATA_HPP
