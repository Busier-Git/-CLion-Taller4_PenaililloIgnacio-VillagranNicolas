//
// Created by er3ck on 10-12-2025.
//

#ifndef UNTITLED12_VISTA_H
#define UNTITLED12_VISTA_H

#include "Sistema.h"
#include <string>

/**
 * @brief Clase frontend que maneja toda la interacción con el usuario
 * Esta clase SÍ puede usar std::cout
 */
class Vista {
private:
    Sistema* sistema;

    void mostrarMenu();
    void mostrarError(const std::string& error);
    void pausar();

    void opcionCargarImagen();
    void opcionCensurarImagen();
    void opcionGuardarImagen();

public:
    Vista();
    ~Vista();

    void ejecutar();
};


#endif //UNTITLED12_VISTA_H