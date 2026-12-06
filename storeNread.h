#ifndef STORENREAD_H
#define STORENREAD_H
    
#include <fstream>
#include <regex>
#include "AVL.h"
#include "DoubleLinkedList.h"

AVL<string> storeNreadAVL(const string& filename);
DoubleLinkedList<string> storeNreadDLL(const string& filename);
DoubleLinkedList<string> storeNreadHash(const string& filename);



#endif
