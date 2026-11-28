#pragma once
#include "Registros.h"

// Lee y graba el unico registro de Partida.dat
class ArchivoPartida {
public:
    // Consultas sobre existencia y estado del unico guardado.
    bool existe() const;
    // true si hay una partida guardada que no termino (habilita Continuar)
    bool hayPartidaActiva() const;
    // Lectura del registro completo de progreso.
    RegistroPartida leer() const;
    // Sobrescribe el guardado anterior
    bool guardar(const RegistroPartida& partida) const;
};
