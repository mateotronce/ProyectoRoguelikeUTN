#include "Registros.h"
#include <cstring>

//  RegistroSala

// CONSTRUCTOR: ID y tipo por defecto; todas las puertas comienzan en -1.
RegistroSala::RegistroSala()
{
    setIdSala(0);
    setTipo(0);
    setSalaNorte(-1);
    setSalaSur(-1);
    setSalaEste(-1);
    setSalaOeste(-1);
    setOpcional(false);
}

// GETTERS Y SETTERS DE SALA: acceso a ID, tipo, puertas y opcionalidad.
int RegistroSala::getIdSala() const
{
    return _idSala;
}

void RegistroSala::setIdSala(int valor)
{
    _idSala = valor;
}

int RegistroSala::getTipo() const
{
    return _tipo;
}

void RegistroSala::setTipo(int valor)
{
    _tipo = valor;
}

int RegistroSala::getSalaNorte() const
{
    return _salaNorte;
}

void RegistroSala::setSalaNorte(int valor)
{
    _salaNorte = valor;
}

int RegistroSala::getSalaSur() const
{
    return _salaSur;
}

void RegistroSala::setSalaSur(int valor)
{
    _salaSur = valor;
}

int RegistroSala::getSalaEste() const
{
    return _salaEste;
}

void RegistroSala::setSalaEste(int valor)
{
    _salaEste = valor;
}

int RegistroSala::getSalaOeste() const
{
    return _salaOeste;
}

void RegistroSala::setSalaOeste(int valor)
{
    _salaOeste = valor;
}

bool RegistroSala::getOpcional() const
{
    return _opcional;
}

void RegistroSala::setOpcional(bool valor)
{
    _opcional = valor;
}

//  RegistroSalaEnemigo

// CONSTRUCTOR: inicializa la relacion sala-enemigo con cantidad cero.
RegistroSalaEnemigo::RegistroSalaEnemigo()
{
    setIdSala(0);
    setIdEnemigo(0);
    setCantidad(0);
}

// GETTERS Y SETTERS DE RELACION: sala, enemigo y cantidad.
int RegistroSalaEnemigo::getIdSala() const
{
    return _idSala;
}

void RegistroSalaEnemigo::setIdSala(int valor)
{
    _idSala = valor;
}

int RegistroSalaEnemigo::getIdEnemigo() const
{
    return _idEnemigo;
}

void RegistroSalaEnemigo::setIdEnemigo(int valor)
{
    _idEnemigo = valor;
}

int RegistroSalaEnemigo::getCantidad() const
{
    return _cantidad;
}

void RegistroSalaEnemigo::setCantidad(int valor)
{
    _cantidad = valor;
}

//  RegistroEnemigo

// CONSTRUCTOR: inicializa un registro de enemigo sin estadisticas ni nombre.
RegistroEnemigo::RegistroEnemigo()
{
    setIdEnemigo(0);
    setNombre("");
    setTipo(0);
    setVida(0);
    setDanio(0);
    setVelocidad(0);
    setCadenciaDisparo(0);
    setPuntos(0);
}

// GETTERS Y SETTERS DE ENEMIGO: ID, nombre, tipo y estadisticas base.
int RegistroEnemigo::getIdEnemigo() const
{
    return _idEnemigo;
}

void RegistroEnemigo::setIdEnemigo(int valor)
{
    _idEnemigo = valor;
}

const char* RegistroEnemigo::getNombre() const
{
    return _nombre;
}

// TEXTO DE TAMANO FIJO: copia el nombre y garantiza el terminador nulo.
void RegistroEnemigo::setNombre(const char* nombre)
{
    strncpy(_nombre, nombre, sizeof(_nombre) - 1);
    _nombre[sizeof(_nombre) - 1] = '\0';
}

int RegistroEnemigo::getTipo() const
{
    return _tipo;
}

void RegistroEnemigo::setTipo(int valor)
{
    _tipo = valor;
}

int RegistroEnemigo::getVida() const
{
    return _vida;
}

void RegistroEnemigo::setVida(int valor)
{
    _vida = valor;
}

int RegistroEnemigo::getDanio() const
{
    return _danio;
}

void RegistroEnemigo::setDanio(int valor)
{
    _danio = valor;
}

int RegistroEnemigo::getVelocidad() const
{
    return _velocidad;
}

void RegistroEnemigo::setVelocidad(int valor)
{
    _velocidad = valor;
}

int RegistroEnemigo::getCadenciaDisparo() const
{
    return _cadenciaDisparo;
}

