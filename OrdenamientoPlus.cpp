// Compilation: g++ OrdenamientoPlus.cpp codeNcryptor.cpp SHA256.cpp codeDcryptor.cpp storeNread.cpp readNstore.cpp -o SHA256.exe     
#include "storeNread.h"
#include "codeNcryptor.h"
#include "codeDcryptor.h"
#include "mergeSort.h" 
#include "SHA256.h"
#include <regex>
#include <limits>
#include "hashTable.h"
/*
Complejidad temporal: es de O(n + m), donde 'n' es el numero de lineas en el archivo y 'm' las ip's unicas 
presentes en esta linea
*/
char getValidParameter() {
    char param;
    bool validInput = false;
    do {
        cout << "Ingrese un valor ('f' , 'i' o 'h'): ";
        cin >> param;
        if (param == 'f' || param == 'i' || param == 'h') {
            validInput = true;
        } else {
            cerr << "Valor no valido. Debe ser 'i' , 'f' o 'h'." << endl;
            // Limpiar el buffer de entrada
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (!validInput);
    return param;
}
void countRepeatedIPs(const string& fileName) {
    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cout << "No se pudo abrir el archivo " << fileName << endl;
        return;
    }

    map<string, int> frequencyMap;

    regex pattern(R"((\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}):(\d+))");

    string line;
    while (getline(inputFile, line)) {
        smatch matches;
        if (regex_search(line, matches, pattern)) {
            string currentIP = matches[1].str(); // Obtiene la IP

            // Incrementa el contador de frecuencia para la IP actual
            frequencyMap[currentIP]++;
        }
    }

    cout << "\nLas IPs repetidas son:" << endl;
    for (const auto& pair : frequencyMap) {
        if (pair.second > 1) {
            cout << "Llave: " << pair.first << " - Repeticiones: " << pair.second << endl;
        }
    }

    inputFile.close();
}


// Complejidad Temporal: 
/*  Suma de todas las complejidades simplificadas
   O(n) + O(n log n) + O(1) + O(n) + O(n) + O(n) + O(n) + O(log n) + O(1) + O(n+m) + 
   O(log n)
                        = O(n log n), linearítmico
    Esto debido a que lo modificamos para que solo trabajara con 1 vector,
    eliminamos así la complejidad exponencial.
*/

int main() {
    // Leer la bitácora solo una vez y almacenarla en el AVL y la lista doblemente enlazada
    char param = getValidParameter(); // Obtener el parámetro válido
    AVL<string> incidentsAVL = storeNreadAVL("bitacora.txt");
    DoubleLinkedList<string> incidentsDLL = storeNreadDLL("bitacora.txt");
    DoubleLinkedList<string> ips = storeNreadHash("bitacora.txt");
    HashTable hash_table;

    // Realizar el cifrado/descifrado según el parámetro ingresado ('f' | 'i')
    // Convertir las ips a hash table usando sha256 ('h')
    codeNcryptor(incidentsDLL, incidentsAVL, ips, param);

    // Realizar las operaciones correspondientes según el parámetro
    if (param == 'f') {
        int n = incidentsDLL.getSize(); // Obtener el tamaño de la lista
        int p = 0; // Inicializar la variable de progreso

        // Ordenar la lista utilizando mergeSort
        mergeSort(incidentsDLL, 0, n - 1, p);
        codeDcryptor(incidentsDLL, incidentsAVL, param);

        // Escribir los datos de la lista en un archivo de texto
        readNstoreDLL(incidentsDLL, "salida.txt");

    } else if (param == 'i') {

        codeDcryptor(incidentsDLL, incidentsAVL, param);
        countRepeatedIPs("salida.txt");
    } else if (param == 'h') {
        ifstream inputFile("salida.txt");
        if (inputFile.is_open()) {
            string line;
            while (getline(inputFile, line) && hash_table.getSize() < 100) {
                // Suponemos que cada línea del archivo contiene una clave y un valor separados por un espacio
                size_t space_pos = line.find(' ');
                if (space_pos != string::npos) {
                    string key = line.substr(0, space_pos);
                    string value = line.substr(space_pos + 1);
                    hash_table.insert(key, value);
                }
            }
            inputFile.close();
        } else {
            cout << "Error al abrir el archivo." << endl;
            return 1;
        }
        // Ejemplo de uso: obtener un valor dado una clave
        cout << "Valor asociado a clave1: " << hash_table.get("clave1") << endl;
    return 0;
    }
}
/*
                             . `  `. .`  ` .
                        . `     `.  ;  .`     ` .
                     .`           \   /           `.
                   .`     . - .   ( @ )   . - .     `.
                  /    .`      `.  '-'  .'      `.    \
          /\    .`    /   .--.   `-._.-'   .--.   \    `.    /\
        .`  `. /    .'  .`    `. `.   .` .`    `.  `.    \ .`  `.
      .`     .`    /   /        \  \ /  /        \   \    `.     `.
     /      /    .'   /   . ''' .\     /. ''' .   \   `.    \      \
    |    .`(    /    |   /        \   /        \   |    \    )`.    |
     \   | /  .'      \ |   /##\  |   |  /##\   | /      `.  \ |   /
      |  / | /         \\  | ###| /   \ |### |  //         \ | \  |
    .`\  | \/)       _.-'.  \##/ |     | \##/  .'-._       (\/ |  /`.
   /   | |  (      .`     `-.   /       \   .-'     `.      )  | |   \
  |  .`\ \   )               `.'         `.'               (   / /`.  |
  /\/  | |                  .'             `.                  | |  \/\
  \   / /     /            (   .-.     .-.   )            \     \ \   /
   `./ |    .`              `.(   `._.'   ).'              `.    | \ /
   / \ \   /.`\      )._           ) (           _.(      /`.\   / /  \
  /  |  `-'/   \    /  ''--.__    .' '.    __.--''  \    /   \`-'  |   \
  |   `---'/  .`'.  '.       ''--..___..--''       .'  .'`.  \`---'    |
  |    _.-/  /   |'.  '.                         .'  .'|   \  \-._     |
  /\ .`  |  /|  /   '.  ''---....._____.....---''  .'   \  |\ |   `.  /
 |  /     \/ \ |       - . _     _.---._     _ . -       \ /|/      \|
 \ /          \/            ''--._______.--''             \|         \
 .`        \                                                 /        `.
/       ;   |  `.                                       .`  |   ;       \
| (      )  /    \                  ^                  /    \  (      ) |
|  `.      / .`   `.              .` `.              .`   `. \      .`  |
\         \         `-._         /     \         _.-`         /         /
 \         \  _.-`   _  `--.__.-`       `-.__.--`  _   `-._  /         /
 |          `-._    / )   _                   _   ( \    _.-`          |
  \             `-.` (   / )    `-.___.-`    ( \   ) `.-`             /
   \      `.         /.-' / )               ( \ '-.\         .`      /
    `-._     `.     |  .-' / )  `-.___.-`  ( \ '-.  |     .`     _.-`
    /   `--._        \  .-' / )           ( \ '-.  /        _.--`  \
    |   |   \`--.._   |  .-' /  `-.___.-`  \ '-.  |   _..--`/  |    |
     `./     \ .`  `-/.__.--'               '--.__.\-`  `. /    `.  |
      |     / |_           -._            _.-            _| \    |\/
       `.  | /  ''--..__            _            __..--''  \ |  .`
       | \/  |==  ==    ''--..__/\_/ \_/\__..--''    ==  ==|  \/ \
       \     \ _==   ==   ==   / o)|-|(o \   ==   ==   ==_ /     /
       |    /|  ''--..__==  == \ (\) (/) / ==  ==__..--'' ||\    |
        \  / |      |  |''--..__\ )\_/( /__..--''   _.-'\ \\ \  /
         \|  /     /  /          \/___\/     \\ _.-'     \ \\ |/
             |    /  /  :                     \\\    @ .-'  ||
             \_.-`  /          :            : || \_.-'      \\
             /___.-`                          ||       _     \\
             | :                       :       \\     / (    ||
             /               :                  \\    =:_\   \\
             |   :                              ||     )      \\
             |         :                 :      \\          _.//
              \     /\                           \\     _.-'
              |    |  \    |\   :            |\   ||_.-'   |
              | : /   |   /  |      /|      /  |   /|     /
              \  /    \  |   \     | |     | `./  |  \   /
              | / `    |/  `. |    / \  : /    | /    \  |
              \|\ `            \  |   |  | `   \|    ` \ |
                 | `     `.     \ /   / /  `  `.     ` ||/
                 \  `        ,   \|   \ | `          ` /
                  | `.      ,    |    |/            ` |   .    .
                   \             /     \           ,`/     \  /
                    \    . - .   |     |   . - .    /     ( O  )
                     \  .`-._ . /       \ . _.-'.  /       )  (
                     \  : _.-': |       | :`-._ :  /      (    )
                     |   `- -`  \       /  `- -`   |        \ /
          )\         |    ___   |       |   ___    |         |
       )\/ (         /_.-'___'-._\     /_.-'___'-._\        /
      (  @  )       [__.-'   '-._]     [_.-'   '-.__]      |
       \( )/       /|\ _ \   /_  /     \  _\   /_  /   /|  /
           \      | /|`   | |  -_| /\  |_-  | |  ` |  | / /
       |\   |  |\/ | /.-` | |`-._\/ |  /_.-`| |`-. \ /  |/|\       /|
  /\  /  \   \ \ \ \ \-_ /   \.-'/\ \  \'-./   \ _-/ |  / / \ /\  | \
 | / |  / /\ | /  |/ /`-.\ _ /.-'\|  \ /'-.\ _ /.-`\ / | /  / | \ \ |
 \ | \ | |  \\\|  \ .`-_ // \ \ .-\  // -./ / \\ _-`.  \ | |  / / | \
 / \ / \ |  //|\  .`,`__//___\ \__/   \__/ /___\\__`,`. |/ \ / | /  |
 \ |/  |/  |/ |/ /_-_--_--_---,--.`) (`,--.---_--_--_-_\\|  \| \/   \
 / \|  /   /\ /\(_`'_`'_`'_) (____)   (____) (_`'_`'_`'_)/  /\  |   /
*/