#include "juego.h"
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    std::vector<std::string> filas(18,std::string(60,' '));
    filas[17][30]='M';
    std::vector<Nivel> niveles;
    niveles.emplace_back(filas);
    Juego juego(std::move(niveles));
    ColaDeComandos cola;
    std::atomic<int> enviados{0};
    std::atomic<bool> detener{false};

    std::thread guion([&]{
        for(int i=0;i<5400;++i) {
            char tecla;
            if(i==0) tecla='r';
            else if(i%97==0) tecla=' ';
            else if(i%53==0) tecla=(i%106==0?'d':'a');
            else tecla='x';
            cola.agregar(tecla);
            enviados.fetch_add(1,std::memory_order_relaxed);
        }
        detener=true;
    });

    int procesadas=0;
    for(int cuadro=0;cuadro<3000;++cuadro) {
        for(;;) {
            auto tecla=cola.sacar();
            if(!tecla) break;
            juego.aplicarComando(*tecla);
            ++procesadas;
        }
        juego.avanzarCuadro();
    }
    guion.join();
    for(;;) {
        auto tecla=cola.sacar();
        if(!tecla) break;
        juego.aplicarComando(*tecla);
        ++procesadas;
    }

    std::cout << "Teclas enviadas: " << enviados.load() << '\n';
    std::cout << "Teclas procesadas: " << procesadas << '\n';
    std::cout << "Partidas terminadas: " << (juego.marcador().mejor().has_value()?1:0) << '\n';
    std::cout << "Oleada actual: " << juego.oleada() << '\n';
    if(enviados.load()==procesadas) { std::cout<<"Cuadra\n"; return 0; }
    std::cout<<"No cuadra\n"; return 1;
}
