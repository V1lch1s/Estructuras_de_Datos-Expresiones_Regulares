#include "readNstore.h"
#include <fstream>
#include "nodeT.h"

void readNstoreAVL(AVL<string>& incidentsAVL, const string& filename) {
    ofstream outputFile(filename);
    
    if (outputFile.is_open()) {
        incidentsAVL.writeInOrderToFile(outputFile); // Escribe la estructura del AVL en el archivo
        outputFile.close();
    } else {
        cout << "Error al abrir el archivo de salida" << endl;
    }
}
void readNstoreDLL(DoubleLinkedList<string>& incidents, const string& filename) {    
    ofstream outputFile(filename);
    if (outputFile.is_open()) {
        for (int i = 0; i < incidents.getSize(); i++) {
            nodeT<string>* node = incidents.getDLLNode(i);
            outputFile << node->data << endl;
        }
        outputFile.close();
    } else {
        cout << "Error al abrir el archivo de salida" << endl;
    }
}
