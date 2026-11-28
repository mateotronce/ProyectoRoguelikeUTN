#include "Generadordatos.h"
#include "Archivo.h"
#include "Registros.h"

//  funciones auxiliares para no repetir los campos

// CREAR REGISTRO DE SALA: asigna ID, tipo, puertas y opcionalidad mediante setters.
RegistroSala crearSala(int id, int tipo, int norte, int sur, int este, int oeste, bool opcional)
{
    RegistroSala r;
    r.setIdSala(id);
    r.setTipo(tipo);
    r.setSalaNorte(norte);
    r.setSalaSur(sur);
    r.setSalaEste(este);
    r.setSalaOeste(oeste);
    r.setOpcional(opcional);
    return r;
}

// CREAR RELACION SALA-ENEMIGO: indica que tipo aparece y cuantas veces.
RegistroSalaEnemigo crearSalaEnemigo(int idSala, int idEnemigo, int cantidad)
{
    RegistroSalaEnemigo r;
    r.setIdSala(idSala);
    r.setIdEnemigo(idEnemigo);
    r.setCantidad(cantidad);
    return r;
}

// CREAR REGISTRO DE ENEMIGO: define sus estadisticas base.
RegistroEnemigo crearEnemigo(int id, const char* nombre, int tipo, int vida,
                                    int danio, int velocidad, int cadencia, int puntos)
{
    RegistroEnemigo r;
    r.setIdEnemigo(id);
    r.setNombre(nombre);
    r.setTipo(tipo);
    r.setVida(vida);
    r.setDanio(danio);
    r.setVelocidad(velocidad);
    r.setCadenciaDisparo(cadencia);
    r.setPuntos(puntos);
    return r;
}

// CREAR MODIFICADOR: define uno o dos cambios de atributos.
RegistroModificador crearModificador(int id, const char* nombre, bool maldicion,
                                            int atr1, int val1, int atr2, int val2)
{
    RegistroModificador r;
    r.setIdModificador(id);
    r.setNombre(nombre);
    r.setEsMaldicion(maldicion);
    r.setAtributo1(atr1);
    r.setValor1(val1);
    r.setAtributo2(atr2);
    r.setValor2(val2);
    return r;
}

// CREAR RECOMPENSA: vincula sala, mejora, multiplicador y maldicion por ID.
RegistroRecompensa crearRecompensa(int id, int idSala, const char* nombre,
                                          int idMejora, int mult, int idMaldicion)
{
    RegistroRecompensa r;
    r.setIdRecompensa(id);
    r.setIdSala(idSala);
    r.setNombre(nombre);
    r.setIdMejora(idMejora);
    r.setMultiplicador(mult);
    r.setIdMaldicion(idMaldicion);
    return r;
}

//  datos

