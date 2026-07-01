#include <iostream>
#include <string>
using namespace std;

// --- DECLARAÇÃO DA SÉTUPLA M = (Q, Σ, Γ, δ, q0, B, F) ---
int Q2[] = {0, 1, 2, 3, 4};
char alfabeto2[] = {'a', 'b'};
char alfabeto_fita[] = {'a', 'b', 'X', 'Y', 'B'};
int Q0 = Q2[0];
int F2[] = {4};

void imprimirFitaMT(string fita, int cabecote) {
    cout << "Fita:     ";
    for (int i = 0; i < fita.length(); i++) {
        cout << "| " << fita[i] << " ";
    }
    cout << "|" << endl;

    cout << "Cabecote: ";
    for (int i = 0; i < fita.length(); i++) {
        if (i == cabecote) {
            cout << "  ^ ";
        } 
        else {
            cout << "    ";
        }
    }
    cout << endl;
}

bool verifica_maquina_turing(string cadeia) {
    int estado_atual = Q0;
    string fita = cadeia + "B"; 
    int cabecote = 0;
    int passo = 1; // contador de passos igual o all

    while (true) {
        cout << "---------------------------------------------------" << endl;
        cout << "Passo " << passo++ << " | Estado: q" << estado_atual << endl;
        imprimirFitaMT(fita, cabecote);

        if (estado_atual == F2[0]) {
            return true; 
        }

        if (cabecote < 0) {
            cout << "Cabecote caiu da fita pela esquerda! REJEITADO" << endl;
            return false;
        }

        char caractere_atual = fita[cabecote];
        int estado_anterior = estado_atual;
        char caractere_escrito = caractere_atual;
        char direcao = ' ';

        switch(estado_atual) {
            case 0:
                if(caractere_atual == 'a') {
                    estado_atual = 1; caractere_escrito = 'X'; direcao = 'D';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 3; caractere_escrito = 'Y'; direcao = 'D';
                } else {
                    cout << "REJEITADO" << endl;
                    return false;
                }
                break;
            case 1:
                if(caractere_atual == 'a') {
                    estado_atual = 1; caractere_escrito = 'a'; direcao = 'D';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 1; caractere_escrito = 'Y'; direcao = 'D';
                } else if(caractere_atual == 'b') {
                    estado_atual = 2; caractere_escrito = 'Y'; direcao = 'E';
                } else {
                    cout << "REJEITADO" << endl;
                    return false;
                }
                break;
            case 2:
                if(caractere_atual == 'a') {
                    estado_atual = 2; caractere_escrito = 'a'; direcao = 'E';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 2; caractere_escrito = 'Y'; direcao = 'E';
                } else if(caractere_atual == 'X') {
                    estado_atual = 0; caractere_escrito = 'X'; direcao = 'D';
                } else {
                    cout << "REJEITADO" << endl;
                    return false;
                }
                break;
            case 3:
                if(caractere_atual == 'Y') {
                    estado_atual = 3; caractere_escrito = 'Y'; direcao = 'D';
                } else if(caractere_atual == 'B') {
                    estado_atual = 4; caractere_escrito = 'B'; direcao = 'D';
                } else {
                    cout << "REJEITADO" << endl;
                    return false;
                }
                break;
        }

        string direcao_str;

        if (direcao == 'D') {
            direcao_str = "direita";
        } else {
            direcao_str = "esquerda";
        }
        
        cout << "Transicao: (q" << estado_anterior << ", " << caractere_atual << ") -> (q" << estado_atual << ", marca " << caractere_escrito << ", " << direcao_str << ")" << endl;
        
        fita[cabecote] = caractere_escrito;
        
        if (direcao == 'D') {
            cabecote++;
        } else if (direcao == 'E') {
            cabecote--;
        }

        if (cabecote == fita.length()) {
            fita += "B";
        }
    }
}