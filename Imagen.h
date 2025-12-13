//
// Created by er3ck on 10-12-2025.
//

#ifndef IMAGEN_H
#define IMAGEN_H

#include <string>
#include <vector>

/**
 * @brief Clase que maneja la carga, manipulación y guardado de imágenes
 */
class Imagen {
private:
    unsigned char* datos;
    int ancho;
    int alto;
    int canales;
    bool cargada;

public:
    Imagen();

    // Métodos de carga y guardado
    bool cargarImagen(const std::string& ruta);
    bool guardarImagen(const std::string& ruta);

    // Getters
    int obtenerAncho() const;
    int obtenerAlto() const;
    int obtenerCanales() const;
    bool estaCargada() const;
    unsigned char* obtenerDatos();

    // Métodos de manipulación
    void aplicarPixelado(int x, int y, int ancho, int alto, int tamanoBloque);
    void aplicarDesenfoque(int x, int y, int ancho, int alto);
    void aplicarColorSolido(int x, int y, int ancho, int alto, unsigned char r, unsigned char g, unsigned char b);

    // Liberación de memoria
    ~Imagen() = default;
};



#endif //UNTITLED12_IMAGEN_H