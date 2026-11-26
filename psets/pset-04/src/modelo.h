#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

struct Vector2D {
    int x{};
    int y{};
    Vector2D() = default;
    Vector2D(int x_, int y_) : x(x_), y(y_) {}
    Vector2D operator+(const Vector2D& o) const { return {x + o.x, y + o.y}; }
    bool operator==(const Vector2D& o) const { return x == o.x && y == o.y; }
};
inline std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    return os << '(' << v.x << ", " << v.y << ')';
}

template<class T>
class Grilla {
    int ancho_{};
    int alto_{};
    T* datos_{};
public:
    Grilla(int ancho, int alto) : ancho_(ancho), alto_(alto), datos_(nullptr) {
        if (ancho <= 0 || alto <= 0) throw std::invalid_argument("dimensiones invalidas");
        datos_ = new T[static_cast<std::size_t>(ancho_) * static_cast<std::size_t>(alto_)]{};
    }
    ~Grilla() { delete[] datos_; }
    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;
    Grilla(Grilla&& o) noexcept : ancho_(o.ancho_), alto_(o.alto_), datos_(o.datos_) {
        o.ancho_ = o.alto_ = 0; o.datos_ = nullptr;
    }
    Grilla& operator=(Grilla&& o) noexcept {
        if (this != &o) {
            delete[] datos_;
            ancho_ = o.ancho_; alto_ = o.alto_; datos_ = o.datos_;
            o.ancho_ = o.alto_ = 0; o.datos_ = nullptr;
        }
        return *this;
    }
    T& at(int x, int y) {
        if (x < 0 || y < 0 || x >= ancho_ || y >= alto_) throw std::out_of_range("posicion fuera de la grilla");
        return datos_[static_cast<std::size_t>(y) * static_cast<std::size_t>(ancho_) + static_cast<std::size_t>(x)];
    }
    const T& at(int x, int y) const { return const_cast<Grilla*>(this)->at(x, y); }
    int ancho() const { return ancho_; }
    int alto() const { return alto_; }
};
