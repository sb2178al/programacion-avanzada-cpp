#pragma once
#include "modelo.h"

class Dibujable {
public:
    virtual ~Dibujable() = default;
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};

class Colisionable {
public:
    virtual ~Colisionable() = default;
    virtual Vector2D posicion() const = 0;
    virtual void recibirImpacto() = 0;
};

class Entidad : public Dibujable, public Colisionable {
public:
    Entidad(Vector2D p) : p_(p) {}
    ~Entidad() override = default;
    Vector2D posicion() const override { return p_; }
    void recibirImpacto() override = 0;
    void posicion(Vector2D p) { p_ = p; }
    virtual void mover(int cuadro) = 0;
protected:
    Vector2D p_;
};
