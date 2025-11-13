// main.cpp
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <cstring>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "filters_serial.h"
#include "filters_vector.h"
#include "filters_omp.h"
#include "filters_mpi.h"

void show_menu() {
    std::cout << "\n=== FILTROS DE IMAGEN ===\n";
    std::cout << "1. Laplaciano\n";
    std::cout << "2. Sobel Horizontal\n";
    std::cout << "3. Sobel Vertical\n";
    std::cout << "4. Blur Promedio\n";
    std::cout << "5. Blur Gaussiano\n";
    std::cout << "6. Realce Enfocar\n";
    std::cout << "7. Realce Relieve\n";
}

void show_mode() {
    std::cout << "\n=== MODOS DE PROCESAMIENTO ===\n";
    std::cout << "1. Serial\n";
    std::cout << "2. Vectorial (SIMD)\n";
    std::cout << "3. OpenMP\n";
    std::cout << "4. OpenMP + SIMD\n";
    std::cout << "5. MPI\n";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Uso: ./programa imagen.png\n";
        return 1;
    }

    int width, height, channels;
    unsigned char* image = stbi_load(argv[1], &width, &height, &channels, 4);
    if (!image) {
        std::cerr << "Error al cargar la imagen." << std::endl;
        return 1;
    }

    size_t image_size = width * height * 4;
    std::vector<unsigned char> output(image_size);

    show_menu();
    int filtro;
    std::cout << "Seleccione filtro: ";
    std::cin >> filtro;

    show_mode();
    int modo;
    std::cout << "Seleccione modo: ";
    std::cin >> modo;

    auto start = std::chrono::high_resolution_clock::now();

    switch (modo) {
        case 1:
            aplicar_filtro_serial(image, output.data(), width, height, filtro);
            break;
        case 2:
            aplicar_filtro_vector(image, output.data(), width, height, filtro);
            break;
        case 3:
            aplicar_filtro_omp(image, output.data(), width, height, filtro);
            break;
        case 4:
            aplicar_filtro_mpi(image, output.data(), width, height, filtro);
            break;
        default:
            std::cout << "Modo no valido\n";
            break;
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Tiempo de procesamiento: " << elapsed.count() << " segundos\n";

    stbi_write_png("salida.png", width, height, 4, output.data(), width * 4);
    stbi_image_free(image);

    return 0;
}
