#ifndef READNSTORE_H
#define READNSTORE_H
#include "AVL.h"
#include "DoubleLinkedList.h"
#include "SHA256.h"

void readNstoreDLL(DoubleLinkedList<string>& incidentsAVL, const string& filename);
void readNstoreAVL(AVL<string>& incidents, const string& filename);

#endif