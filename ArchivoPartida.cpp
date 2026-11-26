#include "ArchivoPartida.h"
#include "Archivo.h"

const char* const RutaPartida = "data/Partida.dat";

bool ArchivoPartida::existe() const
{
    Archivo<RegistroPartida> arch(RutaPartida);
    return arch.getCantidadRegistros() > 0;
}

bool ArchivoPartida::hayPartidaActiva() const
{
    return existe() && !leer().getFinalizada();
}

RegistroPartida ArchivoPartida::leer() const
{
    Archivo<RegistroPartida> arch(RutaPartida);
    return arch.leer(0);
}

bool ArchivoPartida::guardar(const RegistroPartida& partida) const
{
    // Se vacia el archivo para que siempre quede un solo registro
    Archivo<RegistroPartida> arch(RutaPartida);
    arch.vaciar();
    return arch.guardar(partida);
}
