#include "Proyectil.h"

// CONSTRUCTOR: recibe posicion, direccion, velocidad, alcance, dano y procedencia del disparo.
Proyectil::Proyectil(sf::Vector2f pos, sf::Vector2f direccion, float velocidad,
                     float alcance, int danio, bool esEnemigo)
    : m_forma(6.f), m_alcance(alcance), m_danio(danio), m_esEnemigo(esEnemigo) {
    m_forma.setOrigin({6.f, 6.f});
    m_forma.setPosition(pos);
    // amarillo los del jugador, violeta los enemigos
    m_forma.setFillColor(esEnemigo ? sf::Color(200, 80, 255) : sf::Color::Yellow);
    // Normaliza la direccion y la multiplica por la velocidad en pixeles por segundo.
    m_velocidad = direccion.normalized() * velocidad;
}

// MOVIMIENTO Y ALCANCE: acumula distancia recorrida y desactiva el disparo al alcanzar el limite.
void Proyectil::actualizar(float dt) {
    if (!m_activo) return;

    const sf::Vector2f paso = m_velocidad * dt;
    m_forma.move(paso);
    m_recorrido += paso.length();

    if (m_recorrido >= m_alcance)
        m_activo = false;
}

// DESACTIVACION: marca el proyectil para que Sala lo elimine del vector.
void Proyectil::desactivar() { m_activo = false; }

// GETTERS: permiten decidir colisiones, dano y procedencia sin acceder a atributos privados.
bool Proyectil::estaActivo() const { return m_activo; }
bool Proyectil::esEnemigo() const { return m_esEnemigo; }
int Proyectil::getDanio() const { return m_danio; }
sf::Vector2f Proyectil::getPosicion() const { return m_forma.getPosition(); }
sf::FloatRect Proyectil::getCaja() const { return m_forma.getGlobalBounds(); }

// DIBUJO: renderiza la forma circular del proyectil.
void Proyectil::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(m_forma, states);
}