// GENERACION DE ARCHIVOS: recrea las cinco tablas fijas al iniciar el programa.
bool generarDatosIniciales()
{
    //  Salas.dat
    // tipo: 1 inicio, 2 combate, 3 tesoro, 4 altar maldito, 5 final

    // MAPA: conexiones de las diez salas; -1 indica ausencia de puerta.
    Archivo<RegistroSala> archSalas("data/Salas.dat");
    if (!archSalas.vaciar())
        return false;
    //                               id tipo N   S   E   O  opcional
    archSalas.guardar(crearSala( 1, 1, -1, -1,  2, -1, false));
    archSalas.guardar(crearSala( 2, 2,  3, -1,  5,  1, false));
    archSalas.guardar(crearSala( 3, 2,  4,  2, -1, -1, true));
    archSalas.guardar(crearSala( 4, 4, -1,  3, -1, -1, true));
    archSalas.guardar(crearSala( 5, 2, -1,  6,  7,  2, false));
    archSalas.guardar(crearSala( 6, 3,  5, -1, -1, -1, true));
    archSalas.guardar(crearSala( 7, 2,  8, -1,  9,  5, false));
    archSalas.guardar(crearSala( 8, 4, -1,  7, -1, -1, true));
    archSalas.guardar(crearSala( 9, 2, -1, -1, 10,  7, false));
    archSalas.guardar(crearSala(10, 5, -1, -1, -1,  9, false));

    //  Enemigos.dat
    // ESTADISTICAS BASE: vida, dano, velocidad, cadencia y puntos de cada tipo.
    Archivo<RegistroEnemigo> archEnemigos("data/Enemigos.dat");
    if (!archEnemigos.vaciar())
        return false;
    //                                     id nombre    tipo vida danio vel cadencia puntos
    archEnemigos.guardar(crearEnemigo(1, "Acolito",   1, 4, 1, 2,    0, 10));
    archEnemigos.guardar(crearEnemigo(2, "Hechicero", 2, 2, 1, 1, 2000, 15));
    archEnemigos.guardar(crearEnemigo(3, "Guardian",  3, 8, 2, 1,    0, 25));

    //  SalaEnemigos.dat  (1 Acolito, 2 Hechicero, 3 Guardian)
    // ENEMIGOS POR SALA: cantidad de cada tipo, identificados por sus IDs.
    Archivo<RegistroSalaEnemigo> archSE("data/SalaEnemigos.dat");
    if (!archSE.vaciar())
        return false;
    //                                  sala enemigo cantidad
    archSE.guardar(crearSalaEnemigo( 2, 1, 3));
    archSE.guardar(crearSalaEnemigo( 3, 1, 2));
    archSE.guardar(crearSalaEnemigo( 3, 2, 1));
    archSE.guardar(crearSalaEnemigo( 5, 1, 2));
    archSE.guardar(crearSalaEnemigo( 5, 2, 2));
    archSE.guardar(crearSalaEnemigo( 7, 3, 1));
    archSE.guardar(crearSalaEnemigo( 7, 1, 2));
    archSE.guardar(crearSalaEnemigo( 9, 3, 1));
    archSE.guardar(crearSalaEnemigo( 9, 2, 2));
    archSE.guardar(crearSalaEnemigo( 9, 1, 1));
    archSE.guardar(crearSalaEnemigo(10, 3, 2));
    archSE.guardar(crearSalaEnemigo(10, 1, 2));
    archSE.guardar(crearSalaEnemigo(10, 2, 1));

    //  Modificadores.dat
    // atributos: 1 vida max, 2 danio, 3 velocidad, 4 proyectiles, 5 alcance,
    //            6 cadencia, 7 vida oculta, 8 vida actual, 9 vel. proyectil
    // "valor" es el cambio que se SUMA al atributo (negativo = resta)
    // CATALOGO DE MEJORAS Y MALDICIONES: cambios positivos o negativos de atributos.
    Archivo<RegistroModificador> archMod("data/Modificadores.dat");
    if (!archMod.vaciar())
        return false;
    //                                    id  nombre                     maldicion atr1 val1 atr2 val2
    archMod.guardar(crearModificador( 1, "Mejora de vida",           false, 1,   1, 8,  1));
    archMod.guardar(crearModificador( 2, "Mejora de danio",          false, 2,   1, 0,  0));
    archMod.guardar(crearModificador( 3, "Mejora de velocidad",      false, 3,   1, 0,  0));
    archMod.guardar(crearModificador( 4, "Mejora de proyectiles",    false, 4,   1, 0,  0));
    archMod.guardar(crearModificador( 5, "Mejora de alcance",        false, 5,   2, 9,  2));
    archMod.guardar(crearModificador( 6, "Maldicion de lentitud",    true,  3,  -1, 0,  0));
    archMod.guardar(crearModificador( 7, "Maldicion de vida",        true,  1,  -1, 0,  0));
    archMod.guardar(crearModificador( 8, "Maldicion de cadencia",    true,  6, 200, 0,  0));
    archMod.guardar(crearModificador( 9, "Maldicion de vida oculta", true,  7,   1, 0,  0));
    archMod.guardar(crearModificador(10, "Maldicion de debilidad",   true,  2,  -1, 0,  0));

    //  Recompensas.dat
    // RECOMPENSAS Y RELIQUIAS: sala, mejora, multiplicador y posible maldicion.
    Archivo<RegistroRecompensa> archRec("data/Recompensas.dat");
    if (!archRec.vaciar())
        return false;
    //                                    id sala nombre               mejora mult maldicion
    archRec.guardar(crearRecompensa( 1, 2, "Mejora de danio",        2, 1, -1));
    archRec.guardar(crearRecompensa( 2, 3, "Mejora de alcance",      5, 1, -1));
    archRec.guardar(crearRecompensa( 3, 4, "Rosario de hueso",       4, 2,  6));
    archRec.guardar(crearRecompensa( 4, 4, "Ojo de vidrio",          5, 2,  9));
    archRec.guardar(crearRecompensa( 5, 5, "Mejora de velocidad",    3, 1, -1));
    archRec.guardar(crearRecompensa( 6, 6, "Mejora de vida",         1, 1, -1));
    archRec.guardar(crearRecompensa( 7, 7, "Mejora de vida",         1, 1, -1));
    archRec.guardar(crearRecompensa( 8, 8, "Espada de la secta",     2, 2,  7));
    archRec.guardar(crearRecompensa( 9, 8, "Caliz agrietado",        1, 2,  8));
    archRec.guardar(crearRecompensa(10, 8, "Botas del penitente",    3, 2, 10));
    archRec.guardar(crearRecompensa(11, 9, "Mejora de proyectiles",  4, 1, -1));

    return true;
}
