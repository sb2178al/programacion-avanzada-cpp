#include "juego.h"
#include <cstddef>

void Marcador::sumar(int puntos) {
    if (puntos < 0) throw std::invalid_argument("puntaje negativo");
    puntaje_ += puntos;
}
void Marcador::terminarPartida() {
    if (!mejor_) mejor_=puntaje_;
    else if (puntaje_>*mejor_) mejor_=puntaje_;
}

static std::vector<Nivel> nivelesPredeterminados() {
    std::vector<std::string> uno(18,std::string(60,' '));
    uno[2][0]='W'; uno[2][59]='W';
    uno[2][29]= '#';
    for(int x=4;x<8;++x) uno[3][x]='#';
    uno[4][5]='M'; uno[4][30]='N'; uno[4][55]='M';
    for(int x=6;x<54;x+=3) uno[5][x]='#';
    for(int x=0;x<20;++x) uno[10][x]='#';
    for(int x=40;x<60;++x) uno[10][x]='#';
    for (int i=0;i<60;i+=10) uno[12][i]='#';

    std::vector<std::string> dos(18,std::string(60,' '));
    for(int x=1;x<59;x+=3) dos[1][x]='W';
    dos[4][0]='M'; dos[4][30]='N'; dos[4][59]='M';
    for(int x=5;x<60;x+=10) dos[8][x]='S';
    for(int x=2;x<58;x+=5) dos[15][x]='#';

    std::vector<std::string> tres(18,std::string(60,' '));
    for(int x=1;x<5;++x) tres[1][x]='N';
    for(int x=0;x<60;x+=2) tres[2][x]='M';
    tres[5][20]='S'; tres[5][30]='N'; tres[5][40]='S';
    for(int x=0;x<3;++x) tres[10][x]='W';
    for(int x=0;x<28;++x) tres[15][x]='#';
    for(int x=30;x<60;++x) tres[15][x]='#';
    std::vector<Nivel> resultado;
    resultado.emplace_back(uno);
    resultado.emplace_back(dos);
    resultado.emplace_back(tres);
    return resultado;
}

Juego::Juego(std::vector<Nivel> niveles)
    : niveles_(std::move(niveles)), oleada_(0), nave_(), pantalla_(60,20), bunkeres_(60,20),
      comandos_{{'a','a'},{'A','a'},{'d','d'},{'D','d'},{' ',' '},{'r','r'},{'q','q'}} {
    if (niveles_.empty()) throw std::invalid_argument("cantidad de filas invalida");
    for (Nivel& n : niveles_) (void)n;
    nuevaPartida();
}
Juego::Juego() : Juego(nivelesPredeterminados()) {}

void Juego::nuevaPartida() {
    oleada_=0; nave_=NaveJugador(); marcador_.reiniciar(); terminado_=false; victoria_=false; cuadro_=0;
    crearOleada();
}

void Juego::iniciarOleada() { proyectiles_.clear(); crearOleada(); }
void Juego::crearOleada() {
    enemigos_.clear(); proyectiles_.clear();
    for (int y=0;y<20;++y)
        for (int x=0;x<60;++x) bunkeres_.at(x,y)=0;
    const Nivel& nivel=niveles_[oleada_];
    for (int y=0;y<static_cast<int>(nivel.filas().size());++y) {
        for (int x=0;x<60;++x) {
            char c=nivel.caracter(x,y);
            if (c=='#') bunkeres_.at(x,y)=3;
            else if (c=='W') enemigos_.push_back(std::make_unique<EnemigoRaso>(Vector2D{x,y}));
            else if (c=='M') enemigos_.push_back(std::make_unique<EnemigoZigzag>(Vector2D{x,y}));
            else if (c=='N') enemigos_.push_back(std::make_unique<Nodriza>(Vector2D{x,y}));
            else if (c=='S') enemigos_.push_back(std::make_unique<Centinela>(Vector2D{x,y}));
        }
    }
}

