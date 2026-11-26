#pragma once

#include <vector>

// Promedio movil de las lecturas del sensor de temperatura del
// invernadero: el promedio de cada grupo de `ventana` lecturas seguidas.
// Con 6 lecturas y ventana 3 hay 4 promedios: lecturas 0 a 2, 1 a 3, 2 a 4
// y 3 a 5.

std::vector<double> promedioMovil(std::vector<double> lecturas, int ventana) {
    std::vector<double> promedios;
    if (ventana <= 0 ||
        static_cast<std::size_t>(ventana) > lecturas.size()) {
        return promedios;
    }

    const std::size_t anchoVentana = static_cast<std::size_t>(ventana);
    for (std::size_t inicio = 0;
         inicio + anchoVentana <= lecturas.size(); ++inicio) {
        double suma = 0.0;
        for (std::size_t j = 0; j < anchoVentana; ++j) {
            suma = suma + lecturas[inicio + j];
        }
        promedios.push_back(suma / ventana);
    }
    return promedios;
}
