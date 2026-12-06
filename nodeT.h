#ifndef NODET_H
#define NODET_H
#include <cstddef>
#include <string>

template <typename T>
class nodeT {
public:
    nodeT* prev;
    nodeT* next;
    nodeT();
    nodeT(const T&);
    T data;
    nodeT<T>* getPrev() const {
        return prev;
    }

    void setPrev(nodeT<T>* node) {
        prev = node;
    }

    nodeT<T>* getNext() const {
        return next;
    }

    void setNext(nodeT<T>* node) {
        next = node;
    }
    nodeT* getNode(const T& searchData);
};

template <typename T>
nodeT<T>::nodeT() {
    prev = next = nullptr;
}

template <typename T>
nodeT<T>::nodeT(const T& _data) {
    data = _data;
    prev = next = nullptr;
}

// Implementación de getNode
template <typename T>
nodeT<T>* nodeT<T>::getNode(const T& searchData) {
    if (data == searchData) {
        return this;  // Devuelve este nodo si encuentra el dato
    } else if (searchData < data && prev != nullptr) {
        return prev->getNode(searchData);  // Busca en el subárbol izquierdo
    } else if (searchData > data && next != nullptr) {
        return next->getNode(searchData);  // Busca en el subárbol derecho
    } else {
        return nullptr;  // Devuelve nullptr si no encuentra el dato
    }
}

#endif


