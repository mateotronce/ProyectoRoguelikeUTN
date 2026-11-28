#include "Acolito.h"


// CONSTRUCTOR DERIVADO: delega datos y posicion a Enemigo y define tamano y color.
Acolito::Acolito(const RegistroEnemigo& datos, sf::Vector2f pos)
    :Enemigo(datos, pos, {36.f, 36.f}, sf::Color(200, 50, 50))
{
}

// MOVIMIENTO: persigue al jugador mediante moverHacia de la clase base.
void Acolito::actualizar(float dt, const Jugador& jugador)
{

    moverHacia(jugador.getPosicion(), dt);

}

// ATAQUE DE CONTACTO: Sala detecta la colision y llama este metodo con el jugador por referencia.
void Acolito::Ataque(Jugador& jugador)
{

    jugador.recibirDanio(getDanio());

}
