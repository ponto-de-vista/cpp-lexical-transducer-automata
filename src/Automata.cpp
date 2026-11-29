#include "../include/Automata.hpp"
#include <queue>

NFA::NFA() : startState(0) {}

int NFA::addState(const std::string& label, bool isAccepting, TokenType output) {
    int id = static_cast<int>(states.size());
    NFAState st;
    st.id = id;
    st.label = label.empty() ? ("s" + std::to_string(id)) : label;
    st.isAccepting = isAccepting;
    st.tokenOutput = output;
    states.push_back(st);
    return id;
}

void NFA::addTransition(int from, char symbol, int to) {
    states[from].transitions[symbol].insert(to);
    alphabet.insert(symbol);
}

void NFA::addClassTransition(int from, const std::string& chars, int to) {
    for (char c : chars) {
        addTransition(from, c, to);
    }
}

void NFA::addEpsilonTransition(int from, int to) {
    states[from].epsilonTransitions.insert(to);
}

std::set<int> NFA::epsilonClosure(int state) const {
    std::set<int> closure;
    closure.insert(state);
    return epsilonClosure(closure);
}

std::set<int> NFA::epsilonClosure(const std::set<int>& stateSet) const {
    std::set<int> closure = stateSet;
    std::queue<int> q;
    for (int s : stateSet) {
        q.push(s);
    }
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        for (int next : states[curr].epsilonTransitions) {
            if (closure.find(next) == closure.end()) {
                closure.insert(next);
                q.push(next);
            }
        }
    }
    return closure;
}

std::set<int> NFA::move(const std::set<int>& stateSet, char symbol) const {
    std::set<int> result;
    for (int s : stateSet) {
        auto it = states[s].transitions.find(symbol);
        if (it != states[s].transitions.end()) {
            result.insert(it->second.begin(), it->second.end());
        }
    }
    return result;
}

bool NFA::isValidCppAlphabetChar(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) return true;
    if (c == '_') return true;
    if (c >= '0' && c <= '9') return true;
    const std::string ops = "+-*/%=<>!&|:";
    if (ops.find(c) != std::string::npos) return true;
    const std::string delims = "(){}[];,.";
    if (delims.find(c) != std::string::npos) return true;
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') return true;
    return false;
}

