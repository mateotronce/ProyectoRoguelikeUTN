#pragma once
#include <cstdio>
#include <string>

// Archivo<RegistroEnemigo> arch("data/Enemigos.dat");

//   arch.guardar(reg);
//   RegistroEnemigo e = arch.leer(0);
// buscar requiere un puntero a un miembro int accesible; los registros actuales tienen campos privados.



// TEMPLATE: T representa el tipo de registro que usa cada instancia de Archivo.
template <class T>
class Archivo
{
private:
    // Ruta del archivo binario que administra este objeto.
    std::string _ruta;

public:
    // CONSTRUCTOR: guarda la ruta recibida.
    Archivo(std::string ruta)
    {
        _ruta = ruta;
    }

    // CANTIDAD DE REGISTROS: obtiene los bytes del archivo y divide por sizeof(T).
    int getCantidadRegistros()
    {
        FILE *p = fopen(_ruta.c_str(), "rb");

        if (p == NULL)
        {
            return 0;
        }

        // fseek lleva el cursor al final; ftell obtiene la posicion en bytes.
        fseek(p, 0, SEEK_END);
        int bytes = ftell(p);
        fclose(p);

        return bytes / sizeof(T);
    }

    // ESCRITURA AL FINAL: modo ab agrega un registro sin borrar los existentes.
    bool guardar(T reg)                              // agrega al final
    {
        FILE *p = fopen(_ruta.c_str(), "ab");

        if (p == NULL)
        {
            return false;
        }

        bool pudoEscribir = fwrite(&reg, sizeof(T), 1, p);
        fclose(p);
        return pudoEscribir;
    }

    // SOBRESCRITURA: modo rb+ permite modificar un registro existente sin truncar el archivo.
    bool guardar(T reg, int posicionAReemplazar)     // sobrescribe una posicion
    {
        FILE *p = fopen(_ruta.c_str(), "rb+");

        if (p == NULL)
        {
            return false;
        }

        // Calcula el desplazamiento en bytes multiplicando el indice por el tamano del registro.
        fseek(p, posicionAReemplazar * sizeof(T), SEEK_SET);
        bool pudoEscribir = fwrite(&reg, sizeof(T), 1, p);
        fclose(p);
        return pudoEscribir;
    }

    // LECTURA: crea un registro auxiliar y recupera el registro de la posicion solicitada.
    T leer(int nroRegistro)
    {
        T aux;
        FILE *p = fopen(_ruta.c_str(), "rb");

        if (p == NULL)
        {
            return aux;
        }

        // Posiciona el cursor y copia los bytes del archivo al objeto auxiliar con fread.
        fseek(p, nroRegistro * sizeof(T), SEEK_SET);
        fread(&aux, sizeof(T), 1, p);
        fclose(p);
        return aux;
    }

    // devuelve la posicion del primer registro cuyo campo vale "valor", o -1.
    // "campo" es un puntero al campo del registro
    // BUSQUEDA GENERICA: recorre registros y compara un miembro int accesible mediante un puntero a miembro.
    int buscar(int T::*campo, int valor)
    {
        int cantidad = getCantidadRegistros();

        for (int i = 0; i < cantidad; i++)
        {
            T aux = leer(i);
            if (aux.*campo == valor)
            {
                return i;
            }
        }
        return -1;
    }

    // VACIADO: modo wb crea el archivo o elimina su contenido anterior.
    bool vaciar()
    {
        FILE *p = fopen(_ruta.c_str(), "wb");

        if (p == NULL)
        {
            return false;
        }

        fclose(p);
        return true;
    }
};
