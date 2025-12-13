//
// Created by er3ck on 10-12-2025.
//

#include "Imagen.h"
#include <algorithm>

#include "stb_image.h"
#include "stb_image_write.h"

Imagen::Imagen() : datos(nullptr), ancho(0), alto(0), canales(0), cargada(false) {}

bool Imagen::cargarImagen(const std::string& ruta) {
    datos = stbi_load(ruta.c_str(), &ancho, &alto, &canales, 0);
    if (datos != nullptr) {
        cargada = true;
        return true;
    }
    return false;
}

bool Imagen::guardarImagen(const std::string& ruta) {
    if (!cargada) return false;

    // Detectar formato por extensión
    size_t punto = ruta.find_last_of('.');
    if (punto == std::string::npos) return false;

    std::string extension = ruta.substr(punto + 1);

    if (extension == "png" || extension == "PNG") {
        return stbi_write_png(ruta.c_str(), ancho, alto, canales, datos, ancho * canales) != 0;
    } else if (extension == "jpg" || extension == "jpeg" || extension == "JPG" || extension == "JPEG") {
        return stbi_write_jpg(ruta.c_str(), ancho, alto, canales, datos, 90) != 0;
    }

    return false;
}

int Imagen::obtenerAncho() const { return ancho; }
int Imagen::obtenerAlto() const { return alto; }
int Imagen::obtenerCanales() const { return canales; }
bool Imagen::estaCargada() const { return cargada; }
unsigned char* Imagen::obtenerDatos() { return datos; }

void Imagen::aplicarPixelado(int x, int y, int anchoRect, int altoRect, int tamanoBloque) {
    if (!cargada) return;

    // Limitar coordenadas dentro de la imagen
    int x_fin = std::min(x + anchoRect, ancho);
    int y_fin = std::min(y + altoRect, alto);

    // Procesar bloques
    for (int by = y; by < y_fin; by += tamanoBloque) {
        for (int bx = x; bx < x_fin; bx += tamanoBloque) {
            // Calcular promedio de color del bloque
            int r_sum = 0, g_sum = 0, b_sum = 0, count = 0;

            int bloque_x_fin = std::min(bx + tamanoBloque, x_fin);
            int bloque_y_fin = std::min(by + tamanoBloque, y_fin);

            // Calcular promedio
            for (int py = by; py < bloque_y_fin; py++) {
                for (int px = bx; px < bloque_x_fin; px++) {
                    int index = (py * ancho + px) * canales;
                    r_sum += datos[index];
                    g_sum += datos[index + 1];
                    b_sum += datos[index + 2];
                    count++;
                }
            }

            unsigned char r_prom = r_sum / count;
            unsigned char g_prom = g_sum / count;
            unsigned char b_prom = b_sum / count;

            // Aplicar color promedio a todo el bloque
            for (int py = by; py < bloque_y_fin; py++) {
                for (int px = bx; px < bloque_x_fin; px++) {
                    int index = (py * ancho + px) * canales;
                    datos[index] = r_prom;
                    datos[index + 1] = g_prom;
                    datos[index + 2] = b_prom;
                }
            }
        }
    }
}

void Imagen::aplicarDesenfoque(int x, int y, int anchoRect, int altoRect) {
    if (!cargada) return;

    int x_fin = std::min(x + anchoRect, ancho);
    int y_fin = std::min(y + altoRect, alto);

    // Crear copia temporal de la región
    std::vector<unsigned char> temp((x_fin - x) * (y_fin - y) * canales);

    for (int py = y; py < y_fin; py++) {
        for (int px = x; px < x_fin; px++) {
            int index = (py * ancho + px) * canales;
            int temp_index = ((py - y) * (x_fin - x) + (px - x)) * canales;

            for (int c = 0; c < canales; c++) {
                temp[temp_index + c] = datos[index + c];
            }
        }
    }

    // Aplicar blur simple (promedio 3x3)
    for (int py = y; py < y_fin; py++) {
        for (int px = x; px < x_fin; px++) {
            int r_sum = 0, g_sum = 0, b_sum = 0, count = 0;

            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int nx = px + dx;
                    int ny = py + dy;

                    if (nx >= x && nx < x_fin && ny >= y && ny < y_fin) {
                        int temp_index = ((ny - y) * (x_fin - x) + (nx - x)) * canales;
                        r_sum += temp[temp_index];
                        g_sum += temp[temp_index + 1];
                        b_sum += temp[temp_index + 2];
                        count++;
                    }
                }
            }

            int index = (py * ancho + px) * canales;
            datos[index] = r_sum / count;
            datos[index + 1] = g_sum / count;
            datos[index + 2] = b_sum / count;
        }
    }
}

void Imagen::aplicarColorSolido(int x, int y, int anchoRect, int altoRect,
                                 unsigned char r, unsigned char g, unsigned char b) {
    if (!cargada) return;

    int x_fin = std::min(x + anchoRect, ancho);
    int y_fin = std::min(y + altoRect, alto);

    for (int py = y; py < y_fin; py++) {
        for (int px = x; px < x_fin; px++) {
            int index = (py * ancho + px) * canales;
            datos[index] = r;
            datos[index + 1] = g;
            datos[index + 2] = b;
        }
    }
}