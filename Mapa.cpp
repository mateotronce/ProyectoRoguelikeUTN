#include "Mapa.h"

// BUSQUEDA EN MATRIZ: devuelve las coordenadas de un ID mediante referencias.
bool Mapa::buscarPosicion(int idSala, int& fila, int& columna) const {
    for (int f = 0; f < 4; f++) {
        for (int c = 0; c < 6; c++) {
            if (m_matriz[f][c] == idSala) {
                fila = f;
                columna = c;
                return true;
            }
        }
    }
    return false;
}

// CONSULTA DE CASILLA: valida limites antes de acceder a la matriz.
int Mapa::getIdEnPosicion(int fila, int columna) const {
    if (fila < 0 || fila >= 4 || columna < 0 || columna >= 6)
        return 0;

    return m_matriz[fila][columna];
}

// CARGA DEL MAPA: verifica los diez registros y construye las salas en un arreglo temporal.
bool Mapa::cargar(const std::vector<RegistroSala>& registros) {
    if (registros.size() != 10)
        return false;

    // Arreglos temporales para construir salas y detectar IDs duplicados.
    Sala nuevasSalas[10];
    bool vistos[10] = {false};

    for (int i = 0; i < 10; i++) {
        // DECLARACION DE DATOS DE SALA: referencia constante al registro actual.
        const RegistroSala& datos = registros[i];

        if (datos.getIdSala() < 1 || datos.getIdSala() > 10)
            return false;
        if (vistos[datos.getIdSala() - 1])
            return false;
        if (datos.getTipo() < 1 || datos.getTipo() > 5)
            return false;

        // VALIDACION DE PUERTAS: cada destino debe ser -1 o un ID valido.
        int puertas[4] = {
            datos.getSalaNorte(), datos.getSalaSur(),
            datos.getSalaEste(), datos.getSalaOeste()
        };

        for (int p = 0; p < 4; p++) {
            if (puertas[p] != -1 && (puertas[p] < 1 || puertas[p] > 10))
                return false;
        }

        vistos[datos.getIdSala() - 1] = true;
        // CREACION DE SALA: usa el registro y lo ubica segun su ID menos uno.
        nuevasSalas[datos.getIdSala() - 1] = Sala(datos);
    }

    for (int i = 0; i < 10; i++) {
        if (!vistos[i])
            return false;
    }

    for (int i = 0; i < 10; i++)
        // Copia las salas validadas al arreglo definitivo del mapa.
        m_salas[i] = nuevasSalas[i];

    m_salaActual = 1;
    m_cargado = true;
    return true;
}

// ESTADO DE CARGA: informa si se completo la construccion del mapa.
bool Mapa::estaCargado() const {
    return m_cargado;
}

// SALA ACTUAL: devuelve una referencia al objeto real del arreglo.
Sala& Mapa::getSalaActual() {
    return m_salas[m_salaActual - 1];
}

// BUSQUEDA POR ID: devuelve un puntero a la sala o nullptr si no es valida.
Sala* Mapa::getSala(int idSala) {
    if (!m_cargado || idSala < 1 || idSala > 10)
        return nullptr;

    return &m_salas[idSala - 1];
}

// ID ACTUAL: devuelve el numero de sala para guardado, HUD y victoria.
int Mapa::getNumeroSalaActual() const {
    return m_salaActual;
}

// RESTAURACION: establece el ID de sala guardado si esta dentro del rango.
void Mapa::setSalaActual(int idSala) {
    if (idSala >= 1 && idSala <= 10)
        m_salaActual = idSala;
}

// TRANSICION: valida direccion, puertas abiertas, vecino en la matriz y conexion del registro.
bool Mapa::cambiarSala(int direccion) {
    if (!m_cargado || direccion < 0 || direccion > 3)
        return false;

    Sala& actual = getSalaActual();
    if (!actual.puertasAbiertas())
        return false;

    int fila = 0;
    int columna = 0;
    if (!buscarPosicion(m_salaActual, fila, columna))
        return false;

    // Buscamos la casilla vecina segun la direccion elegida.
    if (direccion == 0) fila--;          // Norte
    else if (direccion == 1) fila++;     // Sur
    else if (direccion == 2) columna++;  // Este
    else columna--;                      // Oeste

    int destino = getIdEnPosicion(fila, columna);
    if (destino == 0)
        return false;

    // La puerta tambien debe existir en los datos de esa sala.
    // Al crear Salas.dat, las conexiones deben coincidir con esta matriz.
    if (actual.getPuerta(direccion) != destino)
        return false;

    m_salaActual = destino;
    return true;
}

// Marca una sala por ID mediante un puntero al objeto real.
void Mapa::marcarCompletada(int idSala) {
    Sala* sala = getSala(idSala);
    if (sala != nullptr)
        sala->marcarCompletada();
}
