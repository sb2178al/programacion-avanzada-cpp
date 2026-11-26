#include "juego.h"
#include "terminal.h"
#include "modo_terminal.h"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include <atomic>
#include <thread>

int main() {
    try {
        ModoTerminal modo;
        Juego juego;
        ColaDeComandos cola;
        std::atomic<bool> detener{false};
        std::thread teclado([&]{
            while(!detener.load()) {
                if(auto tecla=leerTecla(20)) cola.agregar(*tecla);
            }
        });

        std::vector<long long> tiempos;
        tiempos.reserve(4000);
        limpiarPantalla();
        try {
            while(!detener.load()) {
                long long inicio=microsegundos();
                for(;;) { auto tecla=cola.sacar(); if(!tecla) break; juego.aplicarComando(*tecla); if(*tecla=='q'||*tecla=='Q') { detener=true; break; } }
                if(detener.load()) break;
                juego.avanzarCuadro();
                irAlInicio();
                std::cout << "Puntos: " << juego.marcador().puntaje()
                          << "  Vidas: " << juego.nave().vidas()
                          << "  Oleada: " << juego.oleada() << "\n";
                for(int y=0;y<20;++y) {
                    for(int x=0;x<60;++x) std::cout << juego.pantalla().at(x,y);
                    std::cout << '\n';
                }
                if(juego.terminado()) {
                    std::cout << (juego.victoria()?"GANASTE":"PERDISTE") << "  (r reiniciar, q salir)\n";
                } else std::cout << "a/d: mover  espacio: disparar  q: salir\n";
                std::cout << std::flush;
                tiempos.push_back(microsegundos()-inicio);
                esperarMilisegundos(50);
            }
        } catch(...) {
            detener=true;
            teclado.join();
            throw;
        }
        detener=true;
        teclado.join();

        if(!tiempos.empty()) {
            long long suma=std::accumulate(tiempos.begin(),tiempos.end(),0LL);
            long long peor=*std::max_element(tiempos.begin(),tiempos.end());
            long long promedio=suma/static_cast<long long>(tiempos.size());
            long long lentos=std::count_if(tiempos.begin(),tiempos.end(),[](long long t){return t>16700;});
            std::cout << "Cuadros: " << tiempos.size() << '\n';
            std::cout << "Promedio por cuadro: " << promedio << " us\n";
            std::cout << "Peor cuadro: " << peor << " us\n";
            std::cout << "Cuadros sobre 16,7 ms: " << lentos << '\n';
            if(auto mejor=juego.marcador().mejor()) std::cout << "Mejor puntaje: " << *mejor << '\n';
            else std::cout << "Mejor puntaje: ninguna partida terminada\n";
        }
        return 0;
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
