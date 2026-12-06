#include "codeNcryptor.h"
#include "storeNread.h"
#include <fstream>
#include "SHA256.h"

void codeNcryptor(DoubleLinkedList<string>& incidentsDLL, AVL<string>& incidentsAVL, DoubleLinkedList<string>& ips, char param) {
    //cout << "Entrando en codeNcryptor para el parametro: " << param << endl;
    if (param == 'f'){
        for (int i = 0; i < incidentsDLL.getSize(); i++) {
          cout << "\rAlineando Elemento " << i+1 <<" de " << incidentsDLL.getSize(); // Barra de progreso
          nodeT<string>* node = incidentsDLL.getDLLNode(i);
          string doubleLinkedListData = node->data;
          string month = doubleLinkedListData.substr(0, 3); // Extrae los primeros 3 caracteres (mes)
          string monthCode = "";
          string meses[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
          if (doubleLinkedListData.substr(3, 1) == " " && doubleLinkedListData.substr(5, 1) == " "){
            doubleLinkedListData.insert(4, "0");
          } // Esto lo que hace es alinear toda la bitácora
          for (int j = 0; j < sizeof(meses)/sizeof(meses[0]); j++) {
              if (month == meses[j]) {
                if (j >= 9){
                  monthCode = "0" + to_string(j + 1); //El mes es reemplazado por un número
                  doubleLinkedListData.replace(0, 3, monthCode);
                  break;
                } else {
                  monthCode = "00" + to_string(j + 1); //El mes es reemplazado por un número
                  doubleLinkedListData.replace(0, 3, monthCode);
                  break;
                }
              }
          }
          // Actualiza el nodeT en la lista enlazada con la información modificada si es necesario.
          node->data = doubleLinkedListData;
        }
        
        cout << endl;
        /*
        La complejidad temporal de la siguiente funcion en O(log n) en el peor de los casos debido a que
        debe de mantener el arbol su balance todo el tiempo mientras se insertan sus elementos.
        */
    } else if (param == 'i') {
        ifstream inputFile("bitacora.txt");
        ofstream outputFile("ipsExtraidas.txt");
        if (inputFile.is_open() && outputFile.is_open()) {
            AVL<string> incidentsAVL;
            regex pattern(R"((\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}):(\d+))");
            string line;
            while (getline(inputFile, line)) {
                smatch matches;
                if (regex_search(line, matches, pattern)) {
                    string extractedInfo = matches[1].str() + ":" + matches[2].str(); // IP:Puerto
                    extractedInfo = formatString(extractedInfo);
                    // Insertar la IP formateada en el árbol AVL
                    incidentsAVL.insert(extractedInfo);
                }
            }
            // Recorrer el árbol AVL y escribir las IPs ordenadas en el archivo de salida
            incidentsAVL.writeInOrderToFile(outputFile);
            inputFile.close();
            outputFile.close();
        
        } else {
            cout << "\nError al abrir los archivos." << endl;
        }

    } else if (param == 'h') {
        DoubleLinkedList<string> hashes;

        for (int i = 0; i < ips.getSize(); i++) {
            nodeT<string>* node = ips.getDLLNode(i);
            string ip = node->data; // ip
            hashes.pushBack(sha256(ip)); // Crea un hash en la hash Table
        }

        readNstoreDLL(hashes, "salida.txt");

    } else {
        cout << "El parametro de busqueda no es valido." << endl;
    }
}

string formatString(const string& str) {
    stringstream ss(str);
    string ip_port;

    // Leer la dirección IP y el puerto
    ss >> ip_port;
    size_t pos = ip_port.find(":");
    string ip = ip_port.substr(0, pos);
    string port = ip_port.substr(pos+1);

    // Dividir la dirección IP en segmentos
    size_t start = 0;
    size_t end = ip.find(".");
    string ip_segments[4];
    for (int i = 0; i < 4; i++) {
      string segment = ip.substr(start, end - start);
      // Si el segmento tiene un solo dígito, agregamos dos ceros antes
      // Si tiene dos dígitos, agregamos un cero antes
      if (segment.size() == 1) {
        segment = "00" + segment;
      } else if (segment.size() == 2) {
        segment = "0" + segment;
      }
      ip_segments[i] = segment;
      start = end + 1;
      end = ip.find(".", start);
    }
    ip = ip_segments[0] + "." + ip_segments[1] + "." + ip_segments[2] + "." + ip_segments[3];

    // Combinar todos los componentes para obtener la cadena formateada
    return ip + ":" + port;
}

/*
                             _,,aaaaa,,_
                          _,dP"''    `""""Ya,_
                       ,aP"'                `"Yb,_
                     ,8"'                       `"8a,
                   ,8"                             `"8,_
                 ,8"                                  "Yb,
               ,8"                                      `8,
              dP'                                        8I
            ,8"                           bg,_          ,P'
           ,8'                              "Y8"Ya,,,,ad"
          ,d"                            a,_ I8   `"""'
         ,8'                              ""888
         dP     __                           `Yb,
        dP'  _,d8P::::Y8b,                     `Ya
   ,adba8',d88P::;;::;;;:"b:::Ya,_               Ya
  dP":::"Y88P:;P"""YP"""Yb;::::::"Ya,             "Y,
  8:::::::Yb;d" _  "_    dI:::::::::"Yb,__,,gd88ba,db
  Yb:::::::"8(,8P _d8   d8:::::::::::::Y88P"::::::Y8I
  `Yb;:::::::""::"":b,,dP::::::::::::::::::;aaa;:::8(
    `Y8a;:::::::::::::::::::::;;::::::::::8P""Y8)::8I
      8b"ba::::::::::::::::;adP:::::::::::":::dP::;8'
      `8b;::::::::::::;aad888P::::::::::::::;dP::;8'
       `8b;::::::::""""88"  d::::::::::b;:::::;;dP'
         "Yb;::::::::::Y8bad::::::::::;"8Paaa""'
           `"Y8a;;;:::::::::::::;;aadP""
               ``""Y88bbbdddd88P""8b,
                        _,d8"::::::"8b,
                      ,dP8"::::::;;:::"b,
                    ,dP"8:::::::Yb;::::"b,
                  ,8P:dP:::::::::Yb;::::"b,
               _,dP:;8":::::::::::Yb;::::"b
     ,aaaaaa,,d8P:::8":::::::::::;dP:::::;8
  ,ad":;;:::::"::::8"::::::::::;dP::::::;dI
 dP";adP":::::;:;dP;::::aaaad88"::::::adP:8b,___
d8:::8;;;aadP"::8'Y8:d8P"::::::::::;dP";d"'`Yb:"b
8I:::;""":::::;dP I8P"::::::::::;a8"a8P"     "b:P
Yb::::"8baa8"""'  8;:;d"::::::::d8P"'         8"
 "YbaaP::8;P      `8;d::;a::;;;;dP           ,8
    `"Y8P"'         Yb;;d::;aadP"           ,d'
                     "YP:::"P'             ,d'
                       "8bdP'    _        ,8'
                      ,8"`""Yba,d"      ,d"
                     ,P'     d"8'     ,d"
                    ,8'     d'8'     ,P'
                    (b      8 I      8,
                     Y,     Y,Y,     `b,
               ____   "8,__ `Y,Y,     `Y""b,
           ,adP""""b8P""""""""Ybdb,        Y,
         ,dP"    ,dP'            `""       `8
        ,8"     ,P'                        ,P
        8'      8)                        ,8'
        8,      Yb                      ,aP'
        `Ya      Yb                  ,ad"'
          "Ya,___ "Ya             ,ad"'
            ``""""""`Yba,,,,,,,adP"'
                       `"""""""'
*/