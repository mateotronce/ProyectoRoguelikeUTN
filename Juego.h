#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "ArchivoPartida.h"
#include "CargadorDatos.h"
#include "Jugador.h"
#include "Mapa.h"
#include "Menu.h"
#include "Mira.h"
#include "Proyectil.h"
#include "Registros.h"

// Administra la ventana, el ciclo de SFML y el estado actual del juego
class Juego {
public:
    Juego();
    int ejecutar();

private:
    enum class Estado { Menu, Confirmar, IngresoNombre, Partida, Pausa, Fin };

    static constexpr int PuntosSala = 50;
    static constexpr int PuntosVictoria = 500;
    static constexpr size_t LargoNombre = 19;   // entra en char[20]

    // Partida
    void nuevaPartida();
    void cargarPartida(const RegistroPartida& partida);
    void guardarPartida();
    void terminarPartida(bool victoria);
    void registrarModificador(int idModificador);

    void cambiarEstado(Estado estado);

    // Ciclo
    void procesarEventos();
    void procesarEvento(const sf::Event& evento);
    void actualizarPartida(float dt);
    void dibujar();

    // Dibujo
    void dibujarPartida();
    void dibujarHud();
    void dibujarOscurecido();
    void dibujarTextoCentrado(const std::string& texto, unsigned tamanio, float y,
                              sf::Color color = sf::Color::White);

    sf::RenderWindow m_ventana;
    sf::Font m_fuente;
    bool m_listo = false;

    CargadorDatos m_datos;
    ArchivoPartida m_archivo;
    Mapa m_mapa;
    Jugador m_jugador;
    Mira m_mira;
    std::vector<Proyectil> m_proyectiles;
    RegistroPartida m_partida;   // nombre, puntaje e historial de la partida en curso

    Estado m_estado = Estado::Menu;
    std::string m_nombreIngresado;

    Menu m_menuPrincipal;
    Menu m_menuConfirmar;
    Menu m_menuPausa;
    Menu m_menuFin;

    sf::Clock m_reloj;
};
