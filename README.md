## Compilado en Windows [mingw64 msys2 Build](https://www.msys2.org/news/#2026-10-24-mingw64-deprecation-update)  con el compilador `g++`.

Msys2 mingw64 está _Obsoleto_, en su lugar, cosiderar [Ambiente UCRT64](https://www.msys2.org/docs/environments/).
| Archivo | Descripción |
|---------|-------------|
| `DiseñoPrototipo.txt`, `PrototipoDelPrograma.cpp` | Primera versión del programa |
| `storeNread.h`, `storeNread.cpp` | Módulo que lee las *incidencias* (expresiones regulares) del archivo de texto `bitácora.txt` en disco y las almacena en memoria utilizando una Estructura de Datos. |
| `readNstore.h`, `readNstore.cpp` | Módulo que lee de la memoria (usando una Estructura de Datos) las expresiones regulares (*incidencias*) y las escribe en un archivo de texto (en disco) después de ordenar. |
| `codeNcryptor.h`, `codeNcryptor.cpp` | Módulo que -antes de ordenar- añade caracteres al archivo para que los elementos de las expresiones regulares queden alineados y la lectura sea uniforme. |
| `codeDcryptor.h`, `codeDcryptor.cpp` | Módulo que -después de ordenar- elimina los caracteres agregados al archivo para que los elementos de las expresiones regulares queden como estaban originalmente. |
| `mergeSort.h` | Algoritmo de ordenamiento. Para esto consideramos *Counting Sort* en las partes repetidas de las *incidencias* (en conjunto con *Merge Sort* antes de implementar la tabla hash), pero implicaba una implementación extra. |
| `SHA256.h`, `SHA256.cpp` | Algoritmo de *hashing* utilizado para generar el hash de las claves en la *Tabla Hash*. |
| `AVL.h`, `queue2.h`, `DoubleLinkedList.h`, `hashTable.h`| Estructuras de datos (Plantillas de Clase) |
| `nodeT.h` | Clase nodo (Plantilla de Clase) |
| `OrdenamientoPlus.cpp` | Archivo principal del proyecto. |
| `bitácora.txt` | Archivo de texto codificado con UTF-8 que contiene las *incidencias* o *expresiones regulares* |
