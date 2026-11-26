#include <gtest/gtest.h>
#include "modelo.h"
#include "entidades.h"
#include "nivel.h"
#include "juego.h"
#include <atomic>
#include <thread>
#include <vector>

static std::vector<std::string> filas(char especial=' ') {
    std::vector<std::string> f(18,std::string(60,' '));
    f[10][30]=especial;
    return f;
}

TEST(Vector2D, SumaIgualdadYSalida) {
    Vector2D a{2,3}, b{-1,4};
    EXPECT_EQ(a+b, Vector2D(1,7));
    std::ostringstream os; os << a;
    EXPECT_EQ(os.str(), "(2, 3)");
}
TEST(Grilla, LecturaYEscritura) { Grilla<int> g(3,2); g.at(2,1)=7; EXPECT_EQ(g.at(2,1),7); }
TEST(Grilla, FueraDeRango) { Grilla<char> g(2,2); EXPECT_THROW(g.at(2,0),std::out_of_range); }
TEST(Grilla, DimensionesInvalidas) { EXPECT_THROW((Grilla<int>(0,2)),std::invalid_argument); }
TEST(Grilla, MovimientoDejaOrigenVacio) {
    Grilla<int> a(2,3); Grilla<int> b(std::move(a));
    EXPECT_EQ(b.ancho(),2); EXPECT_EQ(a.ancho(),0);
}
TEST(Arma, CadenciaValida) { Arma a(5); EXPECT_TRUE(a.cadencia()==5); }
TEST(Arma, CadenciaRechazaSinCambiar) {
    Arma a(5); EXPECT_THROW(a.establecerCadencia(0),std::invalid_argument);
    EXPECT_EQ(a.cadencia(),5);
}
TEST(Nave, LimitesYArma) {
    NaveJugador n; n.izquierda(); for(int i=0;i<40;++i)n.izquierda();
    EXPECT_EQ(n.posicion(),Vector2D(0,19));
    EXPECT_TRUE(n.disparar(0)); EXPECT_FALSE(n.disparar(4)); EXPECT_TRUE(n.disparar(5));
}
TEST(Enemigos, RasoAvanzaCadaDiez) {
    EnemigoRaso e({30,2}); e.mover(9); EXPECT_EQ(e.posicion(),Vector2D(30,2));
    e.mover(10); EXPECT_EQ(e.posicion(),Vector2D(31,2));
}
TEST(Enemigos, RasoRebotaYBaja) {
    EnemigoRaso e({59,2}); e.mover(10); EXPECT_EQ(e.posicion().y,3);
}
TEST(Enemigos, ZigzagCuatroAvancesYBorde) {
    EnemigoZigzag e({30,2});
    for(int i=1;i<=4;++i)e.mover(i*5);
    EXPECT_EQ(e.posicion(),Vector2D(34,3));
    EnemigoZigzag borde({59,2}); borde.mover(5); borde.mover(10); borde.mover(15);
    EXPECT_GE(borde.posicion().x,0); EXPECT_LT(borde.posicion().x,60);
}
TEST(Enemigos, NodrizaBordeYDisparo) {
    Nodriza n({59,2}); n.mover(3); EXPECT_EQ(n.posicion(),Vector2D(58,2));
    EXPECT_EQ(n.disparar(15),Vector2D(58,3));
}
TEST(Enemigos, NodrizaCambioDeDibujo) {
    Nodriza n({30,2}); n.recibirImpacto();
    Grilla<char> g(60,20); n.dibujar(g); EXPECT_EQ(g.at(30,2),'n');
}
TEST(Centinela, ExtensionSeMueveYDispara) {
    Centinela s({30,2}); s.mover(4); EXPECT_EQ(s.posicion().y,3);
    EXPECT_EQ(s.disparar(20),Vector2D(30,4));
}
TEST(Nivel, TresExcepciones) {
    EXPECT_THROW(Nivel({}),std::invalid_argument);
    EXPECT_THROW(Nivel(std::vector<std::string>(19,std::string(60,' '))),std::invalid_argument);
    EXPECT_THROW(Nivel({std::string(59,' ')}),std::invalid_argument);
    EXPECT_THROW(Nivel({std::string(60,'?')}),std::invalid_argument);
}
TEST(Juego, ProyectilDestruyeEnemigoYSuma) {
    std::vector<Nivel> ns; ns.emplace_back(filas('W')); Juego j(std::move(ns));
    j.proyectilesMutable().push_back(std::make_unique<Proyectil>(Vector2D(30,11),DuenioProyectil::Nave));
    j.avanzarCuadro();
    EXPECT_TRUE(j.enemigos().empty()); EXPECT_EQ(j.marcador().puntaje(),10);
}
TEST(Juego, ProyectilEnemigoQuitaVida) {
    std::vector<Nivel> ns; ns.emplace_back(filas()); Juego j(std::move(ns));
    j.proyectilesMutable().push_back(std::make_unique<Proyectil>(Vector2D(30,18),DuenioProyectil::Enemigo));
    j.avanzarCuadro();
    EXPECT_EQ(j.nave().vidas(),2);
}
TEST(Juego, PasaAOleadaSiguiente) {
    std::vector<Nivel> ns; ns.emplace_back(filas()); ns.emplace_back(filas('W'));
    Juego j(std::move(ns));
    j.avanzarCuadro();
    EXPECT_EQ(j.oleada(),2);
}
TEST(Juego, EnemigoEnFilaFinalPierde) {
    std::vector<Nivel> ns; ns.emplace_back(filas('M')); Juego j(std::move(ns));
    j.enemigosMutable().clear();
    j.enemigosMutable().push_back(std::make_unique<EnemigoZigzag>(Vector2D{30,19}));
    j.avanzarCuadro();
    EXPECT_TRUE(j.terminado()); EXPECT_FALSE(j.victoria());
}
TEST(Juego, MarcadorNegativoNoCambia) {
    Marcador m; m.sumar(20); EXPECT_THROW(m.sumar(-1),std::invalid_argument); EXPECT_EQ(m.puntaje(),20);
    m.terminarPartida(); EXPECT_EQ(m.mejor(),20);
}
TEST(Cola, DosHilosSinPerderTeclas) {
    ColaDeComandos c; std::atomic<int> contador{0};
    std::thread uno([&]{for(int i=0;i<500;++i)c.agregar('a');});
    std::thread dos([&]{for(int i=0;i<500;++i)c.agregar('d');});
    uno.join(); dos.join();
    while(auto x=c.sacar()) ++contador;
    EXPECT_EQ(contador.load(),1000);
}
