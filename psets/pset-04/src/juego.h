#pragma once
#include "nivel.h"
#include <algorithm>
#include <atomic>
#include <map>
#include <mutex>
#include <numeric>
#include <optional>
#include <memory>
#include <vector>

class Marcador {
    int puntaje_{0};
    std::optional<int> mejor_;
public:
    int puntaje() const { return puntaje_; }
    std::optional<int> mejor() const { return mejor_; }
    void sumar(int puntos);
    void terminarPartida();
    void reiniciar() { puntaje_ = 0; }
};

class ColaDeComandos {
    std::mutex mutex_;
    std::vector<char> teclas_;
public:
    void agregar(char tecla) { std::lock_guard<std::mutex> bloqueo(mutex_); teclas_.push_back(tecla); }
    std::optional<char> sacar() { std::lock_guard<std::mutex> bloqueo(mutex_); if (teclas_.empty()) return std::nullopt; char c=teclas_.front(); teclas_.erase(teclas_.begin()); return c; }
};

class Juego {
    std::vector<Nivel> niveles_;
    std::size_t oleada_{0};
    NaveJugador nave_;
    Marcador marcador_;
    Grilla<char> pantalla_;
    Grilla<int> bunkeres_;
    std::vector<std::unique_ptr<Enemigo>> enemigos_;
    std::vector<std::unique_ptr<Proyectil>> proyectiles_;
    std::map<char,char> comandos_;
    long long cuadro_{0};
    bool terminado_{false};
    bool victoria_{false};
public:
    explicit Juego(std::vector<Nivel> niveles);
    Juego();
    void nuevaPartida();
    void aplicarComando(char tecla);
    void avanzarCuadro();
    void dibujar();
    const NaveJugador& nave() const { return nave_; }
    NaveJugador& naveMutable() { return nave_; }
    Marcador& marcador() { return marcador_; }
    const Marcador& marcador() const { return marcador_; }
    const std::vector<std::unique_ptr<Enemigo>>& enemigos() const { return enemigos_; }
    std::vector<std::unique_ptr<Enemigo>>& enemigosMutable() { return enemigos_; }
    const std::vector<std::unique_ptr<Proyectil>>& proyectiles() const { return proyectiles_; }
    std::vector<std::unique_ptr<Proyectil>>& proyectilesMutable() { return proyectiles_; }
    Grilla<int>& bunkeres() { return bunkeres_; }
    const Grilla<char>& pantalla() const { return pantalla_; }
    int oleada() const { return static_cast<int>(oleada_ + 1); }
    long long cuadro() const { return cuadro_; }
    bool terminado() const { return terminado_; }
    bool victoria() const { return victoria_; }
    void iniciarOleada();
    std::optional<Vector2D> buscarEnemigoEn(int x,int y) const;
private:
    void crearOleada();
    void colisiones();
};
