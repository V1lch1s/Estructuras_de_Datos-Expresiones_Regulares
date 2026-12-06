#include <cstddef>
#ifndef MERGESORT_H
#define MERGESORT_H
#include <iostream>
#include <string>
#include "DoubleLinkedlist.h"
using namespace std;

// Función para fusionar dos sublistas ordenadas
// Complejidad Temporal: O(n log n)
template <typename T>
void merge(DoubleLinkedList<T>& arr, int left, int mid, int right, int p) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    DoubleLinkedList<T> leftArr;
    DoubleLinkedList<T> rightArr;

    for (int i = 0; i < n1; i++) {
        leftArr.pushBack(arr.getDLLNode(left + i)->data);
    }
    
    for (int j = 0; j < n2; j++) {
        rightArr.pushBack(arr.getDLLNode(mid + 1 + j)->data);
    }

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (leftArr.getDLLNode(i)->data.substr(0, 15) <= rightArr.getDLLNode(j)->data.substr(0, 15)) {
            arr.getDLLNode(k)->data = leftArr.getDLLNode(i)->data;
            i++;
        } else {
            arr.getDLLNode(k)->data = rightArr.getDLLNode(j)->data;
            j++;
        }
        k++;
    }

    // Copiar los elementos restantes de leftArr[], si los hay
    while (i < n1) {
        arr.getDLLNode(k)->data = leftArr.getDLLNode(i)->data;
        i++;
        k++;
    }

    // Copiar los elementos restantes de rightArr[], si los hay
    while (j < n2) {
        arr.getDLLNode(k)->data = rightArr.getDLLNode(j)->data;
        j++;
        k++;
    }
    cout << "\rOrdenando Elementos: " << p; // Barra de progreso
}

// Función principal de mergeSort
// Complejidad Temporal: O(n log n), en cada nivel se realizan O(n) operaciones
template <typename T>
void mergeSort(DoubleLinkedList<T>& arr, int l, int r, int p) {
    if (l < r) {
        int m = l + (r - l) / 2;

        // Ordenar la primera mitad y la segunda mitad
        mergeSort(arr, l, m, p+1);
        mergeSort(arr, m + 1, r, p+1);

        // Combinar las mitades ordenadas
        merge(arr, l, m, r, p);
    }
}

#endif