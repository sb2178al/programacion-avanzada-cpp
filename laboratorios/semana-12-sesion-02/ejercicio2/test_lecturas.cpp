#include <gtest/gtest.h>

#include "lecturas.h"

TEST(PromedioMovil, PrimerPromedioDeTres) {
    std::vector<double> lecturas = {18.0, 19.0, 20.0, 21.0, 22.0, 23.0};

    std::vector<double> promedios = promedioMovil(lecturas, 3);

    ASSERT_GE(promedios.size(), 1);
    EXPECT_NEAR(promedios[0], 19.0, 0.001);
}

TEST(PromedioMovil, VentanaDeUnoDevuelveLasMismasLecturas) {
    std::vector<double> lecturas = {18.5, 30.0, 12.25};

    std::vector<double> promedios = promedioMovil(lecturas, 1);

    ASSERT_EQ(promedios.size(), 3);
    EXPECT_NEAR(promedios[2], 12.25, 0.001);
}

TEST(PromedioMovil, CantidadDePromedios) {
    const std::vector<double> lecturas = {18, 19, 20, 21, 22, 23};

    const std::vector<double> promedios = promedioMovil(lecturas, 3);

    EXPECT_EQ(promedios.size(), 4);
}
