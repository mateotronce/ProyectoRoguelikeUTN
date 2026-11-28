#pragma once
#include <SFML/Graphics.hpp>
#include "Registros.h"

// Base de los tres enemigos. Las estadisticas salen de Enemigos.dat
class Enemigo : public sf::Drawable {

private:
    // ESTADISTICAS PRIVADAS: se inicializan a partir del RegistroEnemigo recibido.
    int Vida;
    int Danio;
    int Velocidad;        // casilleros por segundo
    int Puntos;
    int CadenciaDisparo;  // ms entre disparos (0 = no dispara)

    // DIBUJO SFML: implementacion de sf::Drawable.
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

protected:
    // FORMA PROTEGIDA: representa al enemigo y puede usarse desde las clases derivadas.
    sf::RectangleShape m_forma;

    // Avanza hacia el objetivo hasta quedar a "distanciaMinima" pixeles
    void moverHacia(sf::Vector2f objetivo, float dt, float distanciaMinima = 0.f);

public:

    // CONSTRUCTOR BASE: recibe los datos por referencia constante y la configuracion visual.
    Enemigo(const RegistroEnemigo& datos, sf::Vector2f pos, sf::Vector2f tamanio, sf::Color color);

    // GETTERS: consultan estadisticas sin modificar el enemigo.
    int getVida() const;
    int getDanio() const;
    int getVel() const;
    int getPuntos() const;
    int getCadenciaDisparo() const;

    // SETTERS: modifican estadisticas.
    void setVida(int _vida);
    void setDanio(int _danio);
    void setVel(int _vel);

    // COMBATE: aplica dano y permite consultar si sigue vivo.
    void recibirDanio(int _danio);
    bool estaVivo() const;

    // POSICION Y CAJA: datos geometricos para movimiento y colisiones.
    sf::Vector2f getPosicion() const;
    sf::FloatRect getCaja() const;
};
