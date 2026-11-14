#include "Juego.h"
#include "Generadordatos.h"

int main()
{
    // Crea los .dat de datos fijos (Partida.dat no se toca)
    generarDatosIniciales();

    Juego juego;
    return juego.ejecutar();
}
