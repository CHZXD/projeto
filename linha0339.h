#ifndef LINHA0339_H
#define LINHA0339_H

#include <string>
#include <vector>

// Atualizado para 11 para incluir EPTG e EPIG
#define NUM_PARADAS 11 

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
void definirHorarioUsuario();
void mostrarMenu();
int obterParadaInicial();
void carregarDadosDoTrajeto(std::vector<SegmentoRota>& segmentos);
void calcularRota(const std::vector<SegmentoRota>& segmentos, int opcaoRota, int idParadaInicial);
void exportarParaHTML(const std::vector<int>& caminhoCalculado, double tempoTotal, std::string tipoRota);

// Declaração interna para uso nas funções de cálculo (opcional expor, mas bom para organização)
double pesoPadrao(const SegmentoRota& s);
double pesoCurta(const SegmentoRota& s);
double pesoInteligente(const SegmentoRota& s);

#endif