#include "Juego.h"
#include "Generadordatos.h"

// PUNTO DE ENTRADA: primero prepara los datos y luego ejecuta el juego.
int main()
{
    // Crea los .dat de datos fijos (Partida.dat no se toca)
    generarDatosIniciales();

    // Instanciamos Juego: se construyen sus atributos, incluido el vector de proyectiles vacio.
    Juego juego;
    return juego.ejecutar();
}
