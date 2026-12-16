#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
    private:
        Node<T>* first;
        int n;

    public:
        ListLinked() {
            n = 0;
            first = nullptr;
        }

        T operator[](int pos) {
            return get(pos);
        }

        friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list) {
            out << "List => [";
            Node<T>* current = list.first;
            if (list.n > 0) {
                out << std::endl;
                while (current != nullptr) {
                    out << "  " << current->data << std::endl;
                    current = current->next;
                }
            }
            out << "]";
            return out;
        }

        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición fuera del rango establecido.");
            }

            if (pos == 0) {
                prepend(e);
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                Node<T>* NewNode = new Node<T>(e, prev->next);
                prev->next = NewNode;
                n++;
            }
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            first = new Node<T>(e, first);
            n++;
        }

        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición fuera de rango.");
            }
            T valor;
            if (pos == 0) {
                Node<T>* aux = first;
                first = first->next;
                valor = aux->data;
                delete aux;
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                Node<T>* aux = prev->next;
                prev->next = aux->next;
                valor = aux->data;
                delete aux;
            }
            n--;
            return valor;
        }

        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición fuera de rango.");
            }
            Node<T>* aux = first;
            for (int i = 0; i < pos; i++) {
                aux = aux->next;
            }
            return aux->data;
        }

        int search(T e) override {
            Node<T>* aux = first;
            int pos = 0;
            while (aux != nullptr) {
                if (aux->data == e) {
                    return pos;
                }
                aux = aux->next;
                pos++;
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }

        ~ListLinked() {
            while (first != nullptr) {
                Node<T>* aux = first->next;
                delete first;
                first = aux;
            }
            n = 0;
        }
};

#endif

