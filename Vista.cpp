//
// Created by er3ck on 10-12-2025.
//

#include "Vista.h"
#include <iostream>
#include <limits>

Vista::Vista() {
    sistema = new Sistema();
}

Vista::~Vista() {
    delete sistema;
}

void Vista::mostrarMenu() {
    std::cout << "\n=======================================\n";
    std::cout << "==  SISTEMA DE CENSURA DE IMAGENES      ==\n";
    std::cout << "==========================================\n";
    std::cout << "1. Cargar imagen\n";
    std::cout << "2. Censurar region de imagen\n";
    std::cout << "3. Guardar imagen censurada\n";
    std::cout << "4. Salir\n";
    std::cout << "==========================================\n";
    std::cout << "Selecciona una opcion: ";
}


void Vista::mostrarError(const std::string& error) {
    std::cout << "ERROR: " << error << std::endl;
}

void Vista::pausar() {
    std::cout << "\nPresiona Enter para continuar...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void Vista::opcionCargarImagen() {
    std::string ruta;
    std::cout << "\n--- CARGAR IMAGEN ---\n";
    //ejemplo (C:\Users\usuario\Desktop\test\imagen.jpg:)
    std::cout << "Ingresa la ruta de la imagen (PNG o JPG)";
    std::cin >> ruta;

    if (sistema->cargarImagen(ruta)) {
        std::cout<<("Imagen cargada exitosamente.");
        std::cout << "Dimensiones: " << sistema->obtenerAnchoImagen()
                  << " x " << sistema->obtenerAltoImagen() << " pixeles\n";
    } else {
        mostrarError(sistema->obtenerUltimoError());
    }
    pausar();
}

void Vista::opcionCensurarImagen() {
    if (!sistema->hayImagenCargada()) {
        mostrarError("Primero debes cargar una imagen.");
        pausar();
        return;
    }

    std::cout << "\n--- CENSURAR IMAGEN ---\n";
    std::cout << "Dimensiones de la imagen: " << sistema->obtenerAnchoImagen()
              << " x " << sistema->obtenerAltoImagen() << " píxeles\n\n";

    int x, y, ancho, alto, numSubregiones;

    std::cout << "Coordenada X inicial: ";
    std::cin >> x;
    std::cout << "Coordenada Y inicial: ";
    std::cin >> y;
    std::cout << "Ancho del rectangulo: ";
    std::cin >> ancho;
    std::cout << "Alto del rectangulo: ";
    std::cin >> alto;
    std::cout << "Numero de subregiones (2 o 4): ";
    std::cin >> numSubregiones;

    if (sistema->configurarCensura(x, y, ancho, alto, numSubregiones)) {
        std::cout<<("Configuracion de censura exitosa.");
        std::cout << "Procesando con " << numSubregiones << " hilos...\n";

        if (sistema->ejecutarCensura()) {
            std::cout<<("Censura aplicada exitosamente");
        } else {
            mostrarError(sistema->obtenerUltimoError());
        }
    } else {
        mostrarError(sistema->obtenerUltimoError());
    }
    pausar();
}

void Vista::opcionGuardarImagen() {
    if (!sistema->hayImagenCargada()) {
        mostrarError("No hay imagen para guardar.");
        pausar();
        return;
    }

    std::string ruta;
    std::cout << "\n--- GUARDAR IMAGEN ---\n";
    //ejemplo (C:\Users\usuario\Desktop\imagen.jpg:)
    std::cout << "Ingresa la ruta de salida (ej: imagen_censurada.png): ";
    std::cin >> ruta;

    if (sistema->guardarImagenCensurada(ruta)) {
        std::cout<<("Imagen guardada exitosamente en: " + ruta);
    } else {
        mostrarError(sistema->obtenerUltimoError());
    }
    pausar();
}

void Vista::ejecutar() {
    int opcion;

    do {
        mostrarMenu();
        std::cin >> opcion;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            mostrarError("Opcion invalida. Ingresa un numero.");
            pausar();
            continue;
        }

        switch (opcion) {
            case 1:
                opcionCargarImagen();
                break;
            case 2:
                opcionCensurarImagen();
                break;
            case 3:
                opcionGuardarImagen();
                break;
            case 4:
                std::cout<<("Saliendo del sistema...");
                break;
            default:
                mostrarError("Opcion no valida. Intenta nuevamente.");
                pausar();
                break;
        }

    } while (opcion != 4);
}