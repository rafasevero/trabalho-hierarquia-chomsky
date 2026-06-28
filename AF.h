#include <iostream>
#include <string>
using namespace std;

// --- DECLARAÇÃO DA QUINTUPLA M = (Q, Σ, δ, q0, F) ---
int Q[] = {0, 1, 2, 3};
char alfabeto[] = {'a', 'b', 'c'};
int q0 = Q[0];
int F[] = {0, 2, 3};

bool verifica_automato_finito(string cadeia) {
    int estado_atual = q0;

    cout << "Estado inicial: q" << estado_atual << endl;

    for (int i = 0; i < cadeia.length(); i++) {
        char caractere_atual = cadeia[i];
        int estado_anterior = estado_atual;

        switch(estado_atual) {
            case 0:
                if(caractere_atual == alfabeto[0]) {
                    estado_atual = 1;
                } else if(caractere_atual == alfabeto[2]) {
                    estado_atual = 3;
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 1:
                if(caractere_atual == alfabeto[1]) {
                    estado_atual = 2;
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 2:
                cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                return false;
            case 3:
                if(caractere_atual == alfabeto[2]) {
                    estado_atual = 3;
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
        }
        cout << "  q" << estado_anterior << " --" << caractere_atual << "--> q" << estado_atual << endl;
    }
    
    return (estado_atual == 0 || estado_atual == 2 || estado_atual == 3);
}