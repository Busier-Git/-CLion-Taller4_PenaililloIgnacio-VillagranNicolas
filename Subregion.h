//
// Created by er3ck on 10-12-2025.
//

#ifndef UNTITLED12_SUBREGION_H
#define UNTITLED12_SUBREGION_H

#include "Imagen.h"

/**
 * @brief Representa una subregión a censurar
 */
class Subregion {
private:
    int x;
    int y;
    int ancho;
    int alto;

public:
    Subregion(int x, int y, int ancho, int alto);

    void procesarCensura(Imagen* imagen);

    // Getters
    int obtenerX() const;
    int obtenerY() const;
    int obtenerAncho() const;
    int obtenerAlto() const;
    int obtenerTipo() const;
};
#endif //UNTITLED12_SUBREGION_H