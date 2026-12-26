#pragma once

#include <string>
#include "Core/Graph.h"
#include "Core/HashTable.h"
#include "AccessControl.h"
//file per la gestione e il controllo della infrastruttura
//rende main più pulito
// Permette di escludere un cavo per simulare guasti
void caricaCablaggioTCG(Graph & rete, int guastoA = -1, int guastoB = -1);
// Configura i nodi e i collegamenti fisici del Tennis Club Genova
// Legge il dataset (separato da TAB), alloca database e HashTable.
// Restituisce il numero di utenti caricati (o -1 in caso di errore).
int caricaUtenti(const std::string& nomeFile, utente*& database, HashTable*& rfid_DB);


//simulazione di ambiente(hashTable MergeSort, MinHeap)
void benchmark(int N);