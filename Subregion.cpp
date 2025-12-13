//
// Created by er3ck on 10-12-2025.
//

#include "Subregion.h"

Subregion::Subregion(int x, int y, int ancho, int alto)
    : x(x), y(y), ancho(ancho), alto(alto) {}

void Subregion::procesarCensura(Imagen* imagen) {
    imagen->aplicarPixelado(x, y, ancho, alto, 10);
}

int Subregion::obtenerX() const { return x; }
int Subregion::obtenerY() const { return y; }
int Subregion::obtenerAncho() const { return ancho; }
int Subregion::obtenerAlto() const { return alto; }