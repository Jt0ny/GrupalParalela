cmake_minimum_required(VERSION 3.16)
project(MpiFractal)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========================
# Paquetes requeridos
# ========================
find_package(fmt CONFIG REQUIRED)
find_package(Stb REQUIRED)
find_package(Freetype REQUIRED)
find_package(SFML COMPONENTS Network Graphics Window Audio System CONFIG REQUIRED)

# ========================
# Ejecutable
# ========================
add_executable(grupal
    main.cpp
    filters_mpi.cpp
    filters_omp.cpp
    filters_vector.cpp
    filters_serial.cpp
)

# ========================
# Includes y links externos
# ========================
target_include_directories(grupal PRIVATE ${Stb_INCLUDE_DIR})

target_link_libraries(grupal PRIVATE 
    fmt::fmt
    Freetype::Freetype
    sfml-graphics sfml-window sfml-system sfml-audio
)

# ========================
# Soporte MPI (Intel oneAPI)
# ========================
set(MPI_ROOT "C:/Program Files (x86)/Intel/oneAPI/mpi/latest")
set(MPI_INCLUDE "${MPI_ROOT}/include")
set(MPI_LIB     "${MPI_ROOT}/lib")

# Incluye los headers de Intel MPI
include_directories(${MPI_INCLUDE})

# Añade directorio con las .lib para el linker
link_directories(${MPI_LIB})

# Define macro para compilar secciones MPI
target_compile_definitions(grupal PRIVATE MPI_ENABLED)

# Enlaza con la librería Intel MPI
target_link_libraries(grupal PRIVATE impi)
