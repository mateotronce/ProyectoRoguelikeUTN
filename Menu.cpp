#include "Menu.h"

// CONSTRUCTOR: guarda la direccion de la fuente, copia las opciones y las habilita inicialmente.
Menu::Menu(const sf::Font& fuente, std::vector<std::string> opciones, float yInicial)
    : m_fuente(&fuente), m_opciones(opciones), m_habilitadas(opciones.size(), true), m_y(yInicial) {
}

// HABILITAR OPCION: Juego lo usa para permitir o bloquear Continuar.
void Menu::setHabilitada(int indice, bool habilitada) {
    m_habilitadas[indice] = habilitada;
    if (!habilitada && m_seleccionada == indice)
        reiniciar();
}

// SELECCION INICIAL: vuelve a la primera opcion habilitada.
void Menu::reiniciar() {
    m_seleccionada = 0;
    while (m_seleccionada < static_cast<int>(m_opciones.size()) - 1 && !m_habilitadas[m_seleccionada])
        m_seleccionada++;
}

// Texto de una opcion, centrado en x
sf::Text Menu::crearTexto(int indice) const {
    sf::Text texto(*m_fuente, m_opciones[indice], TamTexto);
    texto.setOrigin({texto.getLocalBounds().size.x / 2.f, 0.f});
    texto.setPosition({400.f, m_y + indice * Separacion});
    return texto;
}

// Pasa a la opcion siguiente o anterior saltando las deshabilitadas
void Menu::mover(int paso) {
    const int cantidad = static_cast<int>(m_opciones.size());
    int indice = m_seleccionada;
    for (int i = 0; i < cantidad; i++) {
        indice = (indice + paso + cantidad) % cantidad;
        if (m_habilitadas[indice]) {
            m_seleccionada = indice;
            return;
        }
    }
}

// ENTRADA DE MENU: devuelve el indice elegido con teclado o mouse, o -1 si no se elige nada.
int Menu::procesarEvento(const sf::Event& evento) {
    // Teclado
    if (const auto* tecla = evento.getIf<sf::Event::KeyPressed>()) {
        if (tecla->code == sf::Keyboard::Key::Up) mover(-1);
        else if (tecla->code == sf::Keyboard::Key::Down) mover(1);
        else if (tecla->code == sf::Keyboard::Key::Enter && m_habilitadas[m_seleccionada])
            return m_seleccionada;
    }

    // Mouse: pasar por encima selecciona, el clic elige
    if (const auto* movimiento = evento.getIf<sf::Event::MouseMoved>()) {
        const sf::Vector2f pos(movimiento->position);
        for (size_t i = 0; i < m_opciones.size(); i++)
            if (m_habilitadas[i] && crearTexto(i).getGlobalBounds().contains(pos))
                m_seleccionada = i;
    }
    if (const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>()) {
        const sf::Vector2f pos(clic->position);
        for (size_t i = 0; i < m_opciones.size(); i++)
            if (clic->button == sf::Mouse::Button::Left && m_habilitadas[i]
                && crearTexto(i).getGlobalBounds().contains(pos))
                return i;
    }
    return -1;
}

// DIBUJO DEL MENU: genera cada texto y distingue seleccion y opciones deshabilitadas.
void Menu::dibujar(sf::RenderTarget& target) const {
    for (size_t i = 0; i < m_opciones.size(); i++) {
        sf::Text texto = crearTexto(i);
        if (!m_habilitadas[i]) texto.setFillColor(sf::Color(90, 90, 90));
        else if (static_cast<int>(i) == m_seleccionada) texto.setFillColor(sf::Color::Yellow);
        target.draw(texto);
    }
}
