#ifndef CODEDCRYPTOR_H
#define CODEDCRYPTOR_H
#include "AVL.h"
#include "DoubleLinkedList.h"
#include "SHA256.h"

void codeDcryptor(DoubleLinkedList<string>& incidentsDLL, AVL<string>& incidentsAVL, char param);

#endif