void RegistroEnemigo::setCadenciaDisparo(int valor)
{
    _cadenciaDisparo = valor;
}

int RegistroEnemigo::getPuntos() const
{
    return _puntos;
}

void RegistroEnemigo::setPuntos(int valor)
{
    _puntos = valor;
}

//  RegistroModificador

// CONSTRUCTOR: inicializa un modificador sin efectos.
RegistroModificador::RegistroModificador()
{
    setIdModificador(0);
    setNombre("");
    setEsMaldicion(false);
    setAtributo1(0);
    setValor1(0);
    setAtributo2(0);
    setValor2(0);
}

// GETTERS Y SETTERS DE MODIFICADOR: ID, nombre, maldicion y pares atributo-valor.
int RegistroModificador::getIdModificador() const
{
    return _idModificador;
}

void RegistroModificador::setIdModificador(int valor)
{
    _idModificador = valor;
}

const char* RegistroModificador::getNombre() const
{
    return _nombre;
}

// Copia el nombre sin superar el espacio disponible y agrega el terminador nulo.
void RegistroModificador::setNombre(const char* nombre)
{
    strncpy(_nombre, nombre, sizeof(_nombre) - 1);
    _nombre[sizeof(_nombre) - 1] = '\0';
}

bool RegistroModificador::getEsMaldicion() const
{
    return _esMaldicion;
}

void RegistroModificador::setEsMaldicion(bool valor)
{
    _esMaldicion = valor;
}

int RegistroModificador::getAtributo1() const
{
    return _atributo1;
}

void RegistroModificador::setAtributo1(int valor)
{
    _atributo1 = valor;
}

int RegistroModificador::getValor1() const
{
    return _valor1;
}

void RegistroModificador::setValor1(int valor)
{
    _valor1 = valor;
}

int RegistroModificador::getAtributo2() const
{
    return _atributo2;
}

void RegistroModificador::setAtributo2(int valor)
{
    _atributo2 = valor;
}

int RegistroModificador::getValor2() const
{
    return _valor2;
}

void RegistroModificador::setValor2(int valor)
{
    _valor2 = valor;
}

//  RegistroRecompensa

// CONSTRUCTOR: multiplicador 1 y maldicion -1 por defecto.
RegistroRecompensa::RegistroRecompensa()
{
    setIdRecompensa(0);
    setIdSala(0);
    setNombre("");
    setIdMejora(0);
    setMultiplicador(1);
    setIdMaldicion(-1);
}

// GETTERS Y SETTERS DE RECOMPENSA: ID, sala, nombre, mejora y maldicion.
int RegistroRecompensa::getIdRecompensa() const
{
    return _idRecompensa;
}

void RegistroRecompensa::setIdRecompensa(int valor)
{
    _idRecompensa = valor;
}

int RegistroRecompensa::getIdSala() const
{
    return _idSala;
}

void RegistroRecompensa::setIdSala(int valor)
{
    _idSala = valor;
}

const char* RegistroRecompensa::getNombre() const
{
    return _nombre;
}

// Copia segura al arreglo de caracteres de tamano fijo.
void RegistroRecompensa::setNombre(const char* nombre)
{
    strncpy(_nombre, nombre, sizeof(_nombre) - 1);
    _nombre[sizeof(_nombre) - 1] = '\0';
}

int RegistroRecompensa::getIdMejora() const
{
    return _idMejora;
}

void RegistroRecompensa::setIdMejora(int valor)
{
    _idMejora = valor;
}

int RegistroRecompensa::getMultiplicador() const
{
    return _multiplicador;
}

void RegistroRecompensa::setMultiplicador(int valor)
{
    _multiplicador = valor;
}

int RegistroRecompensa::getIdMaldicion() const
{
    return _idMaldicion;
}

void RegistroRecompensa::setIdMaldicion(int valor)
{
    _idMaldicion = valor;
}

//  RegistroPartida

// ESTADO INICIAL DE PARTIDA: valores base del jugador, sala 1, puntaje cero y banderas desactivadas.
RegistroPartida::RegistroPartida()
{
    setNombreJugador("");
    setVidaActual(6);
    setVidaMaxima(6);
    setDanio(1);
    setVelocidad(3);
    setCantidadProyectiles(1);
    setAlcance(6);
    setVelocidadProyectil(8);
    setCadencia(400);
    setVidaOculta(false);
    setSalaActual(1);
    // INICIALIZA PROGRESO: ninguna de las diez salas esta completada.
    for (int i = 0; i < CantidadSalasCompletadas; i++)
    {
        setSalaCompletada(i, false);
    }
    // INICIALIZA HISTORIAL: -1 identifica cada espacio libre.
    for (int i = 0; i < CantidadModificadores; i++)
    {
        setModificador(i, -1);
    }
    setPuntaje(0);
    setFinalizada(false);
    setVictoria(false);
}

