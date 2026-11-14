#pragma once
#include "Registros.h"

// Lee y graba el unico registro de Partida.dat
class ArchivoPartida {
public:
    bool existe() const;
    // true si hay una partida guardada que no termino (habilita Continuar)
    bool hayPartidaActiva() const;
    RegistroPartida leer() const;
    // Sobrescribe el guardado anterior
    bool guardar(const RegistroPartida& partida) const;
};
