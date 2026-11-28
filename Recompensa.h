#pragma once
#include "Objeto.h"
#include <string>
#include <SFML/Graphics.hpp>

// Una recompensa tiene una mejora y, en los altares, una maldicion.
class Recompensa : public sf::Drawable {
private:
    // COMPOSICION: contiene una mejora y un Objeto para la posible maldicion, con su multiplicador.
    int m_id;
    std::string m_nombre;
    Objeto m_mejora;
    int m_multiplicador;
    Objeto m_maldicion;
    bool m_tieneMaldicion;

    // REPRESENTACION VISUAL: circulo de recompensa y pedestal para las reliquias.
    sf::CircleShape m_forma;
    sf::RectangleShape m_pedestal;

    void prepararForma();
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
    // CONSTRUCTORES SOBRECARGADOS: por defecto, mejora sola o mejora con maldicion.
    Recompensa();
    Recompensa(int id, std::string nombre, Objeto mejora, int multiplicador = 1);
    Recompensa(int id, std::string nombre, Objeto mejora,
               int multiplicador, Objeto maldicion);

    int getId() const;
    std::string getNombre() const;
    // Nombre y efectos, para mostrar en pantalla
    std::string getDescripcion() const;
    bool tieneMaldicion() const;
    int getIdMejora() const;
    int getIdMaldicion() const;   // -1 si no tiene
    // APLICACION: modifica el jugador recibido por referencia usando los Objetos internos.
    void aplicar(Jugador& jugador) const;

    // GEOMETRIA: posicion para distribuir recompensas y caja para recogerlas.
    void setPosicion(sf::Vector2f pos);
    sf::Vector2f getPosicion() const;
    sf::FloatRect getCaja() const;
};
