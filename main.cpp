#include <iostream>
#include <string>
#include "Core/HashTable.h" // tabella HASH e funzioni chiave della distribuzione di id
#include "Core/MinHeap.h"// stabilisce movimento nella minheap
int main() {
    HashTable rfid_DB(100);
    std::cout << "Avvio protocolli NetGuard" << std::endl;
    
    std::string bdg_id_attuale = "bdg_001";
    int ingresso = 1;
    long time_std = 1000;
    
    rfid_DB.insert_aggiorna(bdg_id_attuale, time_std, ingresso);
    std::cout << "Stiamo lavorando sull'utente " << bdg_id_attuale << " all'ingresso: " << ingresso << std::endl;
    
    // Dati di clonaggio
    std::string badge_Fasullo = "bdg_001";
    long time_fake = 1005;
    int ingress0_fake = 9;

    // ricerca badge
    HashNode* risultato = rfid_DB.search(badge_Fasullo);

    // Controlliamo se il puntatore non è vuoto (cioè se l'utente esiste)
    if (risultato != nullptr) {
        
        // Per LEGGERE dentro un puntatore in C++, NON si usa il punto, ma la freccia ->
        long tempo_passato = time_fake - risultato->timestamp;
        
        // Confrontiamo il nuovo ingresso con l'ultimo ingresso registrato nel nodo
        if (tempo_passato < 10 && risultato->id_luogo != ingress0_fake) {
            std::cout << "ALLARME: POSSIBILE CLONAGGIO del badge: " << badge_Fasullo << std::endl;
        }
        else { 
            rfid_DB.insert_aggiorna(badge_Fasullo, time_fake, ingress0_fake);
            std::cout << "Accesso regolare per " << badge_Fasullo << std::endl; // Aggiunto ; qui
        }
    }
    // Subito dopo la chiusura dell'if del controllo clonaggio:
std::cout << "DEBUG: Sto per creare il MinHeap..." << std::endl;


// ================================================================
//====================================================================
// TEST MINHEAP
//coda con dimensione 10;
MinHeap heapAlert(10);
std::cout <<"====TEST MINHEAP IN CORSO===="<<std::endl;
std::cout<<"inserimento allarmi con priorita': 25,70,40"<<std::endl;
heapAlert.insert(101,25);//id allarme 101, priorità 50
heapAlert.insert(102,70);//id:102,pr:70
heapAlert.insert(103,40);//id:103,pr:40
std::cout<<"verifica ordimanemnto corretto id: "<<std::endl;
//chiamiamo tante volte quanto il numero di heapAlert id creati
for (int i =0;i<3;i++){
    HeapNode alarme = heapAlert.extractMin();
    std::cout<<"id allarmi estratte: "<<alarme.id;
    std::cout<<"priorita' allarmi estratte; "<<alarme.priority<<std::endl;
}
//verifica corretto funzionamento
    std::cout << "\nPremi un tasto per uscire..." << std::endl;
    std::cin.get();
    return 0;
}