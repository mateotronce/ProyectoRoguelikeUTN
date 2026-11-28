#include "Guardian.h"

// CONSTRUCTOR DERIVADO: delega datos y posicion a Enemigo y define tamano y color.
Guardian::Guardian(const RegistroEnemigo& datos, sf::Vector2f pos)
    : Enemigo(datos, pos, {56.f, 56.f}, sf::Color(130, 130, 130)) {
}

// MOVIMIENTO: persigue al jugador mediante moverHacia de la clase base.
void Guardian::actualizar(float dt, const Jugador& jugador) {

    moverHacia(jugador.getPosicion(), dt);

}

// ATAQUE DE CONTACTO: Sala detecta la colision y llama este metodo con el jugador por referencia.
void Guardian::Ataque(Jugador& jugador) {

    jugador.recibirDanio(getDanio());

}
