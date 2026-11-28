#pragma once
#include <SFML/Graphics.hpp>

// proyectil del jugador o de un enemigo
// avanza en linea recta hasta recorrer su alcance o chocar con algo
class Proyectil : public sf::Drawable {
public:
    // velocidad y alcance en pixeles
    Proyectil(sf::Vector2f pos, sf::Vector2f direccion, float velocidad,
              float alcance, int danio, bool esEnemigo);

    // CICLO DE VIDA: avanza y se desactiva al agotar su alcance; Sala tambien puede desactivarlo.
    void actualizar(float dt);
    void desactivar();

    // CONSULTAS: estado, procedencia, dano, posicion y caja de colision.
    bool estaActivo() const;
    bool esEnemigo() const;
    int getDanio() const;
    sf::Vector2f getPosicion() const;
    sf::FloatRect getCaja() const;

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    // ATRIBUTOS: forma, velocidad, alcance, distancia recorrida, dano y banderas de estado.
    sf::CircleShape m_forma;
    sf::Vector2f m_velocidad;   // pixeles por segundo
    float m_alcance;            // pixeles que puede recorrer
    float m_recorrido = 0.f;
    int m_danio;
    // PROCEDENCIA: true para disparo enemigo, false para disparo del jugador.
    bool m_esEnemigo;
    bool m_activo = true;
};
