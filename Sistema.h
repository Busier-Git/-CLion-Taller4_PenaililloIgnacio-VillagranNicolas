//
// Created by er3ck on 10-12-2025.
//

#ifndef UNTITLED12_SISTEMA_H
#define UNTITLED12_SISTEMA_H

#include "Imagen.h"
#include "Subregion.h"
#include <vector>
#include <thread>
#include <string>

/**
 * @brief Clase backend que coordina el sistema de censura
 * NO contiene ningún std::cout
 */
class Sistema {
private:
    Imagen* imagenActual;
    std::vector<Subregion*> subregiones;
    std::vector<std::thread> hilos;

    // Estado del sistema
    bool imagenCargadaFlag;
    std::string ultimoError;

public:
    Sistema();
    ~Sistema();

    bool cargarImagen(const std::string& ruta);
    bool configurarCensura(int x, int y, int ancho, int alto, int numSubregiones);
    bool ejecutarCensura();
    bool guardarImagenCensurada(const std::string& ruta);

    bool hayImagenCargada() const;
    std::string obtenerUltimoError() const;
    int obtenerAnchoImagen() const;
    int obtenerAltoImagen() const;

    void limpiarSubregiones();
    void liberar();
};


#endif //UNTITLED12_SISTEMA_H