void Juego::aplicarComando(char tecla) {
    auto it=comandos_.find(tecla);
    if (it==comandos_.end()) return;
    char comando=it->second;
    if (terminado_) { if (comando=='r') nuevaPartida(); return; }
    if (comando=='a') nave_.izquierda();
    else if (comando=='d') nave_.derecha();
    else if (comando==' ' && nave_.disparar(cuadro_))
        proyectiles_.push_back(std::make_unique<Proyectil>(Vector2D(nave_.posicion().x,nave_.posicion().y-1),DuenioProyectil::Nave));
    else if (comando=='r') nuevaPartida();
}

void Juego::avanzarCuadro() {
    if (terminado_) { dibujar(); return; }
    ++cuadro_;
    for (auto& p:proyectiles_) p->mover(cuadro_);
    for (auto& e:enemigos_) {
        e->mover(cuadro_);
        auto origen=e->disparar(cuadro_);
        if (origen) proyectiles_.push_back(std::make_unique<Proyectil>(*origen,DuenioProyectil::Enemigo));
    }
    colisiones();
    enemigos_.erase(std::remove_if(enemigos_.begin(),enemigos_.end(),
        [](const std::unique_ptr<Enemigo>& e){return e->destruido();}),enemigos_.end());
    proyectiles_.erase(std::remove_if(proyectiles_.begin(),proyectiles_.end(),
        [](const std::unique_ptr<Proyectil>& p){return p->destruido();}),proyectiles_.end());
    if (nave_.vidas()<=0) { terminado_=true; victoria_=false; marcador_.terminarPartida(); }
    else if (enemigos_.empty()) {
        if (oleada_+1 < niveles_.size()) { ++oleada_; iniciarOleada(); }
        else { terminado_=true; victoria_=true; marcador_.terminarPartida(); }
    }
    dibujar();
}

void Juego::colisiones() {
    for (auto& p:proyectiles_) {
        Vector2D pos=p->posicion();
        if (pos.x<0 || pos.x>=60 || pos.y<0 || pos.y>=20) { p->recibirImpacto(); continue; }
        if (bunkeres_.at(pos.x,pos.y)>0) {
            bunkeres_.at(pos.x,pos.y)-=1;
            p->recibirImpacto();
            continue;
        }
        if (p->dueno()==DuenioProyectil::Nave) {
            for (auto& e:enemigos_) if (e->posicion()==pos) { e->recibirImpacto(); if(e->destruido()) marcador_.sumar(e->puntos()); p->recibirImpacto(); break; }
        } else {
            if (nave_.posicion()==pos) { nave_.recibirImpacto(); p->recibirImpacto(); }
        }
    }
    for (auto& e:enemigos_) {
        Vector2D pos=e->posicion();
        if (bunkeres_.at(pos.x,pos.y)>0) bunkeres_.at(pos.x,pos.y)=0;
        if (pos.y>=19) nave_.destruirPorInvasion();
    }
}

void Juego::dibujar() {
    for (int y=0;y<20;++y) for (int x=0;x<60;++x) pantalla_.at(x,y)=' ';
    for (int y=0;y<20;++y) for(int x=0;x<60;++x) {
        int r=bunkeres_.at(x,y);
        if(r==3) pantalla_.at(x,y)='#'; else if(r==2) pantalla_.at(x,y)= '+'; else if(r==1) pantalla_.at(x,y)= '.';
    }
    for (auto& e:enemigos_) e->dibujar(pantalla_);
    for (auto& p:proyectiles_) p->dibujar(pantalla_);
    nave_.dibujar(pantalla_);
}

std::optional<Vector2D> Juego::buscarEnemigoEn(int x,int y) const {
    auto it=std::find_if(enemigos_.begin(),enemigos_.end(),[&](const std::unique_ptr<Enemigo>& e){
        return e->posicion()==Vector2D{x,y};
    });
    if(it==enemigos_.end()) return std::nullopt;
    return (*it)->posicion();
}
