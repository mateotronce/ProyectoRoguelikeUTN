#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

// Lista de opciones centradas: se elige con flechas + Enter o con el mouse
class Menu {
public:
    Menu(const sf::Font& fuente, std::vector<std::string> opciones, float yInicial);

    void setHabilitada(int indice, bool habilitada);
    // Vuelve a seleccionar la primera opcion habilitada
    void reiniciar();

    // Devuelve el indice de la opcion elegida, o -1 si no se eligio ninguna
    int procesarEvento(const sf::Event& evento);
    void dibujar(sf::RenderTarget& target) const;

private:
    static constexpr unsigned TamTexto = 28;
    static constexpr float Separacion = 50.f;

    sf::Text crearTexto(int indice) const;
    void mover(int paso);

    const sf::Font* m_fuente;
    std::vector<std::string> m_opciones;
    std::vector<bool> m_habilitadas;
    int m_seleccionada = 0;
    float m_y;
};
