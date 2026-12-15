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
                return node->elem;
            }

            /* INSERCIÓN DE ELEMENTOS */
            void insert(T e) { root = insert(root, e); }

            /* IMPRESIÓN ÁRBOL */
            template <typename U>
            friend std::ostream& operator <<(std::ostream& out, BSTree<U> &t);

            /* ELIMINACIÓN DE ELEMENTOS */
            void remove(T e) { remove(root, e); }

            /* DESTRUCCIÓN ÁRBOL */
            ~BSTree() { delete_cascade(root); }

    private:
            /* MÉTODO BÚSQUEDA DE ELEMENTOS */
            BSNode<T>* search(BSNode<T>* n, T e) const {
                if (n == nullptr)
                    throw std::runtime_error("¡No encontrado!");

                else if (n->elem < e)
                    return search(n->right, e);
                else if (n->elem > e)
                    return search(n->left, e);

                else
                    return n;
            }

            /* MÉTODO INSERCIÓN DE ELEMENTOS */
            BSNode<T>* insert(BSNode<T>* n, T e) {
                if (n == nullptr) {
                    nelem++;
                    return new BSNode(e);
                }
                if (n->elem == e)
                    throw std::runtime_error("¡El elemento ya existe!");
                if (n->elem < e)
                    return insert(n->left, e);
                if (n->elem > e)
                    return insert(n->right, e);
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
                if (n == nullptr)
                    throw std::runtime_error("¡Nodo no encontrado!");
                else if (n->elem < e)
                    n->right = remove(n->right, e);
                else if (n->elem > e)
                    n->left = remove(n->left, e);
                else {
                    if ((n->left != nullptr) && (n->right != nullptr)) {
                        n->elem = max(n->left);
                        n->left = remove_max(n->left);
                    }
                    else
                        n = (n->left != nullptr) ? n->left : n->right;
                }
                return n;
            }

            T max(BSNode<T>* n) const {
                if (n == nullptr)
                    throw std::runtime_error("¡Nodo vacío!");

                if (n->right == nullptr)
                    return n->elem;
                return max(n->right);
            }

            BSNode<T>* remove_max(BSNode<T>* n) {
                if(n->right == nullptr)
                    return n->left;
                else {
                    n->right = remove_max(n->right);
                    return n;
                }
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
