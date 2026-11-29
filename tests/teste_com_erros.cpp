// Exemplo de código-fonte C++ contendo erros léxicos para demonstração de rejeição
int main() {
    int preco$ = 50;          // Erro léxico: símbolo '$' fora do alfabeto
    double taxa = 12.;        // Erro léxico: ponto flutuante malformado sem dígitos após '.'
    int total@ = preco$ + 10; // Erro léxico: símbolo '@' fora do alfabeto
    /* Comentario de bloco aberto sem fechamento...
    return 0;
}