// GETTERS Y SETTERS DE PARTIDA: acceden a los datos que Juego guarda y restaura.
const char* RegistroPartida::getNombreJugador() const
{
    return _nombreJugador;
}

// Copia el nombre al char[20] y garantiza que termine en nulo.
void RegistroPartida::setNombreJugador(const char* nombreJugador)
{
    strncpy(_nombreJugador, nombreJugador, sizeof(_nombreJugador) - 1);
    _nombreJugador[sizeof(_nombreJugador) - 1] = '\0';
}

int RegistroPartida::getVidaActual() const
{
    return _vidaActual;
}

void RegistroPartida::setVidaActual(int valor)
{
    _vidaActual = valor;
}

int RegistroPartida::getVidaMaxima() const
{
    return _vidaMaxima;
}

void RegistroPartida::setVidaMaxima(int valor)
{
    _vidaMaxima = valor;
}

int RegistroPartida::getDanio() const
{
    return _danio;
}

void RegistroPartida::setDanio(int valor)
{
    _danio = valor;
}

int RegistroPartida::getVelocidad() const
{
    return _velocidad;
}

void RegistroPartida::setVelocidad(int valor)
{
    _velocidad = valor;
}

int RegistroPartida::getCantidadProyectiles() const
{
    return _cantidadProyectiles;
}

void RegistroPartida::setCantidadProyectiles(int valor)
{
    _cantidadProyectiles = valor;
}

int RegistroPartida::getAlcance() const
{
    return _alcance;
}

void RegistroPartida::setAlcance(int valor)
{
    _alcance = valor;
}

int RegistroPartida::getVelocidadProyectil() const
{
    return _velocidadProyectil;
}

void RegistroPartida::setVelocidadProyectil(int valor)
{
    _velocidadProyectil = valor;
}

int RegistroPartida::getCadencia() const
{
    return _cadencia;
}

void RegistroPartida::setCadencia(int valor)
{
    _cadencia = valor;
}

bool RegistroPartida::getVidaOculta() const
{
    return _vidaOculta;
}

void RegistroPartida::setVidaOculta(bool valor)
{
    _vidaOculta = valor;
}

int RegistroPartida::getSalaActual() const
{
    return _salaActual;
}

void RegistroPartida::setSalaActual(int valor)
{
    _salaActual = valor;
}

// LECTURA DE PROGRESO: valida el indice antes de consultar el arreglo.
bool RegistroPartida::getSalaCompletada(int posicion) const
{
    if (posicion < 0 || posicion >= CantidadSalasCompletadas)
    {
        return false;
    }
    return _salasCompletadas[posicion];
}

// ESCRITURA DE PROGRESO: modifica una posicion valida del arreglo de salas.
void RegistroPartida::setSalaCompletada(int posicion, bool valor)
{
    if (posicion < 0 || posicion >= CantidadSalasCompletadas)
    {
        return;
    }
    _salasCompletadas[posicion] = valor;
}

// LECTURA DE HISTORIAL: devuelve el ID almacenado o -1 si el indice no es valido.
int RegistroPartida::getModificador(int posicion) const
{
    if (posicion < 0 || posicion >= CantidadModificadores)
    {
        return -1;
    }
    return _modificadores[posicion];
}

// ESCRITURA DE HISTORIAL: valida el indice y almacena el ID.
void RegistroPartida::setModificador(int posicion, int valor)
{
    if (posicion < 0 || posicion >= CantidadModificadores)
    {
        return;
    }
    _modificadores[posicion] = valor;
}

// RESULTADO DE PARTIDA: acceso al puntaje y a las banderas de finalizacion y victoria.
int RegistroPartida::getPuntaje() const
{
    return _puntaje;
}

void RegistroPartida::setPuntaje(int valor)
{
    _puntaje = valor;
}

bool RegistroPartida::getFinalizada() const
{
    return _finalizada;
}

void RegistroPartida::setFinalizada(bool valor)
{
    _finalizada = valor;
}

bool RegistroPartida::getVictoria() const
{
    return _victoria;
}

void RegistroPartida::setVictoria(bool valor)
{
    _victoria = valor;
}
