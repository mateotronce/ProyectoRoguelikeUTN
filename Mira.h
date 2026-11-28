#pragma once
#include <SFML/Graphics.hpp>

// MIRA: elemento visual compuesto por un circulo y dos lineas.
class Mira : public sf::Drawable
{
public:
    Mira();
    void setPosicion(sf::Vector2f pos);

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    // PIEZAS GRAFICAS: se mueven juntas a la posicion del mouse.
    sf::CircleShape    m_circulo;
    sf::RectangleShape m_horizontal;
    sf::RectangleShape m_vertical;
};
