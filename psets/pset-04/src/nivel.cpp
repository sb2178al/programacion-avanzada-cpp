#include "nivel.h"
#include <stdexcept>

Nivel::Nivel(const std::vector<std::string>& descripcion) : filas_(descripcion) {
    if (filas_.empty() || filas_.size()>18)
        throw std::invalid_argument("cantidad de filas invalida");
    for (const std::string& fila : filas_) {
        if (fila.size()!=60)
            throw std::invalid_argument("fila de largo distinto a 60");
        for (char c : fila) {
            if (c!=' ' && c!='#' && c!='W' && c!='M' && c!='N' && c!='S')
                throw std::invalid_argument("caracter desconocido en el nivel");
        }
    }
}
char Nivel::caracter(int x,int y) const {
    if (y<0 || y>=static_cast<int>(filas_.size()) || x<0 || x>=60)
        throw std::out_of_range("posicion fuera del nivel");
    return filas_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
}
