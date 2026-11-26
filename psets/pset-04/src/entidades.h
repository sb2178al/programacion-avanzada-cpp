#pragma once
#include "interfaces.h"
#include <optional>
#include <vector>
#include <memory>

class Arma {
    int cadencia_;
public:
    explicit Arma(int cadencia = 5) : cadencia_(cadencia) { if (cadencia < 1) throw std::invalid_argument("cadencia invalida"); }
    int cadencia() const { return cadencia_; }
    void establecerCadencia(int c) { if (c < 1) throw std::invalid_argument("cadencia invalida"); cadencia_ = c; }
};

class NaveJugador : public Entidad {
    int vidas_;
    Arma arma_;
    int ultimoDisparo_{-5};
public:
    NaveJugador();
    void dibujar(Grilla<char>&) const override;
    void recibirImpacto() override;
    void mover(int) override {}
    void izquierda();
    void derecha();
    bool disparar(int cuadro);
    void destruirPorInvasion();
    int vidas() const { return vidas_; }
    const Arma& arma() const { return arma_; }
};

enum class DuenioProyectil { Nave, Enemigo };
class Proyectil : public Entidad {
    DuenioProyectil dueno_;
    bool destruido_{false};
    char simbolo_;
public:
    Proyectil(Vector2D p, DuenioProyectil d);
    void dibujar(Grilla<char>& pantalla) const override;
    void recibirImpacto() override { destruido_ = true; }
    void mover(int) override;
    bool destruido() const { return destruido_; }
    DuenioProyectil dueno() const { return dueno_; }
};

class Enemigo : public Entidad {
    int vidas_;
    int puntos_;
    char simbolo_;
public:
    Enemigo(Vector2D p, int vidas, int puntos, char simbolo);
    ~Enemigo() override = default;
    void dibujar(Grilla<char>& pantalla) const override;
    void recibirImpacto() override;
    bool destruido() const { return vidas_ <= 0; }
    int vidas() const { return vidas_; }
    int puntos() const { return puntos_; }
    char simbolo() const { return simbolo_; }
    void simbolo(char c) { simbolo_ = c; }
    virtual std::optional<Vector2D> disparar(int cuadro) = 0;
};

class EnemigoRaso : public Enemigo {
    int direccion_{1};
    int columnaInicial_;
public:
    EnemigoRaso(Vector2D p);
    void mover(int cuadro) override;
    std::optional<Vector2D> disparar(int cuadro) override;
};

class EnemigoZigzag : public Enemigo {
    int direccion_{1};
    int avances_{0};
public:
    EnemigoZigzag(Vector2D p);
    void mover(int cuadro) override;
    std::optional<Vector2D> disparar(int) override { return std::nullopt; }
};

class Nodriza : public Enemigo {
    int direccion_{1};
public:
    Nodriza(Vector2D p);
    void mover(int cuadro) override;
    std::optional<Vector2D> disparar(int cuadro) override;
    void dibujar(Grilla<char>& pantalla) const override;
};

// Enemy invented for this PSet: the "Centinela" (S), a fast one-life bomber.
class Centinela : public Enemigo {
public:
    explicit Centinela(Vector2D p);
    void mover(int cuadro) override;
    std::optional<Vector2D> disparar(int cuadro) override;
};
