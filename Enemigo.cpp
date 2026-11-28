#include "Enemigo.h"
#include "Constantes.h"

// CONSTRUCTOR BASE: lo llaman Acolito, Guardian y Hechicero mediante sus listas de inicializacion.
Enemigo::Enemigo(const RegistroEnemigo& datos, sf::Vector2f pos, sf::Vector2f tamanio, sf::Color color)
    : m_forma(tamanio)
{

    // DATOS DEL ENEMIGO: copia las estadisticas del RegistroEnemigo recibido desde Sala.
    Vida = datos.getVida();
    Danio = datos.getDanio();
    Velocidad = datos.getVelocidad();
    Puntos = datos.getPuntos();
    CadenciaDisparo = datos.getCadenciaDisparo();

    // Forma centrada en su posicion
    m_forma.setOrigin(tamanio / 2.f);
    m_forma.setPosition(pos);
    m_forma.setFillColor(color);

}


// GETTERS Y SETTERS: acceso y modificacion de las estadisticas privadas.
int Enemigo::getVida() const
{
    return Vida;
}
void Enemigo::setVida(int valor)
{
    Vida = valor;
}
int Enemigo::getDanio() const
{
    return Danio;
}
void Enemigo::setDanio(int valor)
{
    Danio = valor;
}
int Enemigo::getVel() const
{
    return Velocidad;
}
void Enemigo::setVel(int valor)
{
    Velocidad = valor;
}
int Enemigo::getPuntos() const
{
    return Puntos;
}
int Enemigo::getCadenciaDisparo() const
{
    return CadenciaDisparo;
}

// DANO RECIBIDO: resta vida sin permitir valores negativos.
void Enemigo::recibirDanio(int valor)
{
    Vida -= valor;
    if (Vida < 0)
        Vida = 0;
}
// CONDICION DE VIDA: Sala la usa para eliminar muertos y sumar puntos.
bool Enemigo::estaVivo() const
{
    return Vida > 0;
}

// GEOMETRIA: posicion y rectangulo de colision de la forma.
sf::Vector2f Enemigo::getPosicion() const
{
    return m_forma.getPosition();
}
sf::FloatRect Enemigo::getCaja() const
{
    return m_forma.getGlobalBounds();
}

// MOVIMIENTO COMUN: direccion al objetivo, velocidad por delta time y distancia minima.
void Enemigo::moverHacia(sf::Vector2f objetivo, float dt, float distanciaMinima)
{
    const sf::Vector2f d = objetivo - m_forma.getPosition();
    const float distancia = d.length();
    if (distancia <= distanciaMinima)
        return;

    // No pasarse de la distancia minima en este frame
    float movimiento = Velocidad * TamCasillero * dt;
    if (movimiento > distancia - distanciaMinima)
        movimiento = distancia - distanciaMinima;

    m_forma.move(d / distancia * movimiento);
}

// DIBUJO DEL ENEMIGO: SFML llama este metodo al dibujar el objeto.
void Enemigo::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_forma, states);
}
