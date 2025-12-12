#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <cmath>

#include "linha0339.h"

using namespace std;


const string API_TOKEN = "pk.2796d23d220d9ca3b361c817f58a9664"; 


double HORA_SIMULADA = 12.0; 


const string NOMES_PARADAS[NUM_PARADAS] = {
    "Terminal Setor P Sul",       // 0
    "Av. Helio Prates",           // 1
    "Via Estrutural (Entrada)",   // 2
    "Cruzeiro / Sudoeste",        // 3
    "Eixo Monumental",            // 4
    "Setor Hoteleiro Norte",      // 5
    "L2 Norte",                   // 6
    "UnB - ICC Norte",            // 7
    "Terminal Asa Norte",         // 8 
    "EPTG (Via Florida Mall)",    // 9 
    "EPIG / Sudoeste"             // 10 
};

const Coordenada COORDENADAS_PARADAS[NUM_PARADAS] = {
    {-15.8456, -48.1123}, // 0
    {-15.8130, -48.0650}, // 1
    {-15.7950, -47.9900}, // 2
    {-15.7900, -47.9400}, // 3
    {-15.7895, -47.8920}, // 4
    {-15.7870, -47.8850}, // 5
    {-15.7700, -47.8750}, // 6
    {-15.7630, -47.8700}, // 7
    {-15.7480, -47.8800}, // 8 - Terminal Asa Norte
    {-15.8250, -47.9800}, // 9 - EPTG
    {-15.8000, -47.9200}  // 10 - EPIG
};

// --- FUNÇÕES AUXILIARES ---

void definirHorarioUsuario() {
    cout << "\n==================================" << endl;
    cout << "      CONFIGURACAO DE TEMPO       " << endl;
    cout << "==================================" << endl;
    cout << "O onibus opera das 05:30 as 21:30." << endl;
    cout << "Exemplos: 5.5 (05:30) | 12.0 (12:00) | 18.25 (18:15)" << endl;
    
    while (true) {
        cout << "Que horas sao na simulacao? ";
        cin >> HORA_SIMULADA;
        if (HORA_SIMULADA >= 5.5 && HORA_SIMULADA <= 21.5) break;
        cout << ">> Erro: Horario fora de operacao!" << endl;
    }
}

int obterParadaInicial() {
    int escolha;
    cout << "\n==================================" << endl;
    cout << "   ESCOLHA SEU PONTO DE PARTIDA   " << endl;
    cout << "==================================" << endl;
    // Ajustado para mostrar até a UnB (7) no menu
    for (int i = 0; i <= 7; ++i) cout << " [" << i << "] " << NOMES_PARADAS[i] << endl;
    cout << "----------------------------------" << endl;
    cout << "Digite o numero da parada: ";
    cin >> escolha;
    if (escolha >= 0 && escolha < NUM_PARADAS) return escolha;
    return 0; 
}

bool ehHorarioDePico() {
    bool picoManha = (HORA_SIMULADA >= 6.0 && HORA_SIMULADA <= 9.5);
    bool picoTarde = (HORA_SIMULADA >= 17.0 && HORA_SIMULADA <= 19.75);
    return picoManha || picoTarde;
}

//tempo real
double calcularTempoRealDoSegmento(const SegmentoRota& s) {
    double tempoBase = s.tempoMinPadrao;

    // Fora de pico: tempo normal
    if (!ehHorarioDePico()) return tempoBase * 1.0; 

    // --- PICO ---

    // 1. Estrutural Travada
    if (s.idParadaOrigem == 2 && s.idParadaDestino == 3) {
        return tempoBase * 3.5; 
    }

    // 2. EPTG (Faixa exclusiva)
    if ((s.idParadaOrigem == 1 && s.idParadaDestino == 9) || 
        (s.idParadaOrigem == 9 && s.idParadaDestino == 10)) {
        return tempoBase * 0.7; 
    }

    // Outros trechos no pico
    return tempoBase * 1.2;
}

// --- FUNÇÕES DE PESO ---

double pesoPadrao(const SegmentoRota& s) {
    if (s.idParadaOrigem == 1 && s.idParadaDestino == 9) return 99999.0; 
    return s.distanciaKm;
}

double pesoCurta(const SegmentoRota& s) { 
    return s.distanciaKm; 
}

double pesoInteligente(const SegmentoRota& s) {
    double custo = s.tempoMinPadrao;
    if (ehHorarioDePico()) {
        if (s.idParadaOrigem == 2 && s.idParadaDestino == 3) return custo * 20.0; 
        if (s.idParadaOrigem == 9) return custo * 0.7; 
    }
    return custo;
}

// --- DADOS DO GRAFO ---
void carregarDadosDoTrajeto(vector<SegmentoRota>& segmentos) {
    // 1. P Sul -> Helio Prates
    segmentos.push_back({0, 1, 8.5, 18.0}); //8.5km / 18min

    // --- CAMINHO A: VIA ESTRUTURAL ---
    segmentos.push_back({1, 2, 8.0, 13.0}); // 8.0km / 13min
    segmentos.push_back({2, 3, 6.0, 9.0});  // 6.0km / 9min
    segmentos.push_back({3, 4, 3.0, 4.5});  // 3.0km / 4.5min

    // --- CAMINHO B: VIA EPTG ---
    segmentos.push_back({1, 9, 6.5, 16.0});   
    segmentos.push_back({9, 10, 7.0, 13.5});  
    segmentos.push_back({10, 4, 2.5, 8.0});   

    // --- CONEXÕES GERAIS ---
    segmentos.push_back({2, 4, 11.0, 22.0}); // Estrutural Direta
    segmentos.push_back({4, 5, 2.0, 5.0});   // Eixo -> SHN
    segmentos.push_back({5, 6, 3.5, 9.0});   // SHN -> L2
    segmentos.push_back({6, 7, 2.0, 4.5});   // L2 -> UnB
}

// --- EXPORTAR ---
void exportarParaHTML(const vector<int>& caminhoCalculado, double tempoTotal, string tipoRota) {
    ofstream arquivo("mapa_simulacao.html");
    if (!arquivo.is_open()) return;

    arquivo << "<!DOCTYPE html><html lang='pt-br'><head><meta charset='UTF-8'>";
    arquivo << "<title>Simulacao Linha 0.339</title>";
    arquivo << "<link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' />";
    arquivo << "<script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>";
    arquivo << "<script src='https://unpkg.com/leaflet-routing-machine@latest/dist/leaflet-routing-machine.js'></script>"; 
    arquivo << "<link rel='stylesheet' href='https://unpkg.com/leaflet-routing-machine@latest/dist/leaflet-routing-machine.css' />";
    arquivo << "<style>body{font-family:'Segoe UI';margin:0;display:flex;height:100vh} #sidebar{width:320px;background:#2c3e50;color:white;padding:20px} #map{flex-grow:1} .alert{padding:10px;border-radius:5px;margin-bottom:20px;text-align:center;font-weight:bold} .alert-danger{background:#e74c3c} .alert-success{background:#27ae60} .stop{background:#34495e;padding:10px;margin:5px 0;border-left:4px solid #3498db} .leaflet-routing-container{display:none!important}</style></head><body>";

    arquivo << "<div id='sidebar'><h2>Rota Simulada</h2>";
    
    double horaInteira;
    double minutos = modf(HORA_SIMULADA, &horaInteira) * 60;
    
    if (ehHorarioDePico()) {
        arquivo << "<div class='alert alert-danger'>HORARIO: " << (int)horaInteira << "h" << (int)minutos << "<br>PICO: Trânsito Intenso</div>";
    } else {
        arquivo << "<div class='alert alert-success'>HORARIO: " << (int)horaInteira << "h" << (int)minutos << "<br>NORMAL: Fluxo Livre</div>";
    }

    arquivo << "<p><strong>Modo:</strong> " << tipoRota << "</p>";
    arquivo << "<p style='font-size: 1.2em;'><strong>Tempo Realista:</strong> " << (int)tempoTotal << " min</p>";

    bool usouEPTG = false;
    for(int id : caminhoCalculado) if(id == 9) usouEPTG = true;
    
    if(usouEPTG) arquivo << "<p style='color:#f1c40f; font-size:0.9em;'>⚠ Desvio via EPTG (Faixa Azul).</p>";
    else arquivo << "<p style='color:#bdc3c7; font-size:0.9em;'>✓ Via Estrutural (Rota Padrão).</p>";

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

//  DIJKSTRA 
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
    
    double tempoTotalEstimado = 0.0;
    for (size_t i = 0; i < c.size() - 1; ++i) {
        int u = c[i];
        int v = c[i+1];
        for (const auto& seg : segmentos) {
            if (seg.idParadaOrigem == u && seg.idParadaDestino == v) {
                tempoTotalEstimado += calcularTempoRealDoSegmento(seg);
                break;
            }
        }
    }

    cout << "\n[SISTEMA] Rota Gerada: ";
    for (int p : c) cout << NOMES_PARADAS[p] << " -> ";
    cout << "FIM" << endl;
    cout << "[SISTEMA] Tempo Realista: " << (int)tempoTotalEstimado << " minutos." << endl;

    exportarParaHTML(c, tempoTotalEstimado, nomeRota);
}

void calcularRota(const vector<SegmentoRota>& segmentos, int opcao, int inicio) {
    if (opcao == 1) calcularPercursoMinimo(segmentos, inicio, "Rota Padrao (Oficial)", pesoPadrao);
    else if (opcao == 2) calcularPercursoMinimo(segmentos, inicio, "Rota Mais Curta (Fisica)", pesoCurta);
    else if (opcao == 3) calcularPercursoMinimo(segmentos, inicio, "Rota Inteligente (Tempo Real)", pesoInteligente);
}

void mostrarMenu() {
    cout << "\n==================================" << endl;
    cout << "   MENU (Horario: " << HORA_SIMULADA << "h)   " << endl;
    cout << "==================================" << endl;
    if (ehHorarioDePico()) cout << "(!) ALERTA: Pico Detectado (Inversao/Transito)" << endl;
    else cout << "(i) STATUS: Transito Normal" << endl;
    
    cout << "1 - Rota Padrao (Linha 0.339 Oficial)" << endl;
    cout << "2 - Rota Mais Curta (Menor KM)" << endl;
    cout << "3 - Rota Inteligente (Fuga do Transito)" << endl;
    cout << "4 - Alterar Horario da Simulacao" << endl;
    cout << "0 - Sair" << endl;
}