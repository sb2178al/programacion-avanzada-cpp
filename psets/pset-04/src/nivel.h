#pragma once
#include "entidades.h"
#include <string>
#include <vector>

class Nivel {
    std::vector<std::string> filas_;
public:
    explicit Nivel(const std::vector<std::string>& descripcion);
    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;
    Nivel(Nivel&&) noexcept = default;
    Nivel& operator=(Nivel&&) noexcept = default;
    const std::vector<std::string>& filas() const { return filas_; }
    char caracter(int x, int y) const;
};
