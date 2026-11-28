#include "Hechicero.h"
#include "Constantes.h"

// CONSTRUCTOR DERIVADO: inicializa Enemigo con datos, posicion, tamano y color propios.
Hechicero::Hechicero(const RegistroEnemigo& datos, sf::Vector2f pos)
    : Enemigo(datos, pos, {32.f, 32.f}, sf::Color(120, 60, 200)) {
}

// ACTUALIZACION: acumula tiempo, se acerca al jugador e intenta atacar usando el vector recibido.
void Hechicero::actualizar(float dt, const Jugador& jugador, std::vector<Proyectil>& proyectiles) {
    tiempoDesdeUltimoDisparo += dt;

    acercarse(dt, jugador.getPosicion());
    Ataque(jugador.getPosicion(), proyectiles);
}

// MOVIMIENTO A DISTANCIA: reutiliza moverHacia con una distancia minima de ataque.
void Hechicero::acercarse(float dt, sf::Vector2f posJugador) {
    moverHacia(posJugador, dt, DistanciaAtaque * TamCasillero);
}

// ATAQUE ENEMIGO: comprueba distancia y cadencia antes de crear el proyectil.
bool Hechicero::Ataque(sf::Vector2f posJugador, std::vector<Proyectil>& proyectiles) {
    const sf::Vector2f d = posJugador - getPosicion();
    const float distancia = d.length();

    // Pequeño margen para que no deje de disparar por redondeo
    if (distancia == 0.f || distancia > DistanciaAtaque * TamCasillero + 1.f)
        return false;
    if (tiempoDesdeUltimoDisparo * 1000.f < getCadenciaDisparo())
        return false;

    // Apunta a donde esta el jugador en este instante
    // CREACION DEL PROYECTIL ENEMIGO: emplace_back lo construye en el vector de Juego; true identifica su procedencia.
    proyectiles.emplace_back(getPosicion(), d, VelocidadProyectil * TamCasillero,
                             AlcanceProyectil * TamCasillero, getDanio(), true);

    tiempoDesdeUltimoDisparo = 0.f;
    return true;
}
