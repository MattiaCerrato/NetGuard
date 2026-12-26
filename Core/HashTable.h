#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include <string>

// Nodo lista concat
//=====================================================================
struct HashNode {
    std::string bdg_id;// id del badge rfid/utente
    long timestamp;// orario dell'ultimo accesso
    int id_luogo;// luogo dell'ultimo accesso
    HashNode* next;// elemento prossimo in caso di collisione
};
//=====================================================================



class HashTable {
private:
    HashNode** table;
    int dim_tab;// dimensione della tabella (m)
    int tot_elementi;// numero elementi inseriti (n)
    
// Funzione hash interna
    int hash_function(const std::string& k);

public:
// Costruttore unico parametro dimensione tabella
    HashTable(int dim);
    
// Distruttore
    ~HashTable();
    
// Inserisce o aggiorna la tabella
    void insert_aggiorna(std::string bdg, long time, int loc);
    
// Ricerca basata sul badges
    HashNode* search(std::string badge);
    
// Aiuta a monitorare la tabella (Fattore di carico)
    float getLoadFactor();
}; 

#endif