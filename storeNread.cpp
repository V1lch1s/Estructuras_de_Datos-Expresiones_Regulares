#include "storeNread.h"

AVL<string> storeNreadAVL(const string& filename){
    AVL<string> incidents; // Árbol AVL para almacenar las líneas del archivo
    ifstream inputFile(filename);

    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            incidents.insert(line); // Inserta cada línea como un nuevo nodo en el árbol
        }
        inputFile.close();
        cout << "AVL tree data stored." << endl;
    } else {
        cout << "Error al abrir el archivo" << endl;
    }

    return incidents;
}

DoubleLinkedList<string> storeNreadDLL(const string& filename){
    DoubleLinkedList<string> incidents; // Lista doblemente Enlazada
    ifstream inputFile(filename);

    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            incidents.pushBack(line); // Inserta cada línea como un nuevo nodo en el árbol
        }
        inputFile.close();
        cout << "Double Linked List data stored." << endl;
    } else {
        cout << "Error al abrir el archivo" << endl;
    }
    return incidents;
}

DoubleLinkedList<string> storeNreadHash(const string& filename) {
    DoubleLinkedList<string> ips; // Lista doblemente Enlazada
    ifstream inputFile(filename);
    regex pattern(R"((\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}):(\d+))");
    if (inputFile.is_open()) {
        string line;
        while (getline(inputFile, line)) {
            smatch matches;
            if (regex_search(line, matches, pattern)) {
                string _extractedInfo = matches[1].str() + ":" + matches[2].str(); // IP:Puerto
                // Insertar la IP formateada en la tabla hash
                ips.pushBack(_extractedInfo); // Se usa la misma línea como clave y valor
            }
        }
        inputFile.close();
        cout << "Hash Table data stored." << endl;
    } else {
        cout << "Error al abrir el archivo" << endl;
    }
    return ips;
}



