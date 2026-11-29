// Exemplo de código-fonte C++ válido para teste do Reconhecedor e Transdutor de Moore
class MotorFisico {
    int iteracoes = 100;
    double gravidade = 9.81e0;
    double tolerancia = 1.5e-4;
    bool ativo = true;

    /* Calcula a velocidade final do corpo
       Testando asteriscos internos: ** ok ** */
    double atualizar(double delta_t, int passo_atual) {
        if (passo_atual == 0 || !ativo) {
            return 0.0;
        }
        while (iteracoes >= 1 && delta_t != 0.0) {
            gravidade = gravidade + (delta_t / 2.0);
            iteracoes--;
        }
        return gravidade;
    }
};


