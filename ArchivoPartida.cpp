#include "ArchivoPartida.h"
#include "Archivo.h"

// RUTA DEL GUARDADO: distinta de los cinco archivos de datos fijos.
const char* const RutaPartida = "data/Partida.dat";

// EXISTENCIA: comprueba si Partida.dat contiene al menos un registro.
bool ArchivoPartida::existe() const
{
    Archivo<RegistroPartida> arch(RutaPartida);
    return arch.getCantidadRegistros() > 0;
}

// CONTINUAR: exige un registro existente y no finalizado.
bool ArchivoPartida::hayPartidaActiva() const
{
    return existe() && !leer().getFinalizada();
}

// CARGA: lee el registro de indice 0, el unico guardado previsto.
RegistroPartida ArchivoPartida::leer() const
{
    Archivo<RegistroPartida> arch(RutaPartida);
    return arch.leer(0);
}

// GUARDADO UNICO: vacia el archivo y escribe el nuevo registro.
bool ArchivoPartida::guardar(const RegistroPartida& partida) const
{
    // Se vacia el archivo para que siempre quede un solo registro
    Archivo<RegistroPartida> arch(RutaPartida);
    arch.vaciar();
    return arch.guardar(partida);
}
