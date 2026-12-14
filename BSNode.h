#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
class BSNode {
    /* ATRIBUTOS */
    public:
        T elem; // El elemento de tipo T almacenado en el nodo.
        BSNode<T>* left; // Puntero al nodo sucesor izquierdo.
        BSNode<T>* right; // Puntero al nodo sucesor derecho.

    /* MÉTODOS */
    public:
        /* CONSTRUCTORES */
        BSNode(T elem) : elem(elem), left(), right() {}

        /* SOBRECARGA DE OPERADORES */
        template <typename U>
        friend std::ostream& operator <<(std::ostream& out, BSNode<U> &n);
};

/* IMPLEMENTACIÓN SOBRECARGA DE OPERADORES */
template <typename V>
std::ostream& operator <<(std::ostream& out, BSNode<V> &n) { out << n.elem << std::endl; return out; }

#endif
