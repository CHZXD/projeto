#include <iostream>
#include <vector>
#include "linha0339.h"

using namespace std;

int main() {
    vector<SegmentoRota> grafo;
    carregarDadosDoTrajeto(grafo);

    cout << "==================================" << endl;
    cout << "   SISTEMA LINHA 0.339 - SIMULADOR" << endl;
    cout << "==================================" << endl;

    // 1. Pergunta o horário logo no início
    definirHorarioUsuario();

    int usuarioOnde = obterParadaInicial();
    
    int opcao = -1;
    while (opcao != 0) {
        mostrarMenu();
        cout << "Opcao: ";
        cin >> opcao;

        if (opcao >= 1 && opcao <= 3) {
            calcularRota(grafo, opcao, usuarioOnde);
        } 
        else if (opcao == 4) {
            // Opção extra para mudar o horário sem reiniciar
            definirHorarioUsuario();
        }
        else if (opcao != 0) {
            cout << "Invalido." << endl;
        }
    }
    return 0;
}