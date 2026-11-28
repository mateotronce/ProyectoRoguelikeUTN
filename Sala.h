#pragma once
#include "Registros.h"
#include "Acolito.h"
#include "Hechicero.h"
#include "Guardian.h"
#include "Recompensa.h"
#include "Proyectil.h"
#include <vector>
#include <SFML/Graphics.hpp>

// RESULTADO DE UN FRAME: agrupa datos que Sala devuelve a Juego; no representa una entidad con comportamiento propio.
struct EventosSala {
    bool seCompleto = false;                  // se elimino al ultimo enemigo
    int puntos = 0;                           // puntos de los enemigos eliminados
    const Recompensa* recompensa = nullptr;   // recompensa que se tomo
};

// SALA: administra combate, puertas, enemigos y recompensas de una camara.
class Sala : public sf::Drawable {
private:
    static constexpr float EsperaAparicion = 1.f;  // segundos

    // IDENTIDAD Y CONEXIONES: puertas por direccion (-1 si no existe) y estado de progreso.
    int m_idSala = 0;
    int m_tipo = 0;
    int m_puertas[4] = {-1, -1, -1, -1};
    bool m_completada = false;
    bool m_opcional = false;

    // ESTADO DEL COMBATE: controla puertas, espera de aparicion y recogida de recompensa.
    bool m_enCombate = false;          // puertas trabadas
    float m_tiempoParaAparecer = 0.f;
    bool m_recompensaTomada = false;

    // Quienes aparecen al entrar (salen de SalaEnemigos.dat)
    std::vector<RegistroEnemigo> m_enemigosDeLaSala;

    // VECTORES DE ENEMIGOS ACTIVOS: separados por clase concreta; distintos del vector de registros.
    std::vector<Acolito> m_acolitos;
    std::vector<Hechicero> m_hechiceros;
    std::vector<Guardian> m_guardianes;
    // VECTOR DE RECOMPENSAS disponibles en esta sala.
    std::vector<Recompensa> m_recompensas;

    // GENERACION Y ACTUALIZACION: crea enemigos concretos y actualiza su comportamiento.
    void hacerAparecerEnemigos();
    void actualizarEnemigos(float dt, Jugador& jugador, std::vector<Proyectil>& proyectiles);
    // Devuelven los puntos ganados y la recompensa tomada
    int actualizarProyectiles(float dt, Jugador& jugador, std::vector<Proyectil>& proyectiles);
    const Recompensa* revisarRecompensas(Jugador& jugador);
    bool quedanEnemigos() const;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
    // CONSTRUCTORES: sala vacia o inicializada desde RegistroSala.
    Sala() = default;
    Sala(const RegistroSala& datos);

    // CONSULTAS DE SALA: identidad, tipo, conexiones y progreso.
    int getId() const;
    int getTipo() const;
    int getPuerta(int direccion) const;
    bool esOpcional() const;
    bool estaCompletada() const;
    void marcarCompletada();
    // Al continuar una partida: queda abierta y vacia
    void cargarComoCompletada();
    bool tieneEnemigos() const;   // sala de combate o final

    // CARGA DE CONTENIDO: copia registros de enemigos y objetos Recompensa desde CargadorDatos.
    void cargarEnemigos(const std::vector<RegistroEnemigo>& enemigos);
    void cargarRecompensas(const std::vector<Recompensa>& recompensas);

    // Se llama al entrar: si la sala no esta completada traba las puertas
    void entrar();

    // ACTUALIZACION POR FRAME: recibe jugador y proyectiles por referencia y devuelve los eventos.
    EventosSala actualizar(float dt, Jugador& jugador, std::vector<Proyectil>& proyectiles);

    // CONSULTAS DE ESTADO: limpieza, puertas y visibilidad de recompensas.
    bool estaLimpia() const;
    bool puertasAbiertas() const;
    bool recompensasVisibles() const;

    const std::vector<Recompensa>& getRecompensas() const;

    // 0 = norte, 1 = sur, 2 = este, 3 = oeste
    // Zona que hay que pisar para cruzar la puerta
    static sf::FloatRect getZonaPuerta(int direccion);
    // Donde aparece el jugador al llegar por esa puerta
    static sf::Vector2f getEntrada(int direccion);
};
