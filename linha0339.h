#ifndef LINHA0339_H
#define LINHA0339_H

#include <string>
#include <vector>

#define NUM_PARADAS 9

struct SegmentoRota {
    int idParadaOrigem;
    int idParadaDestino;
    double distanciaKm;
    double tempoMinPadrao;
};

struct Coordenada {
    double lat;
    double lon;
};

extern const std::string NOMES_PARADAS[NUM_PARADAS];
extern const Coordenada COORDENADAS_PARADAS[NUM_PARADAS];

// Funções
void definirHorarioUsuario(); // <--- NOVA FUNÇÃO
void mostrarMenu();
int obterParadaInicial();
void carregarDadosDoTrajeto(std::vector<SegmentoRota>& segmentos);
void calcularRota(const std::vector<SegmentoRota>& segmentos, int opcaoRota, int idParadaInicial);
void exportarParaHTML(const std::vector<int>& caminhoCalculado, double tempoTotal, std::string tipoRota);

#endif