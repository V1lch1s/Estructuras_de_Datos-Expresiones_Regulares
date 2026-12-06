#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include <fstream>
#include <unordered_map>
#include "SHA256.h"

class HashTable {
private:
    unordered_map<string, string> table; // Usaremos un unordered_map de la STL
    int size_limit = 10; // Límite de tamaño para la tabla hash

public:
    void insert(const string& key, const string& value) {
        // Verifica si la tabla alcanzó el límite
        if (table.size() >= size_limit) {
            cout << "La tabla hash ha alcanzado su limite de tamanio." << endl;
            return;
        }

        string hashed_key = sha256(key); // Genera el hash de la clave

        // Verifica si hay colisión
        if (table.find(hashed_key) != table.end()) {
            cout << "Colision detectada para la clave: " << key << endl;
        }

        // Inserta en la tabla
        table[hashed_key] = value;
    }

    string get(const string& key) {
        string hashed_key = sha256(key); // Genera el hash de la clave

        // Busca en la tabla y devuelve el valor asociado a la clave
        if (table.find(hashed_key) != table.end()) {
            return table[hashed_key];
        } else {
            return "Clave no encontrada";
        }
    }

    int getSize() const {
        return table.size();
    }
};


#endif