#include "HashTable.h"

//COSTRUTTORE
HashTable::HashTable(int dim) {
    dim_tab = dim;tot_elementi = 0;
    table = new HashNode*[dim_tab]; // Crezione array di puntatori
    
    // controllo che tabella sia vuota all'inizio
    for (int i = 0; i < dim_tab; i++)
    {

        table[i] = nullptr;
    }
}

//DISTRUTTORE
HashTable::~HashTable() {
    for (int i = 0; i < dim_tab; i++) {
        HashNode* nodo_corrente = table[i];
        // DISTRUZIONE DI NODI FINCHE PRESENTI NELLA TABELLA
        
        
        while (nodo_corrente != nullptr) {
            
            HashNode* nodo_da_cancellare = nodo_corrente;
           
            nodo_corrente = nodo_corrente->next;
           
            delete nodo_da_cancellare; 
        }
    }
    delete[] table; // DISTRUZZIONE TABELLA
}

// trasformazione stringa--> numero 
int HashTable::hash_function(const std::string& k) {
    long hash = 0;
    for (char lettera : k) {
        hash = hash + lettera;//sommiamo il coidce ascii al hash 
    }
    return hash % dim_tab; // assicura che numero sia < a tabella
}

// GESTORE COLLISIONE SU INSERIMENTO
void HashTable::insert_aggiorna(std::string bdg, long time, int loc) {
    int index = hash_function(bdg);
    HashNode* corrente_N = table[index];

    // Cerca se l'utente esiste già per aggiornarlo(sfruttiamo O(1))
    while (corrente_N != nullptr) {
        if (corrente_N->bdg_id == bdg) {
            corrente_N->timestamp = time;
            corrente_N->id_luogo = loc;
            return;
        }
        corrente_N = corrente_N->next;
    }

    // Se non esiste, crea un nuovo nodo e lo mette in testa alla lista
    HashNode* nuovo_N = new HashNode;
    nuovo_N->bdg_id = bdg;
    nuovo_N->timestamp = time;
    nuovo_N->id_luogo = loc;
    nuovo_N->next = table[index];
    
    table[index] = nuovo_N;
    tot_elementi++;
}

//Trova l'utente per controllare se sta clonando il badge
//cerca un badge specifico, punta al "cassetto", calcola indice hash,scorre finche non lo trova.
HashNode* HashTable::search(std::string badge) {
    int index = hash_function(badge);
    HashNode* nodo_corrente = table[index];

    while (nodo_corrente != nullptr) {// se nel nodo corrente il bdg_id == badge che stiamo cerando manda id nodo 
        if (nodo_corrente->bdg_id == badge) {
            return nodo_corrente; 
        }
        nodo_corrente = nodo_corrente->next; // se non è nel nodo corrente passa al prox
    }
    return nullptr;// se assente return nullptr(return 0)
}

//calcolo fattore di carico
float HashTable::getLoadFactor() {
float elementi = tot_elementi;
float capacita = dim_tab;
//risultato
float result = elementi/ capacita;

return result;

}