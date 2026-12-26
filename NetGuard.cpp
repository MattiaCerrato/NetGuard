#include <iostream>
#include <string>
#include "Core/MinHeap.h"
#include "controlEngine.h"


//GESTIONE INFRASTRUTTURA NETGUARD (TENNIS CLUB GENOVA)


int main() {

    //================================================================
    // 1. CARICAMENTO DATI E STRUTTURE INIZIALI
    //================================================================


    utente* database = nullptr;
    HashTable* rfid_DB = nullptr;

    int numUtenti = caricaUtenti("dataset.txt", database, rfid_DB);
    if (numUtenti <= 0) {
        std::cout << "Errore caricamento file utenti, chiudo tutto." << std::endl;
        return -1;
    }

    AccessControl sicurezza;
    MinHeap heapAlert(50);

    // carico la mappa normale del circolo senza cavi rotti (-1, -1)
    Graph reteIntegra(NUM_NODI);
    caricaCablaggioTCG(reteIntegra);

    std::cout << "Sistema avviato. Utenti in memoria: " << numUtenti << std::endl;

    //================================================================
    // 2. CICLO PRINCIPALE E MENU
    //================================================================
    int scelta = -1;
    do {
        std::cout << "\n=========================================" << std::endl;
        std::cout << "       Tennis Club Genova 1893 Netguard    " << std::endl;
        std::cout << "=========================================" << std::endl;
        std::cout << "1. Simula passaggio badge e controllo clonazione(hash table)" << std::endl;
        std::cout << "2. Calcola percorso di rete e simula guasto cavo(djikstra)" << std::endl;
        std::cout << "3. Visualizza e ordina utenti (merge sort)" << std::endl;
        std::cout << "4. Gestisci prossimo allarme in coda(Min heap)" << std::endl;
        std::cout << "5. Test prestazioni strutture dati(benchmark)" << std::endl;
        std::cout << "0. Esci" << std::endl;
        std::cout << "-----------------------------------------" << std::endl;
        std::cout << "Inserisci scelta: ";
        std::cin >> scelta;

        switch (scelta) {

            //============================================================
            // CASO 1: ACCESSO VARCO + CONTROLLO RFID
            //============================================================
        case 1: {
            std::string bdg;
            int varco;
            long timestamp;

            std::cout << "Inserisci Badge (es. B_001 fino a B_150): ";
            std::cin >> bdg;

            std::cout << "ID Varchi disponibili:" << std::endl;
            std::cout << "0=MAINSERVER, 1=CAMPO_1, 2=CAMPO_2, 3=CAMPO_3, 4=CAMPO_4, 5=CAMPO_5, 6=CAMPO_6, 7=CAMPO_7, 8=PADDEL_8" << std::endl;
            std::cout << "9=PADDEL_9, 10=CANCELLOPRINCIPALE, 11=GATEPEDONALESDT, 12=GATEPEDONALEVCC, 13=RISTORANTE, 14=SPOGLIATOIOMX, 15=SPOGLIATOIOFX, 16=PALESTRA" << std::endl;
            std::cout << "Inserisci ID gate: ";
            std::cin >> varco;

            std::cout << "Inserisci timestamp attuale (partenza da 1000): ";
            std::cin >> timestamp;

            // giro tutto l'array finche non trovo il badge corrispondente
            int pos = -1;
            bool trovato = false;
            for (int i = 0; i < numUtenti; i++) {
                if (database[i].badge == bdg) {
                    pos = i;
                    trovato = true;
                    break;
                }
            }

            if (trovato == false || pos == -1) {
                std::cout << "[!ERRORE!] Badge inesistente nel sistema." << std::endl;
                heapAlert.insert(-1, 10);
                break;
            }

            // converto l'enum in testo per stamparlo leggibile a schermo
            std::string nomePass = "SCONOSCIUTO";
            if (database[pos].clearance == VISITATORE) {
                nomePass = "VISITATORE";
            }
            else if (database[pos].clearance == SOCIOPADEL) {
                nomePass = "SOCIOPADEL";
            }
            else if (database[pos].clearance == SOCIOTENNIS) {
                nomePass = "SOCIOTENNIS";
            }
            else if (database[pos].clearance == STAFF) {
                nomePass = "STAFF";
            }

            std::cout << "Utente: " << database[pos].nome << " " << database[pos].cognome << " [" << nomePass << "]" << std::endl;

            // verifica dei permessi sul varco scelto
            bool permesso = sicurezza.AccessConsent(database[pos], varco);
            if (permesso == true) {
                std::cout << "Esito-> ACCESSO CONSENTITO" << std::endl;
            }
            else {
                std::cout << "Esito-> ACCESSO NEGATO" << std::endl;
                heapAlert.insert(pos, 10);
                std::cout << "[LOG] Tentativo respinto salvato in coda (priorita 10)" << std::endl;
            }

            // controllo nella hash table se lo stesso badge e passato altrove troppo in fretta
            HashNode* res = rfid_DB->search(bdg);
            if (res != nullptr) {
                long differenzaTempo = timestamp - res->timestamp;
                bool varcoDiverso = (res->id_luogo != varco);

                if (differenzaTempo < 10 && varcoDiverso == true) {
                    std::cout << "[ALLARME] POSSIBILE CLONAZIONE BADGE! Segnalato con priorita massima." << std::endl;
                    heapAlert.insert(pos, 1);
                }
                else {
                    rfid_DB->insert_aggiorna(bdg, timestamp, varco);
                    std::cout << "[RFID] Ultima posizione aggiornata nel registro." << std::endl;
                }
            }
            break;
        }

              //============================================================
              // CASO 2: ROUTING RETE E SIMULAZIONE CAVO TRANCIATO
              //============================================================
        case 2: {
            int start, end, guastoA, guastoB;

            std::cout << "Nodo partenza (0 - " << NUM_NODI - 1 << "): ";
            std::cin >> start;
            if (start < 0 || start >= NUM_NODI) {
                std::cout << "[!ERRORE!] Nodo partenza fuori range." << std::endl;
                break;
            }
            std::cout << "Partenza selezionata: " << NOMI_NODI[start] << std::endl;

            std::cout << "Nodo arrivo (0 - " << NUM_NODI - 1 << "): ";
            std::cin >> end;
            if (end < 0 || end >= NUM_NODI) {
                std::cout << "[!ERRORE!] Nodo arrivo fuori range." << std::endl;
                break;
            }
            std::cout << "Arrivo selezionato: " << NOMI_NODI[end] << std::endl;

            std::cout << "Vuoi simulare un cavo tranciato? (metti -1 e -1 per lasciare tutto integro)" << std::endl;
            std::cout << "Primo nodo del cavo: ";
            std::cin >> guastoA;
            std::cout << "Secondo nodo del cavo: ";
            std::cin >> guastoB;

            std::cout << "\n--- CALCOLO SU RETE NORMALE ---";
            reteIntegra.dijkstra(start, end);

            // controllo che entrambi i nodi del guasto siano validi prima di ricostruire il grafo
            bool cavoValido = false;
            if (guastoA >= 0 && guastoA < NUM_NODI) {
                if (guastoB >= 0 && guastoB < NUM_NODI) {
                    cavoValido = true;
                }
            }

            if (cavoValido == true) {
                Graph reteGuasta(NUM_NODI);
                caricaCablaggioTCG(reteGuasta, guastoA, guastoB);

                std::cout << "\n--- CALCOLO CON CAVO " << NOMI_NODI[guastoA] << " <-> " << NOMI_NODI[guastoB] << " ROTTO ---";
                reteGuasta.dijkstra(start, end);
            }
            else {
                std::cout << "[INFO] Nessuna interruzione simulata." << std::endl;
            }
            break;
        }

              //============================================================
              // CASO 3: ORDINAMENTO UTENTI
              //============================================================
        case 3: {
            int topN, criterio;

            std::cout << "Come vuoi ordinare la lista?" << std::endl;
            std::cout << "0 - Livello di accesso (dal piu alto al piu basso)" << std::endl;
            std::cout << "1 - Cognome (A-Z)" << std::endl;
            std::cout << "2 - Nome (A-Z)" << std::endl;
            std::cout << "3 - Codice Badge" << std::endl;
            std::cout << "Scelta: ";
            std::cin >> criterio;

            std::cout << "Quanti utenti vuoi stampare a video? ";
            std::cin >> topN;

            // sistemo il numero se l'utente mette valori troppo alti o negativi
            if (topN > numUtenti) {
                topN = numUtenti;
            }
            if (topN < 1) {
                topN = 1;
            }

            sicurezza.mergeSortutenti(database, 0, numUtenti - 1, criterio);

            std::cout << "\n--- ELENCO ORDINATO ---" << std::endl;
            for (int i = 0; i < topN; i++) {
                std::cout << i + 1 << ") [" << database[i].badge << "] "
                    << database[i].cognome << " " << database[i].nome
                    << " -> Clearance: " << database[i].clearance << std::endl;
            }
            break;
        }

              //============================================================
              // CASO 4: ESTRAZIONE ALLARMI PER PRIORITA
              //============================================================
        case 4: {
            if (heapAlert.isEmpty() == true) {
                std::cout << "[CODA ALLARMI] Tutto tranquillo, nessuna segnalazione in attesa." << std::endl;
            }
            else {
                HeapNode urgente = heapAlert.extractMin();
                std::cout << "[ALLARME PRESO IN CARICO] Indice utente: " << urgente.id
                    << " | Livello gravita: " << urgente.priority << std::endl;
            }
            break;
        }

              //============================================================
              // CASO 5: BENCHMARK VELOCITA
              //============================================================
        case 5: {
            int n;
            std::cout << "Quanti elementi vuoi generare per il test (es. 1000, 10000, 50000)? ";
            std::cin >> n;
            if (n > 0) {
                benchmark(n);
            }
            else {
                std::cout << "Inserisci un numero positivo." << std::endl;
            }
            break;
        }

              //============================================================
              // USCITA
              //============================================================
        case 0:
            std::cout << "Chiusura programma in corso..." << std::endl;
            break;

        default:
            std::cout << "Opzione non riconosciuta, riprova." << std::endl;
            break;
        }

    } while (scelta != 0);

    //================================================================
    // 3. LIBERAZIONE MEMORIA PRIMA DI CHIUDERE
    //================================================================
    delete[] database;
    delete rfid_DB;

    return 0;
}