#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
    /* ATRIBUTOS */
    private:
        int nelem;
        BSNode<T>* root;
    /* MÉTODOS */
    public:
        /* CONSTRUCTORES */
        BSTree() : nelem(), root() {}

        /* GETTERS */
        int size() { return nelem; }

        /* MÉTODOS LANZADERA */

            /* BUSQUEDA DE ELEMENTOS */
            T search(T e) const {
                BSNode<T>* node = search(root, e);
                return node.elem;
            }

            /* INSERCIÓN DE ELEMENTOS */
            void insert(T e) const { root = insert(root, e); }

            /* IMPRESIÓN ÁRBOL */
            template <typename U>
            friend std::ostream& operator <<(std::ostream& out, BSTree<U> &t);

            /* ELIMINACIÓN DE ELEMENTOS */
            void remove(T e) const { remove(root, e); }

            /* DESTRUCCIÓN ÁRBOL */
            ~BSTree() { delete_cascade(root); }

    private:
            /* MÉTODO BÚSQUEDA DE ELEMENTOS */
            BSNode<T>* search(BSNode<T>* n, T e) {
                if (n == nullptr)
                    throw std::runtime_error("¡No encontrado!");

                if (n->elem < n)
                    search(n->left, e);
                if (n->elem > n)
                    search(n->right, e);

                else
                    return n;
            }

            /* MÉTODO INSERCIÓN DE ELEMENTOS */
            BSNode<T>* insert(BSNode<T>* n, T e) {
                if (n == nullptr)
                    return new BSNode(e);
                if (n->elem == e)
                    throw std::runtime_error("¡El elemento ya existe!");
                if (n->elem < e)
                    return insert(n.left, e);
                if (n->elem > e)
                    return insert(n.right);
                return n;
            }
            /* MÉTODO IMPRESIÓN ÁRBOL */
            void print_inorder(std::ostream& out, BSNode<T>* n) {
                if (n != nullptr) {
                    print_inorder(out, n->left);
                    out << n->elem << " ";
                    print_inorder(out, n->right);
                }
            }

            /* MÉTODO ELIMINACIÓN DE ELEMENTOS */
            BSNode<T>* remove(BSNode<T>* n, T e) {

            }

            T max(BSNode<T>* n) const {
                if (n == nullptr)
                    throw std::runtime_error("¡Nodo vacío!");

                if (n->right == nullptr)
                    return n.elem;
                max(n->right);
            }

            BSNode<T>* remove_max(BSNode<T>* n) {
                // IMPLEMENTAR!
            }

            /* MÉTODO DESTRUCCIÓN DEL ÁRBOL */
            void delete_cascade(BSNode<T>* n) {
                if (n != nullptr) {
                    delete_cascade(n->left);
                    delete n;
                    delete_cascade(n->right);
                }
            }
};

/* IMPLEMENTACIÓN IMPRESIÓN ÁRBOL */
template <typename T>
std::ostream& operator <<(std::ostream& out, BSTree<T> &t) { t.print_inorder(out, t.root); return out; }
#endif
