#include "Square.h"
#include <iostream>
#include <stdexcept>

// Verifica que el puntero no sea nulo y que las 4 aristas midan lo mismo.
bool Square::check(Point2D* vertices) {
    if (vertices == nullptr) {
        return false;
    }

    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);

    return (d01 == d12) && (d12 == d23) && (d23 == d30);
}

// Llama primero a Rectangle() para inicializar color y reservar `vs` (tamaño 4),
// y después coloca los 4 vértices del cuadrado por defecto.
Square::Square() : Rectangle() {
    vs[0] = Point2D(-1, 1);
    vs[1] = Point2D(1, 1);
    vs[2] = Point2D(1, -1);
    vs[3] = Point2D(-1, -1);
}

// Construye la base Rectangle y comprueba si también cumple la condición de cuadrado.
Square::Square(std::string color, Point2D* vertices) : Rectangle(color, vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Los vértices proporcionados no forman un cuadrado válido.");
    }
}

// Valida los nuevos vértices antes de sobrescribir `vs`.
void Square::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Los vértices proporcionados no forman un cuadrado válido.");
    }
    for (int i = 0; i < N_VERTICES; ++i) {
        vs[i] = vertices[i];
    }
}

// Reutiliza operator<< para no duplicar el formato de impresión.
void Square::print() {
    std::cout << *this;
}

// Imprime el cuadrado con el formato esperado por las pruebas.
std::ostream& operator<<(std::ostream &out, const Square &square) {
    out << "[Square: color = " << square.color;
    for (int i = 0; i < Square::N_VERTICES; ++i) {
        out << "; v" << i << " = " << square.vs[i];
    }
    out << "]";
    return out;
}
