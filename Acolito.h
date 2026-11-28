#pragma once
#include "Enemigo.h"
#include "Jugador.h"

// HERENCIA: Acolito reutiliza las estadisticas y el movimiento de Enemigo (persecucion cuerpo a cuerpo).
class Acolito : public Enemigo{

public:
    // Constructor que recibe los datos de la sala y la posicion de aparicion.
    Acolito(const RegistroEnemigo& datos, sf::Vector2f pos);
    // Actualizacion de movimiento; Ataque aplica el dano por contacto.
    void actualizar(float dt, const Jugador& jugador);
    void Ataque(Jugador& jugador);
};
