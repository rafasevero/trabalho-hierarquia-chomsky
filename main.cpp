#include <iostream>
#include <string>
#include "AF.h"
#include "AAP.h"
#include "ALL.h"
#include "MT.h"

using namespace std;

// Função de entrada ajustada
string entrada_cadeia() {
    string cadeia;
    cout << "\nINSIRA A CADEIA PARA VERIFICAR (MAX 100): ";
    cin >> cadeia;
    
    while(cadeia.length() > 100) {
        cout << "ERRO: A CADEIA EXCEDEU O TAMANHO MAXIMO!" << endl;
        cout << "INSIRA UMA CADEIA QUE NAO ULTRAPASSE 100 CARACTERES: ";
        cin >> cadeia;
    }
    return cadeia;
}

int main() {
    int opcao;
    AutomatoLinearmenteLimitado t;
    AutomatoPilha p;
    string cadeia;
    
    cout << "--- SIMULADOR COMPLETO DA HIERARQUIA DE CHOMSKY ---" << endl;
    
    cadeia = entrada_cadeia();

    do { 
        cout << "\nAS LINGUAGENS DE CADA NIVEL DA HIERARQUIA SAO: " << endl;
        cout << "3 - NIVEL 3 (AUTOMATO FINITO): (AB | C*)" << endl;
        cout << "2 - NIVEL 2 (AUTOMATO A PILHA): A^n C+ B^n" << endl;
        cout << "1 - NIVEL 1 (AUTOMATO LINEARMENTE LIMITADO): A^n B^n C^n" << endl;
        cout << "0 - NIVEL 0 (MAQUINA DE TURING): A^n B^n" << endl;
        cout << "4 - SAIR DO PROGRAMA" << endl;
        cout << "---------------------------------------------------" << endl;
        cout << "INSIRA QUAL NIVEL DE HIERARQUIA VOCE QUER VERIFICAR: ";
        cin >> opcao;

        if (opcao >= 0 && opcao <= 3) {
            bool resultado = false;
    
            switch (opcao) {
                case 0: 
                    resultado = verifica_maquina_turing(cadeia);
                    break;
                case 1:
                    resultado = verificaAutomatoLinearmenteLimitado(t, cadeia);
                    break;
                case 2:
                    resultado = verificaAutomatoAPilha(cadeia, p);
                    break;
                case 3:
                    resultado = verifica_automato_finito(cadeia);
                    break;
                case 4:
                    cout << "ENCERRANDO AS ATIVIDADES..." << endl;
                    break;

            }
            
            cout << "\n---------------- RESULTADO ----------------" << endl;
            if (resultado) {
                cout << "[+] CADEIA ACEITA PARA ESTE NIVEL DA HIERARQUIA :)" << endl;
            } else {
                cout << "[-] CADEIA REJEITADA PARA ESTE NIVEL DA HIERARQUIA :(" << endl;
            }
            cout << "-------------------------------------------" << endl;
            
        } else {
            cout << "OPCAO INVALIDA! Por favor, digite um numero entre 0 e 4." << endl;
        }
        
    } while(opcao != 4);
    
    return 0;
}