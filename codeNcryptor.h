#ifndef CODENCRYPTOR_H
#define CODENCRYPTOR_H
#include <sstream>
#include "DoubleLinkedList.h"
#include "AVL.h"
#include "readNstore.h"


void codeNcryptor(DoubleLinkedList<string>& incidents, AVL<string>& incidentsAVL, DoubleLinkedList<string>& ips, char param);
string formatString(const string& str);

#endif