//
// Created by er3ck on 10-12-2025.
//

#include "Sistema.h"
#include <mutex>

std::mutex mutex_imagen; // Mutex para acceso seguro a la imagen

Sistema::Sistema() : imagenActual(nullptr), imagenCargadaFlag(false) {
    imagenActual = new Imagen();
}

Sistema::~Sistema() {
    liberar();
}

bool Sistema::cargarImagen(const std::string& ruta) {
    limpiarSubregiones();

    bool exito = imagenActual->cargarImagen(ruta);
    if (exito) {
        imagenCargadaFlag = true;
        ultimoError = "";
    } else {
        imagenCargadaFlag = false;
        ultimoError = "Error al cargar la imagen. Verifica la ruta y el formato.";
    }
    return exito;
}

bool Sistema::configurarCensura(int x, int y, int ancho, int alto, int numSubregiones) {
    if (!imagenCargadaFlag) {
        ultimoError = "No hay imagen cargada.";
        return false;
    }

    // Validar coordenadas
    if (x < 0 || y < 0 || ancho <= 0 || alto <= 0) {
        ultimoError = "Coordenadas inválidas.";
        return false;
    }

    if (x + ancho > imagenActual->obtenerAncho() || y + alto > imagenActual->obtenerAlto()) {
        ultimoError = "La región excede los límites de la imagen.";
        return false;
    }

    // Limpiar subregiones anteriores
    limpiarSubregiones();

    // Crear subregiones segun el numero especificado
    if (numSubregiones == 2) {
        // Dividir horizontalmente
        int mitadAncho = ancho / 2;
        subregiones.push_back(new Subregion(x, y, mitadAncho, alto)); // Pixelado
    } else if (numSubregiones == 4) {
        // Dividir en 4 cuadrantes
        int mitadAncho = ancho / 2;
        int mitadAlto = alto / 2;
        subregiones.push_back(new Subregion(x, y, mitadAncho, mitadAlto)); // Superior izq - Pixelado
        subregiones.push_back(new Subregion(x + mitadAncho, y + mitadAlto, ancho - mitadAncho, alto - mitadAlto)); // Inferior der - Pixelado
    } else {
        ultimoError = "Número de subregiones no válido (debe ser 2 o 4).";
        return false;
    }

    ultimoError = "";
    return true;
}

bool Sistema::ejecutarCensura() {
    if (subregiones.empty()) {
        ultimoError = "No hay subregiones configuradas.";
        return false;
    }

    // Crear hilos para cada subregion
    for (Subregion* subregion : subregiones) {
        hilos.push_back(std::thread([subregion, this]() {
            std::lock_guard<std::mutex> lock(mutex_imagen);
            subregion->procesarCensura(imagenActual);
        }));
    }

    // Esperar a que todos los hilos terminen
    for (std::thread& hilo : hilos) {
        if (hilo.joinable()) {
            hilo.join();
        }
    }

    hilos.clear();
    ultimoError = "";
    return true;
}

bool Sistema::guardarImagenCensurada(const std::string& ruta) {
    if (!imagenCargadaFlag) {
        ultimoError = "No hay imagen para guardar.";
        return false;
    }

    bool exito = imagenActual->guardarImagen(ruta);
    if (!exito) {
        ultimoError = "Error al guardar la imagen. Verifica la ruta y permisos.";
    }
    return exito;
}

bool Sistema::hayImagenCargada() const {
    return imagenCargadaFlag;
}

std::string Sistema::obtenerUltimoError() const {
    return ultimoError;
}

int Sistema::obtenerAnchoImagen() const {
    if (imagenCargadaFlag) {
        return imagenActual->obtenerAncho();
    }
    return 0;
}

int Sistema::obtenerAltoImagen() const {
    if (imagenCargadaFlag) {
        return imagenActual->obtenerAlto();
    }
    return 0;
}

void Sistema::limpiarSubregiones() {
    for (Subregion* sub : subregiones) {
        delete sub;
    }
    subregiones.clear();
    hilos.clear();
}

void Sistema::liberar() {
    limpiarSubregiones();
    if (imagenActual != nullptr) {
        delete imagenActual;
        imagenActual = nullptr;
    }
    imagenCargadaFlag = false;
}