#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <cmath>


#include "linha0339.h"

using namespace std;

// --- CONFIGURAÇÃO DA API ---
const string API_TOKEN = "pk.2796d23d220d9ca3b361c817f58a9664"; // <--- NÃO ESQUEÇA DE COLOCAR SEU TOKEN

// --- VARIÁVEL GLOBAL DE TEMPO (Agora é double para aceitar 5.5) ---
double HORA_SIMULADA = 12.0; 

// --- DADOS ---
const string NOMES_PARADAS[NUM_PARADAS] = {
    "Terminal Setor P Sul", 
    "Av. Helio Prates", 
    "Via Estrutural (Entrada)", 
    "Cruzeiro / Sudoeste", 
    "Eixo Monumental", 
    "Setor Hoteleiro Norte", 
    "L2 Norte", 
    "UnB - ICC Norte", 
    "Terminal Asa Norte"
};

const Coordenada COORDENADAS_PARADAS[NUM_PARADAS] = {
    {-15.8456, -48.1123}, {-15.8130, -48.0650}, {-15.7950, -47.9900}, 
    {-15.7900, -47.9400}, {-15.7895, -47.8920}, {-15.7870, -47.8850}, 
    {-15.7700, -47.8750}, {-15.7630, -47.8700}, {-15.7480, -47.8800}  
};

// --- INTERFACE DE HORÁRIO ATUALIZADA ---

void definirHorarioUsuario() {
    cout << "\n==================================" << endl;
    cout << "      CONFIGURACAO DE TEMPO       " << endl;
    cout << "==================================" << endl;
    cout << "O onibus opera das 05:30 as 21:30." << endl;
    cout << "Dica: Para 5:30, digite 5.5 | Para 21:30, digite 21.5" << endl;
    
    while (true) {
        cout << "Que horas sao na simulacao? ";
        cin >> HORA_SIMULADA;

        // Validação exata: 5.5 (5:30) até 21.5 (21:30)
        if (HORA_SIMULADA >= 5.5 && HORA_SIMULADA <= 21.5) {
            break;
        } else {
            cout << ">> Erro: Horario fora de operacao!" << endl;
            cout << ">> Digite um valor entre 5.5 (5:30) e 21.5 (21:30)." << endl;
        }
    }
}

int obterParadaInicial() {
    int escolha;
    cout << "\n==================================" << endl;
    cout << "   ESCOLHA SEU PONTO DE PARTIDA   " << endl;
    cout << "==================================" << endl;
    
    for (int i = 0; i < 7; ++i) {
        cout << " [" << i << "] " << NOMES_PARADAS[i] << endl;
    }
    cout << "----------------------------------" << endl;
    cout << "Digite o numero da parada: ";
    cin >> escolha;
    
    if (escolha >= 0 && escolha < 7) {
        return escolha;
    } else {
        cout << ">> Opcao invalida. Iniciando do P Sul (0)." << endl;
        return 0;
    }
}

bool ehHorarioDePico() {
    // Pico Manhã: 06:00 as 09:00 | Pico Tarde: 17:00 as 19:00
    return (HORA_SIMULADA >= 6.0 && HORA_SIMULADA <= 9.0) || (HORA_SIMULADA >= 17.0 && HORA_SIMULADA <= 19.0);
}

// --- HTML EXPORT ---
void exportarParaHTML(const vector<int>& caminhoCalculado, double tempoTotal, string tipoRota) {
    ofstream arquivo("mapa_simulacao.html");
    if (!arquivo.is_open()) return;

    arquivo << "<!DOCTYPE html><html lang='pt-br'><head><meta charset='UTF-8'>";
    arquivo << "<title>Simulacao de Rota " << HORA_SIMULADA << "h</title>";
    arquivo << "<link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' />";
    arquivo << "<script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>";
    arquivo << "<script src='https://unpkg.com/leaflet-routing-machine@latest/dist/leaflet-routing-machine.js'></script>"; 
    arquivo << "<link rel='stylesheet' href='https://unpkg.com/leaflet-routing-machine@latest/dist/leaflet-routing-machine.css' />";
    arquivo << "<style>body{font-family:'Segoe UI';margin:0;display:flex;height:100vh} #sidebar{width:320px;background:#2c3e50;color:white;padding:20px} #map{flex-grow:1} .alert{padding:10px;border-radius:5px;margin-bottom:20px;text-align:center;font-weight:bold} .alert-danger{background:#e74c3c} .alert-success{background:#27ae60} .stop{background:#34495e;padding:10px;margin:5px 0;border-left:4px solid #3498db} .leaflet-routing-container{display:none!important}</style></head><body>";

    arquivo << "<div id='sidebar'><h2>Rota Simulada</h2>";
    
    // Mostra o horário formatado (ex: 5.5 vira 5h30)
    double horaInteira;
    double minutos = modf(HORA_SIMULADA, &horaInteira) * 60;
    
    if (ehHorarioDePico()) {
        arquivo << "<div class='alert alert-danger'>HORARIO: " << (int)horaInteira << "h" << (int)minutos << "<br>PICO: Trânsito Pesado</div>";
    } else {
        arquivo << "<div class='alert alert-success'>HORARIO: " << (int)horaInteira << "h" << (int)minutos << "<br>NORMAL: Trânsito Livre</div>";
    }

    arquivo << "<p><strong>Opcao:</strong> " << tipoRota << "</p>";
    arquivo << "<p><strong>Estimativa (Algoritmo):</strong> " << (int)tempoTotal << " min</p>";

    for(size_t i=0; i<caminhoCalculado.size(); ++i) 
        arquivo << "<div class='stop'>" << (i+1) << ". " << NOMES_PARADAS[caminhoCalculado[i]] << "</div>";
    
    arquivo << "</div><div id='map'></div>";

    arquivo << "<script>var apiKey = '" << API_TOKEN << "';";
    int start = caminhoCalculado.front();
    arquivo << "var map = L.map('map').setView([" << COORDENADAS_PARADAS[start].lat << "," << COORDENADAS_PARADAS[start].lon << "],13);";
    arquivo << "L.tileLayer('https://{s}-tiles.locationiq.com/v3/streets/r/{z}/{x}/{y}.png?key='+apiKey,{attribution:'LocationIQ'}).addTo(map);";
    arquivo << "L.Routing.control({waypoints:[";
    for(int id : caminhoCalculado) arquivo << "L.latLng(" << COORDENADAS_PARADAS[id].lat << "," << COORDENADAS_PARADAS[id].lon << "),";
    arquivo << "], router: L.Routing.osrmv1({serviceUrl:'https://us1.locationiq.com/v1/directions',profile:'driving',requestParameters:{key:apiKey,overview:'full',geometries:'polyline'}}), lineOptions:{styles:[{color:'#007AFF',weight:6}]}, createMarker: function(i,wp){return L.marker(wp.latLng).bindPopup('P'+(i+1));}, addWaypoints:false, fitSelectedRoutes:true}).addTo(map);";
    arquivo << "</script></body></html>";
    arquivo.close();

    #ifdef _WIN32
        system("start mapa_simulacao.html");
    #else
        system("xdg-open mapa_simulacao.html");
    #endif
}