NFA NFA::buildCppSubsetNFA() {
    NFA nfa;
    int q0 = nfa.addState("q0", false, TokenType::NONE);
    nfa.startState = q0;

    std::string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string digits = "0123456789";
    std::string identStart = letters + "_";
    std::string identBody = letters + digits + "_";
    std::string whitespaces = " \t\r\n";

    std::string allCommentChars;
    for (int c = 32; c <= 126; ++c) {
        allCommentChars.push_back(static_cast<char>(c));
    }
    allCommentChars += "\t\r\n";

    // 1. Identificadores e Palavras-Chave: [a-zA-Z_][a-zA-Z0-9_]*
    int idStart = nfa.addState("nfa_id_start");
    int idFirst = nfa.addState("q_id_first", true, TokenType::TK_ID);
    int idLoop  = nfa.addState("q_id_loop", true, TokenType::TK_ID);
    nfa.addEpsilonTransition(q0, idStart);
    nfa.addClassTransition(idStart, identStart, idFirst);
    nfa.addClassTransition(idFirst, identBody, idLoop);
    nfa.addClassTransition(idLoop, identBody, idLoop);

    // 2. Numeros Inteiros: [0-9]+
    int intStart = nfa.addState("nfa_int_start");
    int intFirst = nfa.addState("q_int_first", true, TokenType::TK_INT);
    int intLoop  = nfa.addState("q_int_loop", true, TokenType::TK_INT);
    nfa.addEpsilonTransition(q0, intStart);
    nfa.addClassTransition(intStart, digits, intFirst);
    nfa.addClassTransition(intFirst, digits, intLoop);
    nfa.addClassTransition(intLoop, digits, intLoop);

    // 3. Ponto Flutuante: [0-9]+\.[0-9]+([eE][+-]?[0-9]+)?
    int flStart   = nfa.addState("nfa_float_start");
    int flIntPart = nfa.addState("nfa_float_int");
    int flDot     = nfa.addState("q_ponto");
    int flFrac1   = nfa.addState("q_float_1", true, TokenType::TK_FLOAT);
    int flFracN   = nfa.addState("q_float_n", true, TokenType::TK_FLOAT);
    int flExp     = nfa.addState("q_exp");
    int flSign    = nfa.addState("q_sinal");
    int flExpD1   = nfa.addState("q_float_exp_1", true, TokenType::TK_FLOAT);
    int flExpDN   = nfa.addState("q_float_exp_n", true, TokenType::TK_FLOAT);

    nfa.addEpsilonTransition(q0, flStart);
    nfa.addClassTransition(flStart, digits, flIntPart);
    nfa.addClassTransition(flIntPart, digits, flIntPart);
    nfa.addTransition(flIntPart, '.', flDot);
    nfa.addClassTransition(flDot, digits, flFrac1);
    nfa.addClassTransition(flFrac1, digits, flFracN);
    nfa.addClassTransition(flFracN, digits, flFracN);

    nfa.addClassTransition(flFrac1, "eE", flExp);
    nfa.addClassTransition(flFracN, "eE", flExp);
    nfa.addClassTransition(flExp, "+-", flSign);
    nfa.addClassTransition(flExp, digits, flExpD1);
    nfa.addClassTransition(flSign, digits, flExpD1);
    nfa.addClassTransition(flExpD1, digits, flExpDN);
    nfa.addClassTransition(flExpDN, digits, flExpDN);

    // 4. Espacos em Branco: [ \t\r\n]+
    int wsStart = nfa.addState("nfa_ws_start");
    int wsFirst = nfa.addState("q_ws_1", true, TokenType::IGNORADO);
    int wsLoop  = nfa.addState("q_ws_n", true, TokenType::IGNORADO);
    nfa.addEpsilonTransition(q0, wsStart);
    nfa.addClassTransition(wsStart, whitespaces, wsFirst);
    nfa.addClassTransition(wsFirst, whitespaces, wsLoop);
    nfa.addClassTransition(wsLoop, whitespaces, wsLoop);

    // 5. Comentarios (// e /* ... */) e Divisao (/)
    int divStart = nfa.addState("nfa_div_start");
    int divEnd   = nfa.addState("c1_div", true, TokenType::TK_OP);
    nfa.addEpsilonTransition(q0, divStart);
    nfa.addTransition(divStart, '/', divEnd);

    // Comentario de linha aceita qualquer byte exceto \n e \r (incluindo acentos UTF-8)
    int lcStart  = nfa.addState("nfa_lc_start");
    int lcSlash1 = nfa.addState("nfa_lc_s1");
    int lcBody   = nfa.addState("c2_comentario_linha", true, TokenType::IGNORADO);
    nfa.addEpsilonTransition(q0, lcStart);
    nfa.addTransition(lcStart, '/', lcSlash1);
    nfa.addTransition(lcSlash1, '/', lcBody);
    for (int b = 1; b <= 255; ++b) {
        char c = static_cast<char>(b);
        if (c != '\n' && c != '\r') {
            nfa.addTransition(lcBody, c, lcBody);
        }
    }

    // Comentario de bloco aceita qualquer byte (incluindo acentos UTF-8 e quebras de linha)
    int bcStart = nfa.addState("nfa_bc_start");
    int bcSlash = nfa.addState("nfa_bc_slash");
    int bcBody  = nfa.addState("c3_bloco_corpo");
    int bcStar  = nfa.addState("c4_bloco_asterisco");
    int bcEnd   = nfa.addState("c5_comentario_bloco", true, TokenType::IGNORADO);
    nfa.addEpsilonTransition(q0, bcStart);
    nfa.addTransition(bcStart, '/', bcSlash);
    nfa.addTransition(bcSlash, '*', bcBody);
    for (int b = 1; b <= 255; ++b) {
        char c = static_cast<char>(b);
        if (c != '*') {
            nfa.addTransition(bcBody, c, bcBody);
        }
    }
    nfa.addTransition(bcBody, '*', bcStar);
    nfa.addTransition(bcStar, '*', bcStar);
    for (int b = 1; b <= 255; ++b) {
        char c = static_cast<char>(b);
        if (c != '*' && c != '/') {
            nfa.addTransition(bcStar, c, bcBody);
        }
    }
    nfa.addTransition(bcStar, '/', bcEnd);

    // 6. Operadores Compostos (TK_OP_COMP)
    const std::vector<std::string> compOps = {
        "==", "!=", "<=", ">=", "&&", "||", "++", "--", "::", "->", "<<", ">>"
    };
    for (const std::string& op : compOps) {
        int s0 = nfa.addState("nfa_op_" + op + "_0");
        int s1 = nfa.addState("nfa_op_" + op + "_1");
        int s2 = nfa.addState("q_op_comp_" + op, true, TokenType::TK_OP_COMP);
        nfa.addEpsilonTransition(q0, s0);
        nfa.addTransition(s0, op[0], s1);
        nfa.addTransition(s1, op[1], s2);
    }

    // 7. Operadores Simples (TK_OP)
    const std::string simpleOps = "+-*/%=<>!";
    for (char op : simpleOps) {
        if (op == '/') continue;
        int s0 = nfa.addState(std::string("nfa_sop_") + op);
        int s1 = nfa.addState(std::string("q_op_") + op, true, TokenType::TK_OP);
        nfa.addEpsilonTransition(q0, s0);
        nfa.addTransition(s0, op, s1);
    }

    // 8. Delimitadores (TK_DELIM)
    const std::string delims = "(){}[];,.";
    for (char d : delims) {
        int s0 = nfa.addState(std::string("nfa_delim_") + d);
        int s1 = nfa.addState(std::string("q_delim_") + d, true, TokenType::TK_DELIM);
        nfa.addEpsilonTransition(q0, s0);
        nfa.addTransition(s0, d, s1);
    }

    return nfa;
}

DFA::DFA() : startState(0) {}

int DFA::getNextState(int currentState, char symbol) const {
    if (currentState < 0 || currentState >= static_cast<int>(states.size())) {
        return -1;
    }
    auto it = states[currentState].transitions.find(symbol);
    if (it == states[currentState].transitions.end()) {
        return -1;
    }
    return it->second;
}

int DFA::countTransitions() const {
    int total = 0;
    for (const auto& s : states) {
        total += static_cast<int>(s.transitions.size());
    }
    return total;
}

static std::string deriveStateName(int id, const std::set<int>& subset, const NFA& nfa, TokenType out, bool isStart) {
    if (isStart) return "q0";
    for (int nfaId : subset) {
        const std::string& lbl = nfa.states[nfaId].label;
        if (lbl == "q_ponto") return "q_ponto";
        if (lbl == "q_exp") return "q_exp";
        if (lbl == "q_sinal") return "q_sinal";
        if (lbl == "q_float_exp_1" || lbl == "q_float_exp_n") return "q_float_exp";
        if (lbl == "q_float_1" || lbl == "q_float_n") return "q_float";
        if (lbl == "c1_div") return "c1";
        if (lbl == "c2_comentario_linha") return "c2";
        if (lbl == "c3_bloco_corpo") return "c3";
        if (lbl == "c4_bloco_asterisco") return "c4";
        if (lbl == "c5_comentario_bloco") return "c5";
    }
    switch (out) {
        case TokenType::TK_ID:      return "q_id";
        case TokenType::TK_INT:     return "q_int";
        case TokenType::TK_FLOAT:   return "q_float";
        case TokenType::TK_OP_COMP: return "q_op_comp";
        case TokenType::TK_OP:      return "q_op";
        case TokenType::TK_DELIM:   return "q_delim";
        case TokenType::IGNORADO:   return "q_ws";
        default:                    return "q_" + std::to_string(id);
    }
}

