#include "Drawing.h"

// Instanciamos ListArray<Shape*> a través del puntero de la interfaz List<Shape*>.
Drawing::Drawing() {
    shapes = new ListArray<Shape*>();
}

// Liberamos la lista dinámica (no liberamos los Shape* salvo que la práctica lo indique).
Drawing::~Drawing() {
    delete shapes;
}

// Inserta al frente del dibujo (posición 0).
void Drawing::add_front(Shape* shape) {
    shapes->insert(0, shape);
}

// Inserta al fondo del dibujo (última posición).
void Drawing::add_back(Shape* shape) {
    shapes->insert(shapes->size(), shape);
}

// Imprime todas las figuras aprovechando el método polimórfico print() de Shape.
void Drawing::print_all() {
    std::cout << "Drawing contents:" << std::endl;
    for (int i = 0; i < shapes->size(); ++i) {
        shapes->get(i)->print();
        std::cout << std::endl;
    }
}

// Suma el área de todos los círculos usando dynamic_cast.
double Drawing::get_area_all_circles() {
    double total_area = 0.0;
    for (int i = 0; i < shapes->size(); ++i) {
        Circle* c = dynamic_cast<Circle*>(shapes->get(i));
        if (c != nullptr) {
            total_area += c->area();
        }
    }
    return total_area;
}

// Mueve todos los cuadrados usando dynamic_cast.
void Drawing::move_squares(double incX, double incY) {
    for (int i = 0; i < shapes->size(); ++i) {
        Square* sq = dynamic_cast<Square*>(shapes->get(i));
        if (sq != nullptr) {
            sq->translate(incX, incY);
        }
    }
}
