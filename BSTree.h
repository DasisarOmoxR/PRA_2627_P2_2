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
        int size() const { return nelem; }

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
            friend std::ostream& operator <<(std::ostream& out, const BSTree<U> &t);

            /* ELIMINACIÓN DE ELEMENTOS */
            void remove(T e) { root = remove(root, e); }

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
                    n->right = insert(n->right, e);
                if (n->elem > e)
                    n->left = insert(n->left, e);
                return n;
            }
            /* MÉTODO IMPRESIÓN ÁRBOL */
            void print_inorder(std::ostream& out, BSNode<T>* n) const {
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
                    else {
                        BSNode<T>* old = n;
                        n = (n->left != nullptr) ? n->left : n->right;
                        delete old;
                        nelem--;
                    }
                }
                return n;
            }

            T max(BSNode<T>* n) const {
                if (n == nullptr)
                    throw std::runtime_error("¡Nodo vacío!");

                else if (n->right != nullptr)
                    return max(n->right);
                else
                    return n->elem;
            }

            BSNode<T>* remove_max(BSNode<T>* n) {
                if (n->right == nullptr){
                    BSNode<T>* left = n->left;
                    delete n;
                    nelem--;
                    return left;
                }
                else {
                    n->right = remove_max(n->right);
                    return n;
                }
            }

            /* MÉTODO DESTRUCCIÓN DEL ÁRBOL */
            void delete_cascade(BSNode<T>* n) {
                if (n != nullptr) {
                    delete_cascade(n->left);
                    delete_cascade(n->right);
                    delete n;
                }
            }
};

/* IMPLEMENTACIÓN IMPRESIÓN ÁRBOL */
template <typename T>
std::ostream& operator <<(std::ostream& out, const BSTree<T> &t) { t.print_inorder(out, t.root); return out; }
#endif