DFA DFA::fromNFA(const NFA& nfa) {
    DFA dfa;
    dfa.alphabet = nfa.alphabet;

    std::map<std::set<int>, int> subsetToId;
    std::queue<std::set<int>> worklist;

    std::set<int> startSubset = nfa.epsilonClosure(nfa.startState);
    subsetToId[startSubset] = 0;
    worklist.push(startSubset);

    auto createDFAState = [&](int id, const std::set<int>& subset) {
        DFAState st;
        st.id = id;
        st.nfaSubsets = subset;
        st.isAccepting = false;
        st.mooreOutput = TokenType::NONE;
        st.isUnclosedCommentTrap = false;

        int bestPrio = 999;
        for (int nfaId : subset) {
            const NFAState& ns = nfa.states[nfaId];
            if (ns.label == "c3_bloco_corpo" || ns.label == "c4_bloco_asterisco") {
                st.isUnclosedCommentTrap = true;
            }
            if (ns.isAccepting) {
                st.isAccepting = true;
                int prio = tokenPriority(ns.tokenOutput);
                if (prio < bestPrio) {
                    bestPrio = prio;
                    st.mooreOutput = ns.tokenOutput;
                }
            }
        }
        st.name = deriveStateName(id, subset, nfa, st.mooreOutput, id == 0);
        return st;
    };

    dfa.states.push_back(createDFAState(0, startSubset));
    dfa.startState = 0;

    while (!worklist.empty()) {
        std::set<int> currSubset = worklist.front();
        worklist.pop();
        int currId = subsetToId[currSubset];

        for (char sym : nfa.alphabet) {
            std::set<int> moved = nfa.move(currSubset, sym);
            if (moved.empty()) continue;

            std::set<int> nextSubset = nfa.epsilonClosure(moved);
            int nextId = -1;
            auto it = subsetToId.find(nextSubset);
            if (it == subsetToId.end()) {
                nextId = static_cast<int>(dfa.states.size());
                subsetToId[nextSubset] = nextId;
                dfa.states.push_back(createDFAState(nextId, nextSubset));
                worklist.push(nextSubset);
            } else {
                nextId = it->second;
            }
            dfa.states[currId].transitions[sym] = nextId;
        }
    }

    return dfa;
}

DFA DFA::minimize() const {
    int n = static_cast<int>(states.size());
    if (n == 0) return *this;

    std::vector<int> partition(n, 0);
    std::map<std::pair<int, bool>, int> initialGroupMap;
    int numPartitions = 0;

    for (int i = 0; i < n; ++i) {
        std::pair<int, bool> key = {
            static_cast<int>(states[i].mooreOutput),
            states[i].isUnclosedCommentTrap
        };
        if (initialGroupMap.find(key) == initialGroupMap.end()) {
            initialGroupMap[key] = numPartitions++;
        }
        partition[i] = initialGroupMap[key];
    }

    bool changed = true;
    while (changed) {
        changed = false;
        std::vector<int> newPartition(n, 0);
        int nextPartCount = 0;
        std::map<std::pair<int, std::vector<int>>, int> signatureToPart;

        for (int i = 0; i < n; ++i) {
            std::vector<int> transSig;
            transSig.reserve(alphabet.size());
            for (char sym : alphabet) {
                int target = getNextState(i, sym);
                int targetPart = (target == -1) ? -1 : partition[target];
                transSig.push_back(targetPart);
            }

            std::pair<int, std::vector<int>> key = {partition[i], transSig};
            auto it = signatureToPart.find(key);
            if (it == signatureToPart.end()) {
                signatureToPart[key] = nextPartCount;
                newPartition[i] = nextPartCount;
                nextPartCount++;
            } else {
                newPartition[i] = it->second;
            }
        }

        if (nextPartCount != numPartitions) {
            changed = true;
            numPartitions = nextPartCount;
            partition = newPartition;
        }
    }

    std::vector<int> partRemap(numPartitions, -1);
    int nextId = 0;
    partRemap[partition[startState]] = nextId++;
    for (int i = 0; i < n; ++i) {
        int p = partition[i];
        if (partRemap[p] == -1) {
            partRemap[p] = nextId++;
        }
    }
    for (int i = 0; i < n; ++i) {
        partition[i] = partRemap[partition[i]];
    }

    DFA minDfa;
    minDfa.alphabet = alphabet;
    minDfa.startState = 0;
    minDfa.states.resize(numPartitions);

    std::vector<bool> initialized(numPartitions, false);
    for (int i = 0; i < n; ++i) {
        int p = partition[i];
        minDfa.states[p].nfaSubsets.insert(states[i].nfaSubsets.begin(), states[i].nfaSubsets.end());
        if (!initialized[p]) {
            initialized[p] = true;
            minDfa.states[p].id = p;
            minDfa.states[p].isAccepting = states[i].isAccepting;
            minDfa.states[p].mooreOutput = states[i].mooreOutput;
            minDfa.states[p].isUnclosedCommentTrap = states[i].isUnclosedCommentTrap;
            minDfa.states[p].name = states[i].name;

            for (const auto& kv : states[i].transitions) {
                minDfa.states[p].transitions[kv.first] = partition[kv.second];
            }
        }
    }

    return minDfa;
}
