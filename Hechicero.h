#pragma once
#include <vector>
#include "Enemigo.h"
#include "Jugador.h"
#include "Proyectil.h"

// HERENCIA: reutiliza estadisticas de Enemigo y agrega el ataque a distancia.
class Hechicero : public Enemigo {
private:
    // TEMPORIZADOR: segundos transcurridos desde el ultimo disparo.
    float tiempoDesdeUltimoDisparo = 0.f;

    // CONSTANTES DE ATAQUE: distancia, velocidad y alcance en casilleros.
    static constexpr float DistanciaAtaque = 5.f;     // casilleros
    // Valores provisorios: el documento no define el disparo enemigo
    static constexpr float VelocidadProyectil = 8.f;  // casilleros por segundo
    static constexpr float AlcanceProyectil = 10.f;   // casilleros

public:
    // Constructor derivado: recibe el registro y la posicion de aparicion.
    Hechicero(const RegistroEnemigo& datos, sf::Vector2f pos);

    // RECIBE EL VECTOR ORIGINAL por referencia para generar proyectiles durante la actualizacion.
    void actualizar(float dt, const Jugador& jugador, std::vector<Proyectil>& proyectiles);

    void acercarse(float dt, sf::Vector2f posJugador);
    bool Ataque(sf::Vector2f posJugador, std::vector<Proyectil>& proyectiles);
};
