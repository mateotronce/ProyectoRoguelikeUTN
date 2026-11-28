#include "Juego.h"
#include "Constantes.h"
#include <algorithm>
#include <iostream>

// CONSTRUCTOR: inicializa ventana, jugador y menus mediante la lista de inicializacion.
Juego::Juego()
    : m_ventana(sf::VideoMode({800, 600}), "Diez Sellos"),
      m_jugador({400.f, 300.f}),
      m_menuPrincipal(m_fuente, {"Nueva partida", "Continuar", "Salir"}, 260.f),
      m_menuConfirmar(m_fuente, {"No", "Si, reemplazar"}, 300.f),
      m_menuPausa(m_fuente, {"Continuar", "Salir al menu"}, 280.f),
      m_menuFin(m_fuente, {"Volver al menu"}, 380.f)
{
    // Limite de FPS y preparacion de recursos antes de empezar.
    m_ventana.setFramerateLimit(60);

    // Datos fijos y fuente
    if (!m_datos.cargar())
        std::cerr << "No se pudieron cargar los archivos de data/\n";
    else if (!m_fuente.openFromFile("fonts/tuffy.ttf"))
        std::cerr << "No se pudo cargar fonts/tuffy.ttf\n";
    else
        m_listo = true;

    cambiarEstado(Estado::Menu);
}

// CICLO PRINCIPAL: procesa eventos, calcula delta time, actualiza y dibuja cada frame.
int Juego::ejecutar()
{
    if (!m_listo)
        return 1;

    while (m_ventana.isOpen())
    {
        procesarEventos();

        // se limita dt para que un tiron (ej: mover la ventana) no teletransporte todo
        const float dt = std::min(m_reloj.restart().asSeconds(), 0.05f);
        if (m_estado == Estado::Partida)
            actualizarPartida(dt);

        dibujar();
    }
    return 0;
}


// NUEVA PARTIDA: crea un RegistroPartida con valores iniciales y reemplaza el guardado.
void Juego::nuevaPartida()
{
    RegistroPartida partida;
    partida.setNombreJugador(m_nombreIngresado.c_str());
    cargarPartida(partida);

    // Arranca en el centro de la sala 1 y reemplaza el guardado anterior
    m_jugador.setPosicion({400.f, 300.f});
    guardarPartida();
}

// CARGAR PARTIDA: restaura mapa, jugador y estado a partir del registro recibido por referencia constante.
void Juego::cargarPartida(const RegistroPartida& partida)
{
    m_partida = partida;

    // Mapa desde cero; las salas completadas quedan abiertas y vacias
    m_datos.armarMapa(m_mapa);
    for (int i = 0; i < 10; i++)
        if (partida.getSalaCompletada(i))
            m_mapa.getSala(i + 1)->cargarComoCompletada();
    m_mapa.setSalaActual(partida.getSalaActual());

    // Estadisticas (primero la vida maxima para que no recorte la vida actual)
    m_jugador = Jugador({400.f, 300.f});
    m_jugador.setNombre(partida.getNombreJugador());
    m_jugador.setVidaMaxima(partida.getVidaMaxima());
    m_jugador.setVida(partida.getVidaActual());
    m_jugador.setDanio(partida.getDanio());
    m_jugador.setVel(partida.getVelocidad());
    m_jugador.setCantidadProyectiles(partida.getCantidadProyectiles());
    m_jugador.setAlcance(partida.getAlcance());
    m_jugador.setVelocidadProyectil(partida.getVelocidadProyectil());
    m_jugador.setCadencia(partida.getCadencia());
    m_jugador.setVidaOculta(partida.getVidaOculta());

    // Aparece en la primera puerta de la sala, lejos de donde salen los enemigos
    Sala& sala = m_mapa.getSalaActual();
    for (int direccion = 0; direccion < 4; direccion++)
    {
        if (sala.getPuerta(direccion) != -1)
        {
            m_jugador.setPosicion(Sala::getEntrada(direccion));
            break;
        }
    }

    // Limpia los disparos anteriores antes de entrar a la sala recuperada.
    m_proyectiles.clear();
    sala.entrar();
}

