#include "Objeto.h"
#include "Jugador.h"

// CONSTRUCTOR POR DEFECTO: representa un objeto sin efectos, con ID -1.
Objeto::Objeto() {
    m_id = -1;
    m_nombre = "";
    m_esMaldicion = false;
    m_atributo1 = 0;
    m_valor1 = 0;
    m_atributo2 = 0;
    m_valor2 = 0;
}

// CONSTRUCTOR CON DATOS: inicializa los efectos de la mejora o maldicion.
Objeto::Objeto(int id, std::string nombre, bool esMaldicion,
               int atributo1, int valor1, int atributo2, int valor2) {
    m_id = id;
    m_nombre = nombre;
    m_esMaldicion = esMaldicion;
    m_atributo1 = atributo1;
    m_valor1 = valor1;
    m_atributo2 = atributo2;
    m_valor2 = valor2;
}

// GETTERS: identidad, nombre y tipo de modificador.
int Objeto::getId() const { return m_id; }
std::string Objeto::getNombre() const { return m_nombre; }
bool Objeto::esMaldicion() const { return m_esMaldicion; }

// MODIFICACION DE ATRIBUTOS: el ID selecciona el setter y el valor se suma al atributo correspondiente (vida oculta es una bandera).
void Objeto::aplicarEfecto(Jugador& jugador, int atributo, int valor) const {
    // Los numeros corresponden a los atributos de Modificadores.dat.
    switch (atributo) {
        case 1: jugador.setVidaMaxima(jugador.getVidaMaxima() + valor); break;
        case 2: jugador.setDanio(jugador.getDanio() + valor); break;
        case 3: jugador.setVel(jugador.getVel() + valor); break;
        case 4: jugador.setCantidadProyectiles(jugador.getCantidadProyectiles() + valor); break;
        case 5: jugador.setAlcance(jugador.getAlcance() + valor); break;
        case 6: jugador.setCadencia(jugador.getCadencia() + valor); break;
        case 7: jugador.setVidaOculta(valor == 1); break;
        case 8: jugador.setVida(jugador.getVida() + valor); break;
        case 9: jugador.setVelocidadProyectil(jugador.getVelocidadProyectil() + valor); break;
    }
}

// APLICACION REPETIDA: ejecuta el primer efecto y el segundo si existe, tantas veces como se indique.
void Objeto::aplicar(Jugador& jugador, int veces) const {
    for (int i = 0; i < veces; i++) {
        aplicarEfecto(jugador, m_atributo1, m_valor1);
        if (m_atributo2 != 0) {
            aplicarEfecto(jugador, m_atributo2, m_valor2);
        }
    }
}
