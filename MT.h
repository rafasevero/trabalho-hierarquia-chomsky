#include <iostream>
#include <string>
using namespace std;

// --- DECLARAÇÃO DA SÉTUPLA M = (Q, Σ, Γ, δ, q0, B, F) ---
int Q2[] = {0, 1, 2, 3, 4};
char alfabeto2[] = {'a', 'b'}; // Alfabeto atualizado
char alfabeto_fita[] = {'a', 'b', 'X', 'Y', 'B'}; // Fita atualizada
int Q0 = Q2[0]; // Corrigido de Q[0] para Q2[0]
int F2[] = {4};

bool verifica_maquina_turing(string cadeia) {
    int estado_atual = Q0;
    // O 'B' representa o espaço em branco infinito no final da fita
    string fita = cadeia + "B"; 
    int cabecote = 0;

    cout << "Estado inicial: q" << estado_atual << endl;
    cout << "Fita inicial: " << fita << endl << endl;

    while (true) {
        char caractere_atual = fita[cabecote];
        int estado_anterior = estado_atual;
        char caractere_escrito = caractere_atual;
        char direcao = ' ';

        switch(estado_atual) {
            case 0:
                if(caractere_atual == 'a') { // Trocado '0' por 'a'
                    estado_atual = 1; 
                    caractere_escrito = 'X'; 
                    direcao = 'D';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 3; 
                    caractere_escrito = 'Y'; 
                    direcao = 'D';
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 1:
                if(caractere_atual == 'a') { // Trocado '0' por 'a'
                    estado_atual = 1; 
                    caractere_escrito = 'a'; // Trocado '0' por 'a'
                    direcao = 'D';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 1; 
                    caractere_escrito = 'Y'; 
                    direcao = 'D';
                } else if(caractere_atual == 'b') { // Trocado '1' por 'b'
                    estado_atual = 2; 
                    caractere_escrito = 'Y'; 
                    direcao = 'E'; // Volta para a esquerda
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 2:
                if(caractere_atual == 'a') { // Trocado '0' por 'a'
                    estado_atual = 2; 
                    caractere_escrito = 'a'; // Trocado '0' por 'a'
                    direcao = 'E';
                } else if(caractere_atual == 'Y') {
                    estado_atual = 2; 
                    caractere_escrito = 'Y'; 
                    direcao = 'E';
                } else if(caractere_atual == 'X') {
                    estado_atual = 0; 
                    caractere_escrito = 'X'; 
                    direcao = 'D'; // Bateu na margem, reinicia o ciclo
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 3:
                if(caractere_atual == 'Y') {
                    estado_atual = 3; 
                    caractere_escrito = 'Y'; 
                    direcao = 'D';
                } else if(caractere_atual == 'B') {
                    estado_atual = 4; 
                    caractere_escrito = 'B'; 
                    direcao = 'D';
                } else {
                    cout << "  q" << estado_anterior << " --" << caractere_atual << "--> (transicao nao existe) -> REJEITADA" << endl;
                    return false;
                }
                break;
            case 4:
                // Estado de aceitação atingido, o loop será quebrado abaixo
                break;
        }

        // Corrigido de F[0] para F2[0]
        if (estado_atual == F2[0]) {
            cout << "  q" << estado_anterior << " -- " << caractere_atual << " / " << caractere_escrito << " " << direcao << " --> q" << estado_atual << " (ACEITACAO)" << endl;
            break;
        }

        cout << "  q" << estado_anterior << " -- " << caractere_atual << " / " << caractere_escrito << " " << direcao << " --> q" << estado_atual << endl;
        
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
    
    // Corrigido de F[0] para F2[0]
    return (estado_atual == F2[0]);
}