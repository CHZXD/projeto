#include <iostream>
#include "linha0339.h"
using namespace std;

int main() {
    cout << "Sistema da Linha 0.339 iniciado!" << endl;
    mostrarMenu(); // Função que implementa menu e lógica
    return 0;
}

#ifdef _WIN32
extern "C" int __stdcall WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int nCmdShow) {
    return main();
}
#endif
