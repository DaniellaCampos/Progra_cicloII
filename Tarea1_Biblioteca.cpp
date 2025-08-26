#include <iostream>
#include <string>
#include <vector>

//Clase LIBRO
class Libro {
public:
    std::string titulo;
    std::string autor;
    int anioPublicacion;
    bool estaDisponible; 

    Libro() : anioPublicacion(0), estaDisponible(true) {}

    void mostrarDetallesCompletos() {
        std::cout << "Titulo: " << titulo << std::endl;
        std::cout << "Autor: " << autor << std::endl;
        std::cout << "Anio: " << anioPublicacion << std::endl;
        std::cout << "Estado: " << (estaDisponible ? "Disponible" : "Prestado") << std::endl;
        std::cout << "-----------------------------" << std::endl;
    }
};


//CLASE BIBLIOTECA
class Biblioteca {
private:
    std::vector<Libro> coleccion;

public:
    void agregarLibro(const Libro& nuevoLibro) {
        coleccion.push_back(nuevoLibro);
    }

    void mostrarInventario() {
        for (Libro& libro : coleccion) {
            libro.mostrarDetallesCompletos();
        }
    }

    Libro* buscarLibro(const std::string& tituloBuscado) {
        for (Libro& libro : coleccion) {
            if (libro.titulo == tituloBuscado) {
                return &libro;
            }
        }
        return nullptr;
    }

    void prestarLibro(const std::string& tituloPrestamo) {
        Libro* libro = buscarLibro(tituloPrestamo);
        if (libro != nullptr && libro->estaDisponible) {
            libro->estaDisponible = false;
            std::cout << "Prestado con exito: " << tituloPrestamo << std::endl;
        } else {
            std::cout << "No se pudo prestar (no existe o ya esta prestado)." << std::endl;
        }
    }

    void devolverLibro(const std::string& tituloDevolucion) {
        Libro* libro = buscarLibro(tituloDevolucion);
        if (libro != nullptr && !libro->estaDisponible) {
            libro->estaDisponible = true;
            std::cout << "Devuelto con exito: " << tituloDevolucion << std::endl;
        } else {
            std::cout << "No se pudo devolver (no existe o ya estaba disponible)." << std::endl;
        }
    }
};
int main() {
    Biblioteca miBiblioteca;
    int opcion = 0;

    // Libros Agregados
    Libro libro1;
    libro1.titulo = "El Hobbit";
    libro1.autor = "J.R.R. Tolkien";
    libro1.anioPublicacion = 1937;
    miBiblioteca.agregarLibro(libro1);

    Libro libro2;
    libro2.titulo = "Cien Anos de Soledad";
    libro2.autor = "Gabriel Garcia Marquez";
    libro2.anioPublicacion = 1967;
    miBiblioteca.agregarLibro(libro2);

    Libro libro3;
    libro3.titulo = "Orgullo y Prejuicio";
    libro3.autor = "Jane Austen";
    libro3.anioPublicacion = 1813;
    miBiblioteca.agregarLibro(libro3);

    while (opcion != 5) {
        std::cout << "\n--- BIBLIOTECA DIGITAL ---" << std::endl;
        std::cout << "1. Anadir libro" << std::endl;
        std::cout << "2. Mostrar inventario" << std::endl;
        std::cout << "3. Prestar libro" << std::endl;
        std::cout << "4. Devolver libro" << std::endl;
        std::cout << "5. Salir" << std::endl;
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;
        std::cin.ignore();

        if (opcion == 1) {
            Libro nuevo;
            std::cout << "Titulo: ";
            std::getline(std::cin, nuevo.titulo);
            std::cout << "Autor: ";
            std::getline(std::cin, nuevo.autor);
            std::cout << "Anio: ";
            std::cin >> nuevo.anioPublicacion;
            nuevo.estaDisponible = true;
            std::cin.ignore();
            miBiblioteca.agregarLibro(nuevo);
        }
        else if (opcion == 2) {
            miBiblioteca.mostrarInventario();
        }
        else if (opcion == 3) {
            std::string titulo;
            std::cout << "Titulo a prestar: ";
            std::getline(std::cin, titulo);
            miBiblioteca.prestarLibro(titulo);
        }
        else if (opcion == 4) {
            std::string titulo;
            std::cout << "Titulo a devolver: ";
            std::getline(std::cin, titulo);
            miBiblioteca.devolverLibro(titulo);
        }
        else if (opcion == 5) {
            std::cout << "Saliendo..." << std::endl;
        }
    }

    return 0;
}
