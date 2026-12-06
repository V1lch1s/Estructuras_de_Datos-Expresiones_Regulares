#ifndef AVL_H
#define AVL_H

#include <iostream>
#include "queue2.h"
#include "DoubleLinkedList.h"
using namespace std;

template <typename T>
/*
Todo el arbol AVL, tiene una complejidad de O(log n) por que este va a ser el peor de los casos debido a que depende mucho
de que tan grande tenga que almacenar dichos nodos

*/
class AVL { 
    public:
        void writeInOrderToFile(ofstream& outputFile) {
            writeInOrder(root, outputFile);
        }
        AVL() : root(nullptr), size(0) {}
            int getSize() const {
            return size;
            
        }
        ~AVL() {
            borraNodo(root);
        }
        /*
        Complejidad temporal: O(log N) donde N es el numero de nodos por el arbol, ademas si tambien llega a necesitar
        una rsi, o rdi.
        
        */
        void insert(const string& value) {
            root = insertRecursive(root, value);
        }

        void push(const T& n) {
            cout << "Entra a push valor " << n << endl;
            push(n); // agrega nodo como se haría en un AVL
            if (!isBalanced(n)) { // no está balanceado 
                cout << "No está balanceado" << endl;
                // encontrar el pivote
                nodeT<T>* pivote = getPivote(n);
                nodeT<T>* A;
                // tipo de rotación a realizar
                if (pivote->data < n) {
                    cout << "Rotación a la izquierda ";
                    A = pivote->getNext();
                    if (A->data < n) {
                        cout << "simple";
                        RSI(pivote, n);
                    }
                    else {
                        cout << "doble";
                        RDI(pivote, n);
                    }
                }
                else {
                    cout << "Rotación a la derecha ";
                    A = pivote->getPrev();
                    if (A->data > n) {
                        cout << "simple";
                        RSD(pivote, n);
                    }
                    else {
                        cout << "doble";
                        RDD(pivote, n);
                    }
                }
                cout << "\tpivote " << pivote->data << endl;
            }
            size++;
            
        }
        /*
         Complejidad temporal: O(N) donde 'n' es el numero de nodos en un arbol
        
        */
        void preorden(nodeT<T>* nodo) {
            if (nodo == NULL)
                return;
            cout << nodo->data << " ";
            preorden(nodo->getPrev());
            preorden(nodo->getNext());
        }
        void printPreorden(){
            preorden(root);
        }

       /*
            Complejidad temporal al igual que 'insert' es de  O(log N): debido a que depende esta funcion 
            para que el arbol este balanceado.
       
       */
        void borraNodo(nodeT<T>* nodo) {
            if (nodo == nullptr)
                return;
            borraNodo(nodo->getPrev());
            borraNodo(nodo->getNext());
            delete nodo;
        }
        /*
        Complejidad temporal de busqueda: O(log N), este benificia siempre y cuando el arbol este balanceado
        lo que permite buscar de manera eficiente siempre y cuando el arbol este balanceado.
        */
        bool search(const T& dato) {
            nodeT<T>* p;
            p = root;
            while (p != nullptr) {
                if (p->data == dato)
                    return true;
                p = p->data > dato ? p->getPrev() : p->getNext();
            }
            return false;
        }

        void printInorden(){
            inorden(root);
        }
        /*
         Complejidad temporal: O(N) donde 'n' es el numero de nodos en un arbol
        */
        void printPostorden(){
            postorden(root);
        }

        void printPorNivel() {
            queue2<nodeT<T>*> fila;
            nodeT<T>* nodo;
            int nivelActual = 0;
            fila.push(root);
            while (!fila.isEmpty()) {
                nodo = fila.front();
                fila.pop();
                if (nodo->getPrev() != NULL) fila.push(nodo->getPrev()); // agregamos nodo izquierdo
                if (nodo->getNext() != NULL) fila.push(nodo->getNext()); // agregamos nodo derecho
                if (calcNivel(nodo) != nivelActual) { // ocurrió un cambio de nivel
                    cout << endl;
                    nivelActual++;
                }
                cout << nodo->data << " "; // 
            }
        }

        int calcNivel(nodeT<T>* nodo){
            nodeT<T>* p;
            int nivel = 0;
            p = root;
            while (p->data != nodo->data) {
                nivel++;
                p = p->data > nodo->data ? p->getPrev() : p->getNext();
            }
            return nivel;
        }

        void postorden(nodeT<T>* nodo){
            if (nodo == NULL)
                return;
            postorden(nodo->getPrev());
            postorden(nodo->getNext());
            cout << nodo->data << " ";
        }
        /*
         Complejidad temporal: O(N) donde 'n' es el numero de nodos en un arbol
        
        
        */
        void inorden(nodeT<T>* nodo){
            if (nodo == NULL)
                return;
            inorden(nodo->getPrev());
            cout << nodo->data << " ";
            inorden(nodo->getNext());
        }
        /*
         Complejidad temporal: O(N) ya que en el peor de los casos necesitara visitar cada uno de los nodos 
         para determinar la altura
        */
        int calcAltura(nodeT<T>* nodo) {
            if (nodo == nullptr) {
                return 0;
            }

            int altLeft = calcAltura(nodo->getPrev());
            int altRight = calcAltura(nodo->getNext());

            return max(altLeft, altRight) + 1;
        }

