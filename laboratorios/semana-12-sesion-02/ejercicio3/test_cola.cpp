#include <gtest/gtest.h>

#include "cola_impresion.h"

TEST(ColaDeImpresion, MinutosRedondeanLaFraccionHaciaArriba) {
    EXPECT_EQ(minutosDeImpresion(25), 3);
    EXPECT_EQ(minutosDeImpresion(20), 2);
}

TEST(ColaDeImpresion, DivideTrabajosGrandesYConservaElOrden) {
    ColaDeImpresion cola;
    cola.agregar(12);
    cola.agregar(45);
    cola.agregar(8);
    cola.agregar(30);

    cola.dividirGrandes();

    const std::vector<int> esperado = {12, 20, 8, 20, 20, 10, 5};
    ASSERT_EQ(cola.cantidad(), static_cast<int>(esperado.size()));
    for (std::size_t i = 0; i < esperado.size(); ++i) {
        EXPECT_EQ(cola.paginasDe(static_cast<int>(i)), esperado[i]);
    }
}

TEST(ColaDeImpresion, SumaLosMinutosDeTodosLosTrabajos) {
    ColaDeImpresion cola;
    cola.agregar(12);
    cola.agregar(45);
    cola.agregar(8);
    cola.agregar(30);

    cola.dividirGrandes();

    EXPECT_EQ(cola.minutosTotales(), 11);
}
