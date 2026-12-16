#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <iostream>
#include "../../P2/PRA_2627_P2/Dict.h"
#include "BSTree.h"
#include "../../P2/PRA_2627_P2/TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    /* ATRIBUTOS */
    private:
        BSTree<TableEntry<V>>* tree; // ABB con elementos de tipo TableEntry<V> para gestionar los elementos de un diccionario.

    /* MÉTODOS */
    public:
        /* MÉTODOS HEREDADOS */
        int entries() override { return tree->size(); }
        V search(std::string key) override {
            try {
                return tree->search(TableEntry<V>(key)).value;
            }
            catch (const std::runtime_error &e) {
                throw;
            }
        }
        V remove(std::string key) override {
            try {
                V value = search(key);
                tree->remove(TableEntry<V>(key));
                return value;
            }
            catch (const std::runtime_error &e) {
                throw;
            }
        }
        void insert(std::string key, V value) override {
            try {
                tree->insert(TableEntry<V>(key, value));
            }
            catch (const std::runtime_error &e) {
                throw;
            }
        }
        /* CONSTRUCTORES */
        BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}

        /* DESTRUCTORES */
        ~BSTreeDict() { delete tree; }

        /* SOBRECARGA DE OPERADORES */
        V operator [](std::string key) { return search(key); } // Lanzadera método heredado search
        template <typename U>
        friend std::ostream& operator <<(std::ostream &out, const BSTreeDict<U> &t);
};
/* IMPLEMENTACIÓN SOBRECARGA DE OPERADORES */
template <typename V>
std::ostream& operator <<(std::ostream &out, const BSTreeDict<V> &t) {
    out << *t.tree << std::endl;
    return out;
}

#endif