// GUARDADO: copia las estadisticas y el progreso de las salas a m_partida y escribe Partida.dat.
void Juego::guardarPartida()
{
    m_partida.setVidaActual(m_jugador.getVida());
    m_partida.setVidaMaxima(m_jugador.getVidaMaxima());
    m_partida.setDanio(m_jugador.getDanio());
    m_partida.setVelocidad(static_cast<int>(m_jugador.getVel()));
    m_partida.setCantidadProyectiles(m_jugador.getCantidadProyectiles());
    m_partida.setAlcance(m_jugador.getAlcance());
    m_partida.setVelocidadProyectil(static_cast<int>(m_jugador.getVelocidadProyectil()));
    m_partida.setCadencia(static_cast<int>(m_jugador.getCadencia()));
    m_partida.setVidaOculta(m_jugador.tieneVidaOculta());

    m_partida.setSalaActual(m_mapa.getNumeroSalaActual());
    for (int i = 0; i < 10; i++)
        m_partida.setSalaCompletada(i, m_mapa.getSala(i + 1)->estaCompletada());

    if (!m_archivo.guardar(m_partida))
        std::cerr << "No se pudo guardar la partida\n";
}

// VICTORIA O DERROTA: marca la partida finalizada, guarda y cambia a la pantalla de fin.
void Juego::terminarPartida(bool victoria)
{
    if (victoria)
        m_partida.setPuntaje(m_partida.getPuntaje() + PuntosVictoria);

    // Una partida finalizada no se puede continuar
    m_partida.setFinalizada(true);
    m_partida.setVictoria(victoria);
    guardarPartida();
    cambiarEstado(Estado::Fin);
}

// HISTORIAL: guarda el ID de la mejora o maldicion en el primer espacio libre.
void Juego::registrarModificador(int idModificador)
{
    for (int i = 0; i < RegistroPartida::CantidadModificadores; i++)
    {
        if (m_partida.getModificador(i) == -1)
        {
            m_partida.setModificador(i, idModificador);
            return;
        }
    }
}

// CAMBIO DE ESTADO: controla cursor, disponibilidad de Continuar y seleccion de menus.
void Juego::cambiarEstado(Estado estado)
{
    m_estado = estado;

    // La mira reemplaza al cursor solo durante la partida
    m_ventana.setMouseCursorVisible(estado != Estado::Partida);

    // Cada menu arranca en su primera opcion
    if (estado == Estado::Menu)
    {
        m_menuPrincipal.setHabilitada(1, m_archivo.hayPartidaActiva());
        m_menuPrincipal.reiniciar();
    }
    else if (estado == Estado::Confirmar)
        m_menuConfirmar.reiniciar();
    else if (estado == Estado::Pausa)
        m_menuPausa.reiniciar();
    else if (estado == Estado::Fin)
        m_menuFin.reiniciar();
}


// EVENTOS SFML: extrae los eventos pendientes y deriva los que no cierran la ventana.
void Juego::procesarEventos()
{
    while (const std::optional evento = m_ventana.pollEvent())
    {
        if (evento->is<sf::Event::Closed>())
            m_ventana.close();
        else
            procesarEvento(*evento);
    }
}

// CONTROLES POR ESTADO: interpreta teclado y mouse segun la pantalla actual.
void Juego::procesarEvento(const sf::Event& evento)
{
    const auto* tecla = evento.getIf<sf::Event::KeyPressed>();
    const bool esc = tecla && tecla->code == sf::Keyboard::Key::Escape;

    switch (m_estado)
    {
    // MENU PRINCIPAL: nueva partida, continuar desde archivo o salir.
    case Estado::Menu:
    {
        const int opcion = m_menuPrincipal.procesarEvento(evento);
        if (opcion == 0)
        {
            // Si hay una partida sin terminar, se pide confirmacion antes de reemplazarla
            m_nombreIngresado.clear();
            cambiarEstado(m_archivo.hayPartidaActiva() ? Estado::Confirmar : Estado::IngresoNombre);
        }
        else if (opcion == 1)
        {
            cargarPartida(m_archivo.leer());
            cambiarEstado(Estado::Partida);
        }
        else if (opcion == 2)
            m_ventana.close();
        break;
    }
    // CONFIRMACION: acepta o cancela el reemplazo del guardado.
    case Estado::Confirmar:
    {
        const int opcion = m_menuConfirmar.procesarEvento(evento);
        if (opcion == 1)
            cambiarEstado(Estado::IngresoNombre);
        else if (opcion == 0 || esc)
            cambiarEstado(Estado::Menu);
        break;
    }
    // INGRESO DE NOMBRE: limita caracteres y permite comenzar con Enter.
    case Estado::IngresoNombre:
        if (const auto* texto = evento.getIf<sf::Event::TextEntered>())
        {
            // Backspace borra; solo se aceptan caracteres comunes
            if (texto->unicode == 8 && !m_nombreIngresado.empty())
                m_nombreIngresado.pop_back();
            else if (texto->unicode >= 32 && texto->unicode < 127 && m_nombreIngresado.size() < LargoNombre)
                m_nombreIngresado += static_cast<char>(texto->unicode);
        }
        if (tecla && tecla->code == sf::Keyboard::Key::Enter && !m_nombreIngresado.empty())
        {
            nuevaPartida();
            cambiarEstado(Estado::Partida);
        }
        else if (esc)
            cambiarEstado(Estado::Menu);
        break;
    // PAUSA: Escape detiene las actualizaciones de la partida.
    case Estado::Partida:
        if (esc)
            cambiarEstado(Estado::Pausa);
        break;
    // MENU DE PAUSA: reanuda o vuelve al menu sin guardar el combate actual.
    case Estado::Pausa:
    {
        // Salir al menu no guarda: queda el ultimo guardado
        const int opcion = m_menuPausa.procesarEvento(evento);
        if (opcion == 0 || esc)
            cambiarEstado(Estado::Partida);
        else if (opcion == 1)
            cambiarEstado(Estado::Menu);
        break;
    }
    // PANTALLA FINAL: permite regresar al menu principal.
    case Estado::Fin:
        if (m_menuFin.procesarEvento(evento) == 0)
            cambiarEstado(Estado::Menu);
        break;
    }
}

