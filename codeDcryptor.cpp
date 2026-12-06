#include "codeDcryptor.h"
#include <fstream>
// Complejidad Temporal: 
// O(1) + O(n*m) + O(n) = O(n)
// codeDcryptor(incidentes de la bitácora, Protocolo de ordenamiento. Por fechas ('f') o por ips ('i'))
string deformatString(string str, char param) {
    if (param == 'f'){
        // Le quitamos los elementos que le añadimos al incidente para alinearlo
        if (str.substr(28, 1) == "0") {
            if (str.substr(29, 1) == "0") {
                str.erase(28, 2);
            } else {
                str.erase(28, 1);
            }
        }

        if (str.substr(24, 1) == "0") {
            if (str.substr(25, 1) == "0") {
                str.erase(24, 2);
            } else {
                str.erase(24, 1);
            }
        }

        if (str.substr(20, 1) == "0") {
            if (str.substr(21, 1) == "0") {
                str.erase(20, 2);
            } else {
                str.erase(20, 1);
            }
        }

        if (str.substr(16, 1) == "0") {
            if (str.substr(17, 1) == "0") {
                str.erase(16, 2);
            } else {
                str.erase(16, 1);
            }
        }

        if (str.substr(4, 1) == "0") {
            str.erase(4, 1);
        }

    } else if (param == 'i'){
        // Le quitamos los elementos que le añadimos al incidente para alinearlo
        if (str.substr(12, 1) == "0") {
            if (str.substr(13, 1) == "0") {
                str.erase(12, 2);
            } else {
                str.erase(12, 1);
            }
        }

        if (str.substr(8, 1) == "0") {
            if (str.substr(9, 1) == "0") {
                str.erase(8, 2);
            } else {
                str.erase(8, 1);
            }
        }

        if (str.substr(4, 1) == "0") {
            if (str.substr(5, 1) == "0") {
                str.erase(4, 2);
            } else {
                str.erase(4, 1);
            }
        }

        if (str.substr(0, 1) == "0") {
            if (str.substr(1, 1) == "0") {
                str.erase(0, 2);
            } else {
                str.erase(0, 1);
            }
        } 
    }
    return str;
}

void codeDcryptor(DoubleLinkedList<string>& incidentsDLL, AVL<string>& incidentsAVL, char param) {
    string meses[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    if (param == 'f'){
        for (int i = 0; i < incidentsDLL.getSize(); i++) {
            cout << "\rReformateando Elemento " << i + 1 << " de " << incidentsDLL.getSize(); // Barra de progreso
            nodeT<string>* node = incidentsDLL.getDLLNode(i);

            string monthCode = node->data.substr(0, 3); // Extrae los primeros 3 caracteres (mes)
            string month = "";

            // Restaura el formato de mes original basado en el código
            int monthIndex = stoi(monthCode) - 1;
            if (monthIndex >= 0 && monthIndex < 12) {
                month = meses[monthIndex];
                node->data = deformatString(node->data, param);
                node->data = node->data.replace(0, 3, month);
            }

            // Restaurar espacios adicionales (esto puede necesitar ajustes dependiendo de la estructura exacta de la data original)
            if (node->data[4] == '0'){
                node->data = node->data.erase(4, 1);
            }
        }
        cout << endl << "Incidentes reformateados por fechas en salida.txt XD\n";
        /*
         La complejidad temporal es O(n) porque depende mucho del tamaño del archivo que 
         quiere desformatear.
        */
    } else if (param == 'i') {
        ifstream inputFile("ipsExtraidas.txt");
        ofstream outputFile("salida.txt");

        if (inputFile.is_open() && outputFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                string desformattedLine = deformatString(line, param);
                outputFile << desformattedLine << endl;
            }

            inputFile.close();
            outputFile.close();
        } else {
            cout << "\nError al abrir los archivos." << endl;
        }
    }
}
/*
     .... NO! ...                  ... MNO! ...
   ..... MNO!! ...................... MNNOO! ...
 ..... MMNO! ......................... MNNOO!! .
.... MNOONNOO!   MMMMMMMMMMPPPOII!   MNNO!!!! .
 ... !O! NNO! MMMMMMMMMMMMMPPPOOOII!! NO! ....
    ...... ! MMMMMMMMMMMMMPPPPOOOOIII! ! ...
   ........ MMMMMMMMMMMMPPPPPOOOOOOII!! .....
   ........ MMMMMOOOOOOPPPPPPPPOOOOMII! ...  
    ....... MMMMM..    OPPMMP    .,OMI! ....
     ...... MMMM::   o.,OPMP,.o   ::I!! ...
         .... NNM:::.,,OOPM!P,.::::!! ....
          .. MMNNNNNOOOOPMO!!IIPPO!!O! .....
         ... MMMMMNNNNOO:!!:!!IPPPPOO! ....
           .. MMMMMNNOOMMNNIIIPPPOO!! ......
          ...... MMMONNMMNNNIIIOO!..........
       ....... MN MOMMMNNNIIIIIO! OO ..........
    ......... MNO! IiiiiiiiiiiiI OOOO ...........
  ...... NNN.MNO! . O!!!!!!!!!O . OONO NO! ........
   .... MNNNNNO! ...OOOOOOOOOOO .  MMNNON!........
   ...... MNNNNO! .. PPPPPPPPP .. MMNON!........
      ...... OO! ................. ON! .......
         ................................
*/