// --- LÓGICA DE ROTAS ---
void carregarDadosDoTrajeto(vector<SegmentoRota>& segmentos) {
    segmentos.push_back({0, 1, 8.5, 12.0}); 
    segmentos.push_back({1, 2, 7.0, 10.0}); 
    
    // GARGALO: Estrutural (2) -> Cruzeiro (3)
    segmentos.push_back({2, 3, 5.5, 6.0}); // Rota Principal

    // DESVIO INTELIGENTE: Estrutural (2) -> Eixo (4) via SIA/Jockey
    segmentos.push_back({2, 4, 12.0, 15.0}); 

    segmentos.push_back({3, 4, 3.0, 5.0});
    segmentos.push_back({4, 5, 2.0, 4.0});
    segmentos.push_back({5, 6, 3.5, 6.0});
    segmentos.push_back({6, 7, 2.0, 3.0});
    
    // Conexão alternativa
    segmentos.push_back({3, 5, 4.5, 7.0});
}

double pesoPadrao(const SegmentoRota& s) {
    if (ehHorarioDePico() && s.idParadaOrigem == 2 && s.idParadaDestino == 3) return s.tempoMinPadrao * 5.0; 
    return ehHorarioDePico() ? s.tempoMinPadrao * 1.5 : s.tempoMinPadrao;
}

double pesoCurta(const SegmentoRota& s) { return s.distanciaKm; }

double pesoInteligente(const SegmentoRota& s) {
    if (ehHorarioDePico() && s.idParadaOrigem == 2 && s.idParadaDestino == 3) return s.tempoMinPadrao * 5.0;
    return s.tempoMinPadrao;
}

void calcularPercursoMinimo(const vector<SegmentoRota>& segmentos, int inicio, string nomeRota, double (*funcPeso)(const SegmentoRota&)) {
    int destino = 7;
    vector<double> dist(NUM_PARADAS, 99999.0);
    vector<int> anterior(NUM_PARADAS, -1);
    vector<bool> visitado(NUM_PARADAS, false);
    dist[inicio] = 0;

    for (int i = 0; i < NUM_PARADAS; i++) {
        int u = -1;
        for (int v = 0; v < NUM_PARADAS; v++) 
            if (!visitado[v] && (u == -1 || dist[v] < dist[u])) u = v;
        
        if (dist[u] == 99999.0 || u == destino) break;
        visitado[u] = true;

        for (const auto& seg : segmentos) {
            if (seg.idParadaOrigem == u) {
                int v = seg.idParadaDestino;
                double peso = funcPeso(seg);
                if (dist[u] + peso < dist[v]) {
                    dist[v] = dist[u] + peso;
                    anterior[v] = u;
                }
            }
        }
    }
    vector<int> c;
    for (int v = destino; v != -1; v = anterior[v]) { c.push_back(v); if(v==inicio) break; }
    reverse(c.begin(), c.end());
    exportarParaHTML(c, dist[destino], nomeRota);
}

void calcularRota(const vector<SegmentoRota>& segmentos, int opcao, int inicio) {
    if (opcao == 1) calcularPercursoMinimo(segmentos, inicio, "Rota Padrao (Analise de Pico)", pesoPadrao);
    else if (opcao == 2) calcularPercursoMinimo(segmentos, inicio, "Rota Mais Curta (Ignora Transito)", pesoCurta);
    else if (opcao == 3) calcularPercursoMinimo(segmentos, inicio, "Rota Inteligente (Desvio Dinamico)", pesoInteligente);
}

void mostrarMenu() {
    cout << "\n==================================" << endl;
    cout << "   MENU (Horario: " << HORA_SIMULADA << "h)   " << endl;
    cout << "==================================" << endl;
    if (ehHorarioDePico()) cout << "(!) ALERTA: Pico Detectado (Transito Lento)" << endl;
    else cout << "(i) STATUS: Transito Normal" << endl;
    
    cout << "1 - Rota Padrao" << endl;
    cout << "2 - Rota Mais Curta" << endl;
    cout << "3 - Rota Inteligente (Fuga do Transito)" << endl;
    cout << "4 - Alterar Horario da Simulacao" << endl;
    cout << "0 - Sair" << endl;
}