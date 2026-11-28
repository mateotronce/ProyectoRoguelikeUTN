#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Constantes.h"
#include "Proyectil.h"

// JUGADOR: contiene las estadisticas, temporizadores, forma y direccion del personaje.
class Jugador : public sf::Drawable {
public:
    // Constructor: recibe la posicion inicial; las estadisticas tienen valores iniciales en los atributos.
    Jugador(sf::Vector2f posInicial);

    // Getters
    std::string getNombre() const;
    int getVida() const;
    int getVidaMaxima() const;
    bool tieneVidaOculta() const;
    int getDanio() const;
    float getVel() const;
    int getCantidadProyectiles() const;
    int getAlcance() const;
    float getVelocidadProyectil() const;
    float getCadencia() const;

    sf::Vector2f getPosicion() const;
    sf::FloatRect getCaja() const;

    // Setters
    void setNombre(const std::string& nombre);
    void setVida(int vida);
    void setVidaMaxima(int vidaMaxima);
    void setVidaOculta(bool oculta);
    void setDanio(int danio);
    void setVel(float vel);
    void setCantidadProyectiles(int cantidad);
    void setAlcance(int alcance);
    void setVelocidadProyectil(float velocidad);
    void setCadencia(float cadencia);
    void setPosicion(sf::Vector2f pos);

    // MOVIMIENTO Y APUNTADO: actualizacion por frame y direccion hacia el objetivo.
    void actualizar(float dt);
    void apuntarHacia(sf::Vector2f objetivo);
    sf::Vector2f getDireccion() const;

    // Combate
    // DISPARO: recibe por referencia el vector de Juego, no crea un vector propio.
    void disparar(std::vector<Proyectil>& proyectiles);
    void recibirDanio(int danio);
    bool estaVivo() const;
    bool esInvulnerable() const;

    // No deja que el jugador salga del area de la sala
    void limitarA(const sf::FloatRect& area);

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    // CONSTANTES DE COMBATE: invulnerabilidad y separacion angular de los disparos.
    static constexpr float DuracionInvulnerable = 1.f;  // segundos
    static constexpr float AnguloAbanico = 15.f;        // grados entre proyectiles

    // ESTADISTICAS INICIALES: vida, dano, velocidad, disparos, alcance y cadencia.
    std::string m_nombre;
    int m_vidaMaxima = 6;
    int m_vida = 6;
    int m_danio = 1;
    float m_velocidad = 3.f;
    int m_cantidadProyectiles = 1;
    int m_alcance = 6;
    float m_velocidadProyectil = 8.f;
    float m_cadencia = 400.f; // Milisegundos entre disparos
    bool m_vidaOculta = false;

    // TEMPORIZADORES: cadencia de disparo y tiempo de invulnerabilidad restante.
    float m_tiempoDesdeDisparo = 0.f;   // segundos
    float m_tiempoInvulnerable = 0.f;   // segundos que le quedan

    // REPRESENTACION Y DIRECCION: forma visual y vector de apuntado.
    sf::RectangleShape m_forma;
    sf::Vector2f m_direccion{1.f, 0.f};
};
