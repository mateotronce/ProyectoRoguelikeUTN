#pragma once
#include <cstring>

// registros binarios de los archivos .dat
// Son clases con atributos privados de tamano fijo, usadas con fread/fwrite en este proyecto.
// las entidades del juego (Sala, Enemigo, Objeto, Recompensa, Jugador) se construyen a partir de estos registros

// copia un texto a un char[] sin desbordarlo y siempre lo termina en '\0'.
inline void copiarTexto(char* destino, int tamanio, const char* origen)
{
    strncpy(destino, origen, tamanio - 1);
    destino[tamanio - 1] = '\0';
}

// Representacion de una fila de Salas.dat.
class RegistroSala
{

private:
    // ATRIBUTOS PRIVADOS: datos del registro; se accede mediante metodos publicos.
    int _idSala;
    int _tipo;
    int _salaNorte;
    int _salaSur;
    int _salaEste;
    int _salaOeste;
    bool _opcional;

public:
    // CONSTRUCTOR Y ACCESO: inicializa campos; getters y setters consultan o modifican el registro.
    RegistroSala();

    int getIdSala() const;
    int getTipo() const;
    int getSalaNorte() const;
    int getSalaSur() const;
    int getSalaEste() const;
    int getSalaOeste() const;
    bool getOpcional() const;
    void setIdSala(int valor);
    void setTipo(int valor);
    void setSalaNorte(int valor);
    void setSalaSur(int valor);
    void setSalaEste(int valor);
    void setSalaOeste(int valor);
    void setOpcional(bool valor);

};

// Una fila de SalaEnemigos.dat, cuantos enemigos de un tipo hay en una sala.
class RegistroSalaEnemigo
{

private:
    int _idSala;
    int _idEnemigo;
    int _cantidad;

public:
    // CONSTRUCTOR Y ACCESO: identifica la sala, el tipo de enemigo y la cantidad.
    RegistroSalaEnemigo();

    int getIdSala() const;
    int getIdEnemigo() const;
    int getCantidad() const;
    void setIdSala(int valor);
    void setIdEnemigo(int valor);
    void setCantidad(int valor);
};

// Una fila de Enemigos.dat
class RegistroEnemigo
{

private:
    int _idEnemigo;
    char _nombre[30];
    int _tipo;             // 1 cuerpo a cuerpo, 2 a distancia, 3 tanque
    int _vida;
    int _danio;
    int _velocidad;
    int _cadenciaDisparo;  // ms entre disparos (0 = no dispara)
    int _puntos;

public:
    // CONSTRUCTOR Y ACCESO: estadisticas base y nombre del tipo de enemigo.
    RegistroEnemigo();

    int getIdEnemigo() const;
    int getTipo() const;
    int getVida() const;
    int getDanio() const;
    int getVelocidad() const;
    int getCadenciaDisparo() const;
    int getPuntos() const;
    const char* getNombre() const;
    void setIdEnemigo(int valor);
    void setNombre(const char* nombre);
    void setTipo(int valor);
    void setVida(int valor);
    void setDanio(int valor);
    void setVelocidad(int valor);
    void setCadenciaDisparo(int valor);
    void setPuntos(int valor);
};

// Una fila de Modificadores.dat
// Atributos: 1 vida maxima, 2 danio, 3 velocidad, 4 proyectiles, 5 alcance,
//            6 cadencia, 7 vida oculta, 8 vida actual, 9 velocidad proyectil.
// "valor" es el cambio que se SUMA al atributo (negativo = resta).

class RegistroModificador
{

private:
    int _idModificador;
    char _nombre[30];
    bool _esMaldicion;
    int _atributo1;
    int _valor1;
    int _atributo2;   // 0 = no hay segundo efecto
    int _valor2;

public:
    // CONSTRUCTOR Y ACCESO: tipo de modificador y hasta dos efectos.
    RegistroModificador();

    int getIdModificador() const;
    void setIdModificador(int valor);
    const char* getNombre() const;
    void setNombre(const char* nombre);
    bool getEsMaldicion() const;
    void setEsMaldicion(bool valor);
    int getAtributo1() const;
    void setAtributo1(int valor);
    int getValor1() const;
    void setValor1(int valor);
    int getAtributo2() const;
    void setAtributo2(int valor);
    int getValor2() const;
    void setValor2(int valor);
};

// Una fila de Recompensas.dat
class RegistroRecompensa
{

private:
    int _idRecompensa;
    int _idSala;
    char _nombre[30];
    int _idMejora;         // id en Modificadores.dat
    int _multiplicador;    // veces que se aplica la mejora
    int _idMaldicion;     // -1 = sin maldicion

public:
    // CONSTRUCTOR Y ACCESO: vinculos por ID con sala, mejora y maldicion.
    RegistroRecompensa();

    int getIdRecompensa() const;
    int getIdSala() const;
    int getIdMejora() const;
    int getMultiplicador() const;
    int getIdMaldicion() const;
    const char* getNombre() const;
    void setIdRecompensa(int valor);
    void setIdSala(int valor);
    void setNombre(const char* nombre);
    void setIdMejora(int valor);
    void setMultiplicador(int valor);
    void setIdMaldicion(int valor);
};

// El unico registro de Partida.dat.
class RegistroPartida
{

private:
    // DATOS PERSISTIDOS: nombre, estadisticas, sala actual, progreso, historial y resultado.
    char _nombreJugador[20];
    int _vidaActual;
    int _vidaMaxima;
    int _danio;
    int _velocidad;
    int _cantidadProyectiles;
    int _alcance;
    int _velocidadProyectil;
    int _cadencia;
    bool _vidaOculta;
    int _salaActual;
    bool _salasCompletadas[10];   // una por sala (posicion 0 = sala 1)
    int _modificadores[20];   // ids obtenidos (-1 = lugar libre)
    int _puntaje;
    bool _finalizada;
    bool _victoria;

public:
    // TAMANOS FIJOS: cantidad de posiciones de los arreglos de progreso e historial.
    static const int CantidadSalasCompletadas = 10;
    static const int CantidadModificadores = 20;
    // CONSTRUCTOR: configura el estado inicial de una nueva partida.
    RegistroPartida();

    // GETTERS: recuperan los datos del guardado, incluidas las posiciones de los arreglos.
    const char* getNombreJugador() const;
    int getVidaActual() const;
    int getVidaMaxima() const;
    int getDanio() const;
    int getVelocidad() const;
    int getCantidadProyectiles() const;
    int getAlcance() const;
    int getVelocidadProyectil() const;
    int getCadencia() const;
    bool getVidaOculta() const;
    int getSalaActual() const;
    bool getSalaCompletada(int posicion) const;
    int getModificador(int posicion) const;
    int getPuntaje() const;
    bool getFinalizada() const;
    bool getVictoria() const;

    // SETTERS: actualizan el registro antes de escribirlo en Partida.dat.
    void setNombreJugador(const char* nombreJugador);
    void setVidaActual(int valor);
    void setVidaMaxima(int valor);
    void setDanio(int valor);
    void setVelocidad(int valor);
    void setCantidadProyectiles(int valor);
    void setAlcance(int valor);
    void setVelocidadProyectil(int valor);
    void setCadencia(int valor);
    void setVidaOculta(bool valor);
    void setSalaActual(int valor);
    void setSalaCompletada(int posicion, bool valor);
    void setModificador(int posicion, int valor);
    void setPuntaje(int valor);
    void setFinalizada(bool valor);
    void setVictoria(bool valor);
};