// ACTUALIZACION DE PARTIDA: coordina jugador, sala, puntaje, recompensas y transiciones.
void Juego::actualizarPartida(float dt)
{
    // Convierte la posicion del mouse de pixeles de ventana a coordenadas del juego.
    const sf::Vector2f posMouse = m_ventana.mapPixelToCoords(sf::Mouse::getPosition(m_ventana));

    // Jugador
    m_jugador.actualizar(dt);
    m_jugador.limitarA(AreaSala);
    m_jugador.apuntarHacia(posMouse);
    m_mira.setPosicion(posMouse);

    // DISPARO DEL JUGADOR: pasa m_proyectiles por referencia para agregar disparos al vector original.
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        m_jugador.disparar(m_proyectiles);

    // ACTUALIZACION DE SALA: pasa jugador y vector por referencia; recibe puntos, finalizacion y recompensa.
    const EventosSala eventos = m_mapa.getSalaActual().actualizar(dt, m_jugador, m_proyectiles);
    m_partida.setPuntaje(m_partida.getPuntaje() + eventos.puntos);

    // CONDICION DE DERROTA: la vida del jugador llego a cero.
    if (!m_jugador.estaVivo())
    {
        terminarPartida(false);
        return;
    }

    // Recompensa tomada: se anota en el historial y se guarda
    if (eventos.recompensa != nullptr)
    {
        registrarModificador(eventos.recompensa->getIdMejora());
        if (eventos.recompensa->tieneMaldicion())
            registrarModificador(eventos.recompensa->getIdMaldicion());
        guardarPartida();
    }

    // Sala limpia: suma puntos y guarda; en la sala 10 se gana
    // VICTORIA: suma puntos por sala y termina la partida al completar la sala 10.
    if (eventos.seCompleto)
    {
        m_partida.setPuntaje(m_partida.getPuntaje() + PuntosSala);
        if (m_mapa.getNumeroSalaActual() == 10)
        {
            terminarPartida(true);
            return;
        }
        guardarPartida();
    }

    // Cambio de sala al pisar una puerta abierta
    for (int direccion = 0; direccion < 4; direccion++)
    {
        if (chocan(m_jugador.getCaja(), Sala::getZonaPuerta(direccion)) && m_mapa.cambiarSala(direccion))
        {
            // se entra por la puerta opuesta de la sala nueva
            const int opuesta[4] = {1, 0, 3, 2};
            m_jugador.setPosicion(Sala::getEntrada(opuesta[direccion]));
            // CAMBIO DE SALA: elimina los disparos de la sala anterior y prepara la nueva.
            m_proyectiles.clear();
            m_mapa.getSalaActual().entrar();

            // Se guarda la sala actual: si se sale en medio del combate, al continuar se reinicia
            guardarPartida();
            break;
        }
    }
}


