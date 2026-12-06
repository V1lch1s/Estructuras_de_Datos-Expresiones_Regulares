#include <iostream>
#include <fstream>
#include <vector>
#include <string.h>
using namespace std;

//Entrada, salida y complejidad
/*
Entrada: Datos dados por bitacora.txt
Salida: Datos almacenados en un vector de string
Complejidad: O(n), debido a que tiene que pasar por todos las las lineas dentro del archivo
*/
vector<string> storeNRead(){ //Almacena cada linea en un a rreglo de strings
    //Más info. de vectores: https://www.programiz.com/cpp-programming/vectors
	vector<string> incidents = {};   //Vector que almacena cada linea como elemento
	// versión de lectura y escritura vista en clase que corre en C/C++
	char line[1000];
	string strline;
	FILE *inputFile;           // punteros a archivos
	
	// fopen: abre archivos para leer (r) y escribir (w)
	if ( (inputFile = fopen("bitacora.txt","r") ) != NULL)
	{
		// Lee cada linea del archivo de entrada y la escribe en el archivo de salida
		while (  fscanf(inputFile,"%[^\n]\n", line) != EOF ){
			incidents.push_back(line);
		}
		fclose(inputFile);
	} else {
		cout << "error "<< endl;
	}
	return incidents;
}

void readNStore(vector<string> incidents){
	// versión de lectura y escritura vista en clase que corre en C/C++
	char line[1000];
	string strline;
	FILE *outputFile;           // punteros a archivos
	
	// fopen: abre archivos para leer (r) y escribir (w)
	if ( (outputFile = fopen("salida.txt","w") ) != NULL)
	{
		// Lee cada linea del archivo de entrada y la escribe en el archivo de salida
		for (int v = 0; v < incidents.size(); v++){
			fprintf(outputFile, "%s\n", line );
		}
		fclose(outputFile);
	} else {
		cout << "error "<< endl;
	}
}