        void pop(const T& dato) {
            if (!search(dato))
                return; // el elemento no se encuentra en el arbol
            nodeT<T>* p, * q = nullptr;
            p = root;
            while (p->data != dato) {
                q = p; // nodo padre
                p = p->data > dato ? p->getPrev() : p->getNext();
            } // regresa el nodo que tiene el dato
            if (p->getPrev() == nullptr && p->getNext() == nullptr) { // se trata de un nodo hoja
                if (q == nullptr) { // es el unico dato en el arbol
                    root = nullptr; // se vacia el arbol
                } else {
                    if (q->data > dato) {
                        q->setLeft(nullptr); // el nodo p esta a la izquierda
                    } else {
                        q->setRight(nullptr); // el nodo p esta a la derecha porque dato > q->dato
                    }
                }
                delete p; // se libera nodo
            } else if (p->getPrev() == nullptr || p->getNext() == nullptr) { // se trata de un nodo con un solo hijo
                nodeT<T>* subarbol;
                subarbol = p->getPrev() != nullptr ? p->getPrev() : p->getNext();
                if (q == nullptr) { // p == root
                    root = subarbol;
                }
                if (q->data > dato) {
                    q->setLeft(subarbol); // el nodo p esta a la izquierda
                } else {
                    q->setRight(subarbol); // el nodo p esta a la derecha porque dato > q->dato
                }
                delete p; // se libera nodo
            } else { // se trata de un nodo con dos hijos
                nodeT<T>* predecesor;
                predecesor = p->getPrev();
                q = p;
                while (predecesor->getNext() != nullptr) {
                    q = predecesor;
                    predecesor = predecesor->getNext();
                }
                nodeT<T>* subarbol = predecesor->getPrev();
                p->node = data = predecesor->data; // actualizamos informacion en nodo p
                delete predecesor; // se libera nodo predecesor
                if (q == p) {
                    q->setLeft(subarbol);
                } else {
                    q->setRight(subarbol);
                }
            }
            size--;
        }
        
        nodeT<T>* getNode(int index) {
            // Limpia el nodo antes de cada llamada a getNode
            nodesInOrder.clear();

            // Llena el nodo con un recorrido en orden
            inOrderTraversal(root);

            // Verifica que el índice esté dentro de los límites
            if (index >= 0 && index < nodesInOrder.size()) {
                // Haremos una conversión a un nodo (en caso de ser necesario)
                nodeT<T>* nodeAtIndex = new nodeT<T>(nodesInOrder.substr(index, 1)); // Suponiendo que cada nodo tiene un solo carácter

                return nodeAtIndex;
            } else {
                // Devuelve nullptr si el índice está fuera de los límites
                return nullptr;
            }
        }

    
    private:
        /*
        Complejidad temporal O(N), ya que debe de recorrer todos los nodos creados dentro del arbol para que se pueda 
        escribir dentro del mismo.
        
        */
        void writeInOrder(nodeT<T>* nodo, ofstream& outputFile) {
            if (nodo != nullptr) {
                writeInOrder(nodo->getPrev(), outputFile);
                outputFile << nodo->data << endl; // Escribe el dato en el archivo
                writeInOrder(nodo->getNext(), outputFile);
            }
        }
        
        nodeT<T>* insertRecursive(nodeT<T>* node, const T& value) {
            if (node == nullptr) {
                return new nodeT<T>(value);
            }

            if (value < node->data) {
                node->prev = insertRecursive(node->prev, value);
            } else if (value >= node->data) {
                node->next = insertRecursive(node->next, value);
            }

            return node;
        }


        string nodesInOrder;
        void inOrderTraversal(nodeT<T>* nodo) {
            if (nodo != nullptr) {
                inOrderTraversal(nodo->getPrev());
                nodesInOrder += nodo->data; // Asumiendo que "data" es un string en nodeT<T>
                inOrderTraversal(nodo->getNext());
            }
        }
        int size;
        bool isBalanced(nodeT<T>* nodo) {
            if (nodo == nullptr) {
                return true;
            }
            int altLeft = calcAltura(nodo->getPrev());
            int altRight = calcAltura(nodo->getNext());
            if (abs(altRight - altLeft) > 1) {
                return false;
            }
            return isBalanced(nodo->getPrev()) && isBalanced(nodo->getNext());  
        }
        void RSI(nodeT<T>*& pivote, const T& data) {
            nodeT<T>* A = pivote->getNext();
            pivote->setRight(A->getPrev());
            A->setLeft(pivote);
            cambiarPivote(pivote, A);
        }
        void RSD(nodeT<T>*& pivote, const T& data) {
            nodeT<T>* A = pivote->getPrev();
            pivote->setLeft(A->getNext());
            A->setRight(pivote);
            cambiarPivote(pivote, A);
        }
        void RDI(nodeT<T>*& pivote, const T& data) {
            nodeT<T>* leftNode = pivote->getPrev();
            RSI(leftNode, data);
            RSD(pivote, data);
        }
        void RDD(nodeT<T>*& pivote, const T& data) {
            nodeT<T>* rightNode = pivote->getNext();
            RSD(rightNode, data);
            RSI(pivote, data);
        }
        void cambiarPivote(nodeT<T>* B, nodeT<T>* A) {
            // Quien apuntaba a B, ahora apuntará a A
            if (B == this->root) {
                this->root = A;
                return;
            }
            nodeT<T>* padre = getPadre(B);
            if (padre->data > B->data)
                padre->setLeft(A);
            else
                padre->setRight(A);
        }
        nodeT<T>* getPadre(nodeT<T>* B) {
            nodeT<T>* nodo = this->root;
            nodeT<T>* padre;
            while (nodo != B) {
                padre = nodo;
                nodo = (nodo->data > B->data) ? nodo->getPrev() : nodo->getNext();
            }
            return padre;
        }
        

    protected:
        nodeT<T>* search(const T& data, nodeT<T>* root) {
            if (root == nullptr || root->data == data) {
                return root;
            }

            if (data < root->data) {
                return search(data, root->getPrev());
            } else {
                return search(data, root->getNext());
            }
        }
        nodeT<T>* root;

  
};

#endif