// RENDERIZADO POR ESTADO: limpia la ventana, dibuja la pantalla correspondiente y presenta el frame.
void Juego::dibujar()
{
    m_ventana.clear(sf::Color(20, 18, 22));

    switch (m_estado)
    {
    case Estado::Menu:
        dibujarTextoCentrado("DIEZ SELLOS", 56, 110.f, sf::Color(230, 190, 50));
        m_menuPrincipal.dibujar(m_ventana);
        break;
    case Estado::Confirmar:
        dibujarTextoCentrado("Ya hay una partida guardada.", 24, 190.f);
        dibujarTextoCentrado("Si empezas una nueva, se reemplaza.", 24, 225.f);
        m_menuConfirmar.dibujar(m_ventana);
        break;
    case Estado::IngresoNombre:
        dibujarTextoCentrado("Ingresa tu nombre", 32, 200.f);
        dibujarTextoCentrado(m_nombreIngresado + "_", 32, 270.f, sf::Color::Yellow);
        dibujarTextoCentrado("Enter para empezar  -  Esc para volver", 18, 360.f, sf::Color(160, 160, 160));
        break;
    case Estado::Partida:
        dibujarPartida();
        m_ventana.draw(m_mira);
        break;
    case Estado::Pausa:
        dibujarPartida();
        dibujarOscurecido();
        dibujarTextoCentrado("PAUSA", 48, 170.f);
        m_menuPausa.dibujar(m_ventana);
        break;
    case Estado::Fin:
        dibujarPartida();
        dibujarOscurecido();
        if (m_partida.getVictoria())
        {
            dibujarTextoCentrado("VICTORIA", 56, 140.f, sf::Color(230, 190, 50));
            dibujarTextoCentrado("El ultimo sello se rompio", 22, 215.f);
        }
        else
        {
            dibujarTextoCentrado("DERROTA", 56, 140.f, sf::Color(200, 50, 50));
            dibujarTextoCentrado("La cripta te reclamo", 22, 215.f);
        }
        dibujarTextoCentrado(std::string(m_partida.getNombreJugador()) + "  -  Puntaje: "
                             + std::to_string(m_partida.getPuntaje()), 26, 280.f);
        m_menuFin.dibujar(m_ventana);
        break;
    }

    m_ventana.display();
}

// DIBUJO DE PARTIDA: sala, proyectiles, jugador e interfaz, en ese orden.
void Juego::dibujarPartida()
{
    m_ventana.draw(m_mapa.getSalaActual());
    for (const Proyectil& proyectil : m_proyectiles)
        m_ventana.draw(proyectil);
    m_ventana.draw(m_jugador);
    dibujarHud();
}

// HUD: muestra vida, sala, puntaje, estadisticas y descripcion de recompensas.
void Juego::dibujarHud()
{
    // Corazones arriba a la izquierda (no se muestran con la maldicion de vida oculta)
    if (!m_jugador.tieneVidaOculta())
    {
        sf::RectangleShape corazon({18.f, 18.f});
        for (int i = 0; i < m_jugador.getVidaMaxima(); i++)
        {
            corazon.setPosition({15.f + i * 24.f, 16.f});
            corazon.setFillColor(i < m_jugador.getVida() ? sf::Color::Red : sf::Color(70, 20, 20));
            m_ventana.draw(corazon);
        }
    }

    // Sala y puntaje arriba a la derecha
    const Sala& sala = m_mapa.getSalaActual();
    sf::Text texto(m_fuente, "Sala " + std::to_string(sala.getId())
                   + "    Puntos " + std::to_string(m_partida.getPuntaje()), 18);
    texto.setPosition({560.f, 14.f});
    m_ventana.draw(texto);

    // Estadisticas abajo a la izquierda
    texto.setCharacterSize(14);
    texto.setString("Danio " + std::to_string(m_jugador.getDanio())
                    + "  Vel " + std::to_string(static_cast<int>(m_jugador.getVel()))
                    + "  Proy " + std::to_string(m_jugador.getCantidadProyectiles())
                    + "  Alc " + std::to_string(m_jugador.getAlcance())
                    + "  Cad " + std::to_string(static_cast<int>(m_jugador.getCadencia())));
    texto.setPosition({60.f, 565.f});
    m_ventana.draw(texto);

    if (!sala.recompensasVisibles())
        return;

    // Nombre centrado debajo de cada recompensa
    for (const Recompensa& recompensa : sala.getRecompensas())
    {
        texto.setString(recompensa.getDescripcion());
        texto.setOrigin({texto.getLocalBounds().size.x / 2.f, 0.f});
        texto.setPosition(recompensa.getPosicion() + sf::Vector2f{0.f, 32.f});
        m_ventana.draw(texto);
    }
}

// Capa negra semitransparente para pausa y fin
// SUPERPOSICION OSCURA: fondo de pausa y pantalla final.
void Juego::dibujarOscurecido()
{
    sf::RectangleShape capa({800.f, 600.f});
    capa.setFillColor(sf::Color(0, 0, 0, 170));
    m_ventana.draw(capa);
}

// TEXTO CENTRADO: crea texto SFML y ajusta su origen para centrarlo.
void Juego::dibujarTextoCentrado(const std::string& texto, unsigned tamanio, float y, sf::Color color)
{
    sf::Text t(m_fuente, texto, tamanio);
    t.setOrigin({t.getLocalBounds().size.x / 2.f, 0.f});
    t.setPosition({400.f, y});
    t.setFillColor(color);
    m_ventana.draw(t);
}
