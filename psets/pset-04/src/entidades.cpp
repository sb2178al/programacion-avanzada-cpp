#include "entidades.h"
#include "juego.h"

NaveJugador::NaveJugador() : Entidad({30,19}), vidas_(3) {}
void NaveJugador::dibujar(Grilla<char>& pantalla) const { pantalla.at(p_.x,p_.y)= 'A'; }
void NaveJugador::recibirImpacto() { if (vidas_ > 0) --vidas_; }
void NaveJugador::destruirPorInvasion() { vidas_=0; }
void NaveJugador::izquierda() { if (p_.x>0) --p_.x; }
void NaveJugador::derecha() { if (p_.x<59) ++p_.x; }
bool NaveJugador::disparar(int cuadro) {
    if (cuadro < ultimoDisparo_ + arma_.cadencia()) return false;
    ultimoDisparo_=cuadro; return true;
}

Proyectil::Proyectil(Vector2D p,DuenioProyectil d)
    : Entidad(p), dueno_(d), simbolo_(d==DuenioProyectil::Nave?'|':'!') {}
void Proyectil::dibujar(Grilla<char>& pantalla) const {
    if (!destruido_ && p_.x>=0 && p_.x<60 && p_.y>=0 && p_.y<20) pantalla.at(p_.x,p_.y)=simbolo_;
}
void Proyectil::mover(int) {
    p_.y += dueno_==DuenioProyectil::Nave ? -1 : 1;
    if (p_.x<0 || p_.x>=60 || p_.y<0 || p_.y>=20) destruido_=true;
}

Enemigo::Enemigo(Vector2D p,int vidas,int puntos,char simbolo)
    : Entidad(p), vidas_(vidas), puntos_(puntos), simbolo_(simbolo) {}
void Enemigo::dibujar(Grilla<char>& pantalla) const { pantalla.at(p_.x,p_.y)=simbolo_; }
void Enemigo::recibirImpacto() { if (vidas_>0) --vidas_; }

EnemigoRaso::EnemigoRaso(Vector2D p) : Enemigo(p,1,10,'W'), columnaInicial_(p.x) {}
void EnemigoRaso::mover(int cuadro) {
    if (cuadro % 10 != 0) return;
    int siguiente=p_.x+direccion_;
    if (siguiente<0 || siguiente>=60) { p_.y++; direccion_= -direccion_; }
    else p_.x=siguiente;
}
std::optional<Vector2D> EnemigoRaso::disparar(int cuadro) {
    if ((cuadro+columnaInicial_) %60==0) return Vector2D(p_.x,p_.y+1);
    return std::nullopt;
}

EnemigoZigzag::EnemigoZigzag(Vector2D p) : Enemigo(p,1,20,'M') {}
void EnemigoZigzag::mover(int cuadro) {
    if (cuadro %5 != 0) return;
    int siguiente=p_.x+direccion_;
    if (siguiente<0 || siguiente>=60) {
        direccion_= -direccion_; avances_=0;
        return;
    }
    p_.x=siguiente;
    ++avances_;
    if (avances_>=4) { avances_=0; direccion_= -direccion_; p_.y++; }
}

Nodriza::Nodriza(Vector2D p) : Enemigo(p,3,100,'N') {}
void Nodriza::mover(int cuadro) {
    if (cuadro %3 !=0) return;
    int siguiente=p_.x+direccion_;
    if (siguiente<0 || siguiente>=60) { direccion_= -direccion_; siguiente=p_.x+direccion_; }
    p_.x=siguiente;
}
std::optional<Vector2D> Nodriza::disparar(int cuadro) {
    if (cuadro%15==0) return Vector2D(p_.x,p_.y+1);
    return std::nullopt;
}
void Nodriza::dibujar(Grilla<char>& pantalla) const {
    pantalla.at(p_.x,p_.y)= vidas()<3 ? 'n' : 'N';
}

Centinela::Centinela(Vector2D p) : Enemigo(p,1,30,'S') {}
void Centinela::mover(int cuadro) {
    if (cuadro%4==0) { p_.y++; }
}
std::optional<Vector2D> Centinela::disparar(int cuadro) {
    if (cuadro%20==0) return Vector2D(p_.x,p_.y+1);
    return std::nullopt;
}