//Entrada, salida y complejidad
/*
Entrada: Un vector con las lineas de la bitacora
Salida: Datos enteros almacenados en un vector de string
Complejidad: O(n^6), debido a que tiene que pasar por todos los bucles para devolver el valor 
*/
vector<int> codeNcryptor(vector<string> incidents){
	int doom;
	long long int incidenciaCoded;
	string incidenciaCode;
	string meses[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	vector<string> mth = {};
	vector<string> fase1y2 = {};
	vector<int> fase3 = {};
	char caracteres[15];
	char caracteresMonth[5];
	string selection;
	string month;
	string coded;
	string comparisson;
	string compare;

	memset(caracteres, '\0', sizeof(caracteres));
	memset(caracteresMonth, '\0', sizeof(caracteresMonth));

	for (int j = 0; j < incidents.size(); j++){
		selection = strncpy(caracteres, incidents[j].c_str(), 15);
		fase1y2.push_back(selection);
		//Selecciona los primeros 15 caracteres de cada string y los pone en un arreglo dinámico/vector
    }

	for (int k = 0; k < fase1y2.size(); k++){
		month = strncpy(caracteresMonth, incidents[k].c_str(), 3); //Asigna los primeros 3 caracteres
		/*cout << month << endl;*/
		for (int zee = 0; zee < (sizeof meses/sizeof meses[0]); zee++){

			/*cout << meses[zee] << " " << month << endl;
			cout << meses[zee].compare(month) << endl;
			if (meses[zee].compare(month) == 0 && zee >= 9){
				cout << "Igual\n";
			}*/

			if (meses[zee].compare(month) == 0 && zee < 9){

				coded = fase1y2[k];  //Asigna el String a modificar (primeros 15 caracteres)
				coded.replace(0, 3, to_string(0).append(to_string(zee+1)));

			} else if (meses[zee].compare(month) == 0 && zee >= 9){

				coded = fase1y2[k];  //Asigna el String a modificar
				coded.replace(0, 3, to_string(zee+1));

			}
		}
		/*cout << (sizeof meses/sizeof meses[0]) << endl;
		exit(-1);*/
		for (doom = 0; doom < coded.size(); doom++){  // MM DD HH:MM:SS
												      //   ^  ^
													  //    Eliminar
			comparisson = coded[doom];
			
			if (comparisson.compare(" ") == 0){ 
				coded.replace(doom, 1, "");
			}
		}

		for (int doths = 0; doths < coded.size(); doths++){  // MM DD HH:MM:SS
		                                                     //         ^  ^
												             //       Eliminar
			compare = coded[doths];
			//cout << comparisson << endl;
			if (compare.compare(":") == 0){ 
				coded.replace(doths, 1, "");
			}
		}
		/*cout << coded << endl;
		exit(-1);*/
		//1. Convierte los primeros 3 caracteres en un número
		//2. Exporta los strings con formato: "MMDDHHMMSS"
		fase1y2[k] = coded;
		/*cout << fase1y2.size() << endl;*/
    }
	//exit(-1);

	for (int l = 0; l < fase1y2.size(); l++){
		
		incidenciaCode = fase1y2[l];
		incidenciaCoded = stoll(incidenciaCode, nullptr, 10); //https://www.geeksforgeeks.org/stdstol-and-stdstoll-functions-in-c/
		//cout << incidenciaCoded << endl;
		fase3.push_back(incidenciaCoded);
	}
	return fase3;
}


//Entrada, salida y complejidad
/*
Entrada: string del mes y string del dia
Salida: Si es valida la fecha dada por el usuario
Complejidad: O(n^8), debido a que tiene que pasar por todos los bucles para devolver la respuesta al usuario
*/
int inputChecker(){ //Revisa las fechas introducidas por el usuario para 
	char valido = 'n';                    //verificar que tienen sentido y asegura que sean valores enteros
	string integers = "1234567890";		
	string compare;
	string stringDinicial;
	string stringDfinal;
	string stringMinicial;
	string stringMfinal;
	int numMesInicial;
	int numDayInicial;
	int numMesFinal;
	int numDayFinal;


	while (valido == 'n'){ //Asegura un valor entero
		if (stringMinicial.size() == 2){
			for (int r = 0; r < integers.size(); r++){
				compare = integers[r];
				//cout << compare << "<-integers dia->" << to_string(dia[0]-48) << endl; //En ASCII 48 = 0
				if (to_string(stringMinicial[0]-48).compare(compare) == 0){
					//cout << "Igual 1er digito\n";                                                                      
					for (int s = 0; s < integers.size(); s++){
						compare = integers[s];
						//cout << compare << "<-integers dia->" << to_string(dia[1]-48) << endl;
						if (to_string(stringMinicial[1]-48).compare(compare) == 0){
							//cout << "2 digitos" << endl;
							if (stoi(stringMinicial) <= 12 && stoi(stringMinicial) >= 10){
								valido = 's';
							}
						}
					}
				}
			}
		} else if (stringMinicial.size() == 1){			
			for (int t = 0; t < integers.size(); t++){
				compare = integers[t];
				if (stringMinicial.compare(compare) == 0){
					//cout << "1 digito\n";
					if (stoi(stringMinicial) <= 9 && stoi(stringMinicial) >= 1){
						valido = 's';
					}
				}
			}	
		}
		if (valido == 'n'){
			//cout << integers.size() << "-integers diai-" << diai.size() << endl;
			cout << "Escribe el mes inicial de busqueda: ";
			cin >> stringMinicial;
		}
    }

	valido = 'n';

	while (valido == 'n'){ //Asegura un valor entero
		if (stringDinicial.size() == 2){
			for (int r = 0; r < integers.size(); r++){
				compare = integers[r];
				//cout << compare << "<-integers dia->" << to_string(dia[0]-48) << endl; //En ASCII 48 = 0
				if (to_string(stringDinicial[0]-48).compare(compare) == 0){
					//cout << "Igual 1er digito\n";                                                                      
					for (int s = 0; s < integers.size(); s++){
						compare = integers[s];
						//cout << compare << "<-integers dia->" << to_string(dia[1]-48) << endl;
						if (to_string(stringDinicial[1]-48).compare(compare) == 0){
							//cout << "2 digitos" << endl;
							if (stoi(stringDinicial) <= 31 && stoi(stringDinicial) >= 1){
								if (stoi(stringDinicial) > 28 && stoi(stringMinicial) == 2 || stoi(stringDinicial) > 30 && stoi(stringMinicial) != 1 
									|| stoi(stringDinicial) > 30 && stoi(stringMinicial) != 3 || stoi(stringDinicial) > 30 && stoi(stringMinicial) != 5  //Los meses 1, 3, 5, 7, 8, 10 y 12
									|| stoi(stringDinicial) > 30 && stoi(stringMinicial) != 7 || stoi(stringDinicial) > 30 && stoi(stringMinicial) != 8  //  tienen 31 dias
									|| stoi(stringDinicial) > 30 && stoi(stringMinicial) != 10|| stoi(stringDinicial) > 30 && stoi(stringMinicial) != 12){
									
									valido = 'n';
									
								} else {
									valido = 's';
								}
							}
						}
					}
				}
			}
		} else if (stringDinicial.size() == 1){			
			for (int t = 0; t < integers.size(); t++){
				compare = integers[t];
				if (stringDinicial.compare(compare) == 0){
					//cout << "1 digito\n";
					if (stoi(stringDinicial) <= 31 && stoi(stringDinicial) >= 1){
						valido = 's';
					}
				}
			}	
		}
		if (valido == 'n'){
			//cout << integers.size() << "-integers diai-" << diai.size() << endl;
			cout << "Escribe el dia inicial de busqueda: ";
			cin >> stringDinicial;
		}
    }

	valido = 'n';

	while (valido == 'n'){ //Asegura un valor entero
		if (stringMfinal.size() == 2){
			for (int r = 0; r < integers.size(); r++){
				compare = integers[r];
				//cout << compare << "<-integers dia->" << to_string(dia[0]-48) << endl; //En ASCII 48 = 0
				if (to_string(stringMfinal[0]-48).compare(compare) == 0){
					//cout << "Igual 1er digito\n";                                                                      
					for (int s = 0; s < integers.size(); s++){
						compare = integers[s];
						//cout << compare << "<-integers dia->" << to_string(dia[1]-48) << endl;
						if (to_string(stringMfinal[1]-48).compare(compare) == 0){
							//cout << "2 digitos" << endl;
							if (stoi(stringMfinal) <= 12 && stoi(stringMfinal) >= 10){
								valido = 's';
							}
						}
					}
				}
			}
		} else if (stringMfinal.size() == 1){			
			for (int t = 0; t < integers.size(); t++){
				compare = integers[t];
				if (stringMfinal.compare(compare) == 0){
					//cout << "1 digito\n";
					if (stoi(stringMfinal) <= 9 && stoi(stringMfinal) >= 1){
						valido = 's';
					}
				}
			}	
		}
		if (valido == 'n'){
			//cout << integers.size() << "-integers diai-" << diai.size() << endl;
			cout << "Escribe el mes final de busqueda: ";
			cin >> stringMfinal;
		}
    }

	valido = 'n';

	while (valido == 'n'){ //Asegura un valor entero
		if (stringDfinal.size() == 2){
			for (int r = 0; r < integers.size(); r++){
				compare = integers[r];
				//cout << compare << "<-integers dia->" << to_string(dia[0]-48) << endl; //En ASCII 48 = 0
				if (to_string(stringDfinal[0]-48).compare(compare) == 0){
					//cout << "Igual 1er digito\n";                                                                      
					for (int s = 0; s < integers.size(); s++){
						compare = integers[s];
						//cout << compare << "<-integers dia->" << to_string(dia[1]-48) << endl;
						if (to_string(stringDfinal[1]-48).compare(compare) == 0){
							//cout << "2 digitos" << endl;
							if (stoi(stringDfinal) <= 31 && stoi(stringDfinal) >= 1){
								if (stoi(stringDfinal) > 28 && stoi(stringMfinal) == 2 || stoi(stringDfinal) > 30 && stoi(stringMfinal) != 1 
									|| stoi(stringDfinal) > 30 && stoi(stringMfinal) != 3 || stoi(stringDfinal) > 30 && stoi(stringMfinal) != 5  //Los meses 1, 3, 5, 7, 8, 10 y 12
									|| stoi(stringDfinal) > 30 && stoi(stringMfinal) != 7 || stoi(stringDfinal) > 30 && stoi(stringMfinal) != 8  //  tienen 31 dias
									|| stoi(stringDfinal) > 30 && stoi(stringMfinal) != 10|| stoi(stringDfinal) > 30 && stoi(stringMfinal) != 12){
									/*cout << stoi(stringDfinal) << endl;
									cout << sizeof(stoi(stringDfinal)) << endl;
									cout << stoi(stringMfinal) << endl;
									cout << sizeof(stoi(stringMfinal)) << endl;*/
									valido = 'n';
									
								} else {
									valido = 's';
								}
							}
						}
					}
				}
			}
		} else if (stringDfinal.size() == 1){			
			for (int t = 0; t < integers.size(); t++){
				compare = integers[t];
				if (stringDfinal.compare(compare) == 0){
					//cout << "1 digito\n";
					if (stoi(stringDfinal) <= 31 && stoi(stringDfinal) >= 1){
						valido = 's';
					}
				}
			}	
		}
		if (valido == 'n'){
			//cout << integers.size() << "-integers diai-" << diai.size() << endl;
			cout << "Escribe el dia final de la busqueda: ";
			cin >> stringDfinal;
		}
    }

	numMesInicial = stoi(stringMinicial);
	numDayInicial = stoi(stringDinicial);
	numMesFinal = stoi(stringMfinal);
	numDayFinal = stoi(stringDfinal);

	return numMesInicial, numDayInicial, numMesFinal, numDayFinal;
}
/*
int higherNLower(vector<int> charSelected){
	int nuMayor = 0;
	int nuMenor = 0;
	int current;

	for (int j = 0; j < charSelected.size(); j++){
	   	current = charSelected[j];
		if (current > nuMayor){
			nuMayor = current;
		} else if (){
			nuMenor = current
		}
    }
}*/

int main(){   
	vector<string> incidents = storeNRead();
	vector<int> charSelected = codeNcryptor(incidents);
	int dinicial;
	int dfinal;
	int minicial;
	int mfinal;

    /* for (int j = 0; j < incidents.size(); j++){
       // cout << incidents[j] << endl;
	   	cout << incidents[j] << endl;
    }*/

	/*for (int j = 0; j < incidents.size(); j++){
	   	cout << charSelected[j] << endl;
    }*/

	minicial, dinicial, mfinal, dfinal = inputChecker();

	cout << dinicial << endl;
	cout << dfinal << endl;
	cout << minicial << endl;
	cout << mfinal << endl;

	//cout << charSelected.size() << endl;
	system("pause");
    return 0;
};

/* 
********************************Version actualizada del codeDcryptor(devuelva todas las fechas ordenadas)*********************
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include "DoubleLinkedList.h"

string deFormatString(const string& str) {
    stringstream ss(str);
    string month, day, time, ip_port, rest;
    
    // Leer mes, día y tiempo
    ss >> month >> day >> time;

    // Leer la dirección IP y el puerto
    ss >> ip_port;
    size_t pos = ip_port.find(":");
    string ip = ip_port.substr(0, pos);
    string port = ip_port.substr(pos+1);

    // Leer el resto de la cadena
    getline(ss, rest);

    // Combinar todos los componentes para obtener la cadena original formateada
    return month + " " + day + " " + time + " " + ip + ":" + port + rest;
}
struct LogEntry {
    std::string month;
    int day;
    std::string time;
    std::string ip_port;
    std::string rest;
};

bool compareDates(const LogEntry& entry1, const LogEntry& entry2) {
    std::vector<std::string> months = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    auto month1 = std::find(months.begin(), months.end(), entry1.month) - months.begin();
    auto month2 = std::find(months.begin(), months.end(), entry2.month) - months.begin();

    if (month1 != month2) {
        return month1 < month2;
    }

    if (entry1.day != entry2.day) {
        return entry1.day < entry2.day;
    }

    return entry1.time < entry2.time;
}

bool compareIPs(const LogEntry& entry1, const LogEntry& entry2) {
    return entry1.ip_port < entry2.ip_port;
}

void removeLeadingZeros(std::string& str) {
    size_t pos = str.find('.');
    while (pos != std::string::npos) {
        size_t start = pos - 1;
        while (start > 0 && str[start] == '0' && isdigit(str[start - 1])) {
            --start;
        }
        str.erase(start, pos - start);
        pos = str.find('.', start);
    }
}

void codeDcryptor(DoubleLinkedList<std::string>& incidents, char param) {
    if (param == 'f') {
        std::vector<LogEntry> logEntries;

        // Parsear las entradas del log
        for (int i = 0; i < incidents.getSize(); ++i) {
            std::string incidentData = incidents.getNode(i)->data;
            std::istringstream ss(incidentData);
            LogEntry entry;
            ss >> entry.month >> entry.day >> entry.time >> entry.ip_port;
            std::getline(ss, entry.rest); // Leer el resto de la línea
            logEntries.push_back(entry);
        }

        // Ordenar las entradas del log por fechas
        std::sort(logEntries.begin(), logEntries.end(), compareDates);

        // Actualizar la lista enlazada con las fechas ordenadas
        for (int i = 0; i < incidents.getSize(); ++i) {
            incidents.getNode(i)->data = logEntries[i].month + " " + std::to_string(logEntries[i].day) + " " +
                                         logEntries[i].time + " " + logEntries[i].ip_port + logEntries[i].rest;
        }
    } else if (param == 'i') {
        std::vector<LogEntry> logEntries;

        // Parsear las entradas del log y extraer IPs, puertos y mensajes
        for (int i = 0; i < incidents.getSize(); ++i) {
            std::string incidentData = incidents.getNode(i)->data;
            std::istringstream ss(incidentData);
            LogEntry entry;
            ss >> entry.ip_port;
            std::getline(ss, entry.rest); // Leer el mensaje restante
            logEntries.push_back(entry);
        }

        // Ordenar las entradas del log por IPs y puertos
        std::sort(logEntries.begin(), logEntries.end(), compareIPs);

        // Eliminar ceros adicionales en las IPs
        for (auto& entry : logEntries) {
            removeLeadingZeros(entry.ip_port);
        }

        // Actualizar la lista enlazada con las IPs ordenadas
        for (int i = 0; i < incidents.getSize(); ++i) {
            incidents.getNode(i)->data = logEntries[i].ip_port + logEntries[i].rest;
        }
    } else {
        std::cout << "Parámetro de búsqueda no reconocido\n";
    }
}

/* A continuacion se presenta el uso de doubleLinkedList, MergeSort, binarySearch(que no funciona) que se uso para la actividad 2.3 del reto, y lo que se requiere para
la entrega 3.4, es el uso de un arbol binario (que en nuestro caso es el AVL), sustituyendo la ya mencionada DoubleLinkedList, mergeSort, binarySearch.cpp y binarySearch.h
Cabe recalcar que al ser un arbol 'AVL' se necesita cambiar la forma de ejecucion en el ordenamientoPlus.cpp, ya que debe tener las funciones ya mencionada.
Por lo tanto, debe de hacer las 3 funciones que se eliminan para tener un arbol balanceado (lo que hace mergeSort), captura 
el vector completo y lo guarda en una matriz llamada 'incidents' (lo que hace DoubleLinkedList) y para finalizar la entrega menciona 'llaves'. Esto quiere decir
que es el numero de accesos con la misma ip y te debe de contar los 5 que mas quisieron acceder. Lo que hace (binarySearch.cpp)
//Se presenta lo que se borrara para la implementacion del arbol AVL, para no perder ningun avance ya que visual no guarda 
seccionado el codigo o por avances asi que lo que se quiere aqui es evitar perder el funcionamiento del mismo
**********************************************DoubleLinkedList.h**********************************************************
#include <cstddef>
#include <iostream>
#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H
using namespace std;

template <typename T>
class Nodo {
public:
    T data;
    Nodo* next;
    Nodo* prev;

    Nodo(const T& value) : data(value), next(nullptr), prev(nullptr) {
    }
};

template <typename T>
class DoubleLinkedList {
private:
    Nodo<T>* head;
    Nodo<T>* tail;
    size_t size;

public:
    DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {
    }

    // Complejidad Temporal: O(n). Recorre y elimina los nodos.
    ~DoubleLinkedList() {
        while (head) {
            Nodo<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    // Complejidad Temporal: O(1)
    size_t getSize() const {
        return size;
    }

    // Complejidad Temporal: En el peor caso O(n)
    void insertAt(size_t index, const T& value) {
        if (index < 0 || index > size) {
            cerr << "Indice fuera de rango." << endl;
            return;
        }

        Nodo<T>* newNode = new Nodo<T>(value);
        if (index == 0) {
            newNode->next = head;
            if (head) {
                head->prev = newNode;
            }
            head = newNode;
            if (!tail) {
                tail = newNode;
            }
        } else if (index == size) {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        } else {
            Nodo<T>* current = head;
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }
            newNode->prev = current->prev;
            newNode->next = current;
            current->prev->next = newNode;
            current->prev = newNode;
        }

        size++;
    }

    // Complejidad Temporal: En el peor caso O(n)
    void removeAt(size_t index) {
        if (index < 0 || index >= size) {
            cerr << "Indice fuera de rango." << endl;
            return;
        }

        Nodo<T>* toRemove;
        if (index == 0) {
            toRemove = head;
            head = head->next;
            if (head) {
                head->prev = nullptr;
            }
            delete toRemove;
            if (size == 1) {
                tail = nullptr;
            }
        } else if (index == size - 1) {
            toRemove = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete toRemove;
        } else {
            Nodo<T>* current = head;
            for (size_t i = 0; i < index; ++i) {
                current = current->next;
            }
            toRemove = current;
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete toRemove;
        }

        size--;
    }
    
    // Complejidad Temporal: O(1)
    void pushFront(const T& value) {
        insertAt(0, value);
    }

    // Complejidad Temporal: O(1)
    void pushBack(const T& value) {
        insertAt(size, value);
    }

    // Complejidad Temporal: O(n), porque recorre la lista
    void print() const {
        Nodo<T>* current = head;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    // Complejidad Temporal: O(n)
    Nodo<T>* getNode(size_t index) {
        if (index < 0 || index >= size) {
            // Índice fuera de rango, devuelve nullptr o maneja el error según tu preferencia.
            return nullptr;
        }

        Nodo<T>* currentNode = nullptr;

        // Comienza desde la cabeza si el índice es menor o igual a la mitad del tamaño.
        if (index <= size / 2) {
            currentNode = head;
            for (size_t i = 0; i < index; i++) {
                currentNode = currentNode->next;
            }
        } else {
            // De lo contrario, comienza desde la cola para recorrer hacia atrás.
            currentNode = tail;
            for (size_t i = size - 1; i > index; i--) {
                currentNode = currentNode->prev;
            }
        }

        return currentNode;
    }
};

#endif
Se presenta el uso del binarySearch.cpp (que por alguna extraña razon no funciona)
#include "binarySearch.h"

template <typename T>
int binarySearch(const T& container, const typename T::value_type& target);

// más info. https://www.geeksforgeeks.org/binary-search/

*************************************Se presenta el uso de binarySearch.cpp************************************************
#ifndef BINARYSEARCH_H
#define BINARYSEARCH_H
using namespace std;

// Complejidad Temporal: O(log n)
// Explicación: En cada iteración del ciclo, el rango de búsqueda se reduce a la mitad.
//              Es por esto que el tiempo para buscar un elemento crece logarítmicamente.
template <typename T>  // binarySearch(list, target);
int binarySearch(const T& container, const typename T::value_type& target) {
    int l = 0;
    int r = container.size() - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (container[mid] == target) {
            return mid; // Elemento encontrado, se devuelve la posición
        }

        if (container[mid] < target) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    return -1; // Elemento no encontrado
}

#endif



*************************************Uso del binarySearch.h*************************************************************
#include "binarySearch.h"

template <typename T>
int binarySearch(const T& container, const typename T::value_type& target);

// más info. https://www.geeksforgeeks.org/binary-search/



**************************************Uso del mergeSort.h***************************************************************
#include <cstddef>
#ifndef MERGESORT_H
#define MERGESORT_H
#include "DoubleLinkedList.h"
#include <iostream>
#include <string>
using namespace std;

// Función para fusionar dos sublistas ordenadas
// Complejidad Temporal: O(n log n)
template <typename T>
void merge(DoubleLinkedList<T>& arr, int left, int mid, int right, char param, int p) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    DoubleLinkedList<T> leftArr;
    DoubleLinkedList<T> rightArr;

    for (int i = 0; i < n1; i++) {
        leftArr.pushBack(arr.getNode(left + i)->data);
    }
    
    for (int j = 0; j < n2; j++) {
        rightArr.pushBack(arr.getNode(mid + 1 + j)->data);
    }

    int i = 0, j = 0, k = left;

    if (param == 'f'){
        while (i < n1 && j < n2) {
            if (leftArr.getNode(i)->data.substr(0, 15) <= rightArr.getNode(j)->data.substr(0, 15)) {
                arr.getNode(k)->data = leftArr.getNode(i)->data;
                i++;
            } else {
                arr.getNode(k)->data = rightArr.getNode(j)->data;
                j++;
            }
            k++;
        }

        // Copiar los elementos restantes de leftArr[], si los hay
        while (i < n1) {
            arr.getNode(k)->data = leftArr.getNode(i)->data;
            i++;
            k++;
        }

        // Copiar los elementos restantes de rightArr[], si los hay
        while (j < n2) {
            arr.getNode(k)->data = rightArr.getNode(j)->data;
            j++;
            k++;
        }
    } else if (param == 'i'){
        while (i < n1 && j < n2) {
            if (leftArr.getNode(i)->data.substr(16, 20) <= rightArr.getNode(j)->data.substr(16, 20)) {
                arr.getNode(k)->data = leftArr.getNode(i)->data;
                i++;
            } else {
                arr.getNode(k)->data = rightArr.getNode(j)->data;
                j++;
            }
            k++;
        }

        // Copiar los elementos restantes de leftArr[], si los hay
        while (i < n1) {
            arr.getNode(k)->data = leftArr.getNode(i)->data;
            i++;
            k++;
        }

        // Copiar los elementos restantes de rightArr[], si los hay
        while (j < n2) {
            arr.getNode(k)->data = rightArr.getNode(j)->data;
            j++;
            k++;
        }
    }
    cout << "\rOrdenando Elementos: " << p; // Barra de progreso
}

// Función principal de mergeSort
// Complejidad Temporal: O(n log n), en cada nivel se realizan O(n) operaciones
template <typename T>
void mergeSort(DoubleLinkedList<T>& arr, int l, int r, char param, int p) {
    if (l < r) {
        int m = l + (r - l) / 2;

        // Ordenar la primera mitad y la segunda mitad
        mergeSort(arr, l, m, param, p+1);
        mergeSort(arr, m + 1, r, param, p+1);

        // Combinar las mitades ordenadas
        merge(arr, l, m, r, param, p);
    }
}

#endif
/*
/*
       =====     =======
  ====|     |===|       |=====
 |                        |
|                          |
|                          |
|                      ,  |
|.   -     =    ==     .-|
 ---  ---- -    - ----- |
   |   =    ===      =  |
   |   =      =      =  |
   |   =      =      =  |
   |   =      =      =  |
   |                 =  |
   |        ....        |   Qué tal chicos? xD
   |  .-;+++++$/++/:,   |
   |:+;;;+   ./    +;;/=|
  $MH;;;$     =     +;;H+
  $MH;;;+   #.;,#   +;;M$
  $MH;;;+     ;     +;;#$
  $MH;;;;+   +;+   +;;H#$
  $MH;;;;;+++;;;+++;;;H#$
  $M#;;;;;H#MHHH##;;;;##$
  $M#H;;;;HM####MH;;;;##$
  $M##H;;H####MM##H;;H##$
  $MM#MHH#H;;;;;;M#H;M##$
   $M####H;;;HMH;;#HH###$
   $M#####M;;##H;;#M###M$
   $MM################M$
    $MMM############MM$
     $$MMMMMMMMMMMMMM$
       $$MMMMMMMMMM$$
         $$$$$$$$$$
*/

/*





*/










//         _          __________                              __
//     _.-(_)._     ."          ".      .--""--.          _.-{__}-._
//   .'________'.   | .--------. |    .'        '.      .:-'`____`'-:.
//  [____________] /` |________| `\  /   .'``'.   \    /_.-"`_  _`"-._\    
//  /  / .\/. \  \|  / / .\/. \ \  ||  .'/.\/.\'.  |  /`   / .\/. \   `\ 
//  |  \__/\__/  |\_/  \__/\__/  \_/|  : |_/\_| ;  |  |    \__/\__/    |
//  \            /  \            /   \ '.\    /.' / .-\                /-.
//  /'._  --  _.'\  /'._  --  _.'\   /'. `'--'` .'\/   '._-.__--__.-_.'   \ 
// /_   `""""`   _\/_   `""""`   _\ /_  `-./\.-'  _\'.    `""""""""`    .'`\ 
//(__/    '|    \ _)_|           |_)_/            \__)|        '       |   |
//  |_____'|_____|   \__________/   |              | `_________'________`;-'
//   '----------'    '----------'   '--------------'`--------------------`