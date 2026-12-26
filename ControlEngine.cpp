#include "controlEngine.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include "Core/MinHeap.h"

//controlla se il cavo tra a e b e quello rotto in tutte e due le direzzioni
bool cavoRotto(int a, int b, int gA, int gB) {
    if ((a == gA && b == gB) || (a == gB && b == gA)) {
        return true;
    }
    return false;
}

//aggiunge l'arco solo se nn e stato tranciato
void collega(Graph& g, int a, int b, int peso, int gA, int gB) {
    if (!cavoRotto(a, b, gA, gB)) {
        g.addEdge(a, b, peso);
    }
}

void caricaCablaggioTCG(Graph& rete, int guastoA, int guastoB) {
    for (int i = 0; i < NUM_NODI; i++) {
        rete.setNomeNodo(i, NOMI_NODI[i]);
    }

    //segreteria
    collega(rete, MAINSERVER, RISTORANTE, 1, guastoA, guastoB);
    collega(rete, MAINSERVER, CANCELLOPRINCIPALE, 2, guastoA, guastoB);
    collega(rete, MAINSERVER, CAMPO_1, 3, guastoA, guastoB);
    collega(rete, MAINSERVER, CAMPO_7, 2, guastoA, guastoB);
    collega(rete, MAINSERVER, PADDEL_8, 3, guastoA, guastoB);

    //zona campi ovest e palestra
    collega(rete, CAMPO_1, PALESTRA, 1, guastoA, guastoB);
    collega(rete, CAMPO_1, CAMPO_2, 1, guastoA, guastoB);
    collega(rete, CAMPO_2, CAMPO_3, 1, guastoA, guastoB);
    collega(rete, CAMPO_1, SPOGLIATOIOFX, 1, guastoA, guastoB);
    collega(rete, SPOGLIATOIOFX, GATEPEDONALESDT, 2, guastoA, guastoB);

    //campi sopra e spogliatoi
    collega(rete, CAMPO_4, CAMPO_5, 1, guastoA, guastoB);
    collega(rete, CAMPO_5, CAMPO_6, 1, guastoA, guastoB);
    collega(rete, CAMPO_4, GATEPEDONALESDT, 3, guastoA, guastoB);
    collega(rete, RISTORANTE, SPOGLIATOIOMX, 1, guastoA, guastoB);

    //padel e uscita carcassi
    collega(rete, PADDEL_8, PADDEL_9, 1, guastoA, guastoB);
    collega(rete, PADDEL_9, CAMPO_7, 2, guastoA, guastoB);
    collega(rete, CAMPO_7, GATEPEDONALEVCC, 2, guastoA, guastoB);

    //cavi extra per non lasciare nodi isolati se si rompe qualocsa
    collega(rete, CAMPO_1, CAMPO_4, 3, guastoA, guastoB);
    collega(rete, PALESTRA, SPOGLIATOIOMX, 2, guastoA, guastoB);
    collega(rete, PALESTRA, MAINSERVER, 3, guastoA, guastoB);
    collega(rete, RISTORANTE, CAMPO_4, 2, guastoA, guastoB);
}

int caricaUtenti(const std::string& nomeFile, utente*& database, HashTable*& rfid_DB) {
    std::ifstream fileConta(nomeFile);
    if (!fileConta.is_open()) {
        std::cout << "[ERRORE] Non riesco ad aprire " << nomeFile << "\n";
        return -1;
    }

    //prima giro il file per capire quanti uteti ci sono
    int numUtenti = 0;
    std::string riga;
    while (std::getline(fileConta, riga)) {
        if (!riga.empty()) numUtenti++;
    }
    fileConta.close();

    if (numUtenti == 0) {
        std::cout << "File vuoto!\n";
        return 0;
    }

    database = new utente[numUtenti];
    rfid_DB = new HashTable(numUtenti * 2); //doppio della grandezza cosi evita collisioni

    std::ifstream fileUtenti(nomeFile);
    int idx = 0;

    while (std::getline(fileUtenti, riga) && idx < numUtenti) {
        if (riga.empty()) continue;

        std::stringstream ss(riga);
        std::string badge, nome, cognome, clearanceStr, genderStr;

        //divido la riga usando il tab
        std::getline(ss, badge, '\t');
        std::getline(ss, nome, '\t');
        std::getline(ss, cognome, '\t');
        std::getline(ss, clearanceStr, '\t');
        std::getline(ss, genderStr, '\t');

        PassUtente ruolo = (PassUtente)std::stoi(clearanceStr);
        char sesso = 'N';
        if (!genderStr.empty()) {
            sesso = genderStr[0];
        }

        database[idx] = utente(nome, cognome, badge, ruolo, sesso);
        rfid_DB->insert_aggiorna(badge, 1000, CANCELLOPRINCIPALE);//li metto tutti al cancello all'inizio
        idx++;
    }
    fileUtenti.close();

    return idx;
}

void benchmark(int N) {
    //creo utenti finti per fare i test di velocita
    utente* benchUtenti = new utente[N];
    for (int i = 0; i < N; i++) {
        std::string bdg = "B_" + std::to_string(i);
        PassUtente ruolo;
        int resto = i % 4;
        if (resto == 0) ruolo = VISITATORE;
        else if (resto == 1) ruolo = SOCIOPADEL;
        else if (resto == 2) ruolo = SOCIOTENNIS;
        else ruolo = STAFF;

		char sesso = (i % 2 == 0) ? 'M' : 'F'; //alterno il sesso per variare il data pool
        benchUtenti[i] = utente("utente", "test", bdg, ruolo, sesso);
    }

    HashTable BenchHash(N * 2);
    AccessControl benchAC;
    MinHeap benchHeap(N);

    //test inserimento hash
    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        BenchHash.insert_aggiorna(benchUtenti[i].badge, 1000 + i, CANCELLOPRINCIPALE);
    }
    auto t2 = std::chrono::high_resolution_clock::now();
    auto tempoHashIns = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    //test ricerca 1000 volte in microsecndi
    auto t3 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) {
        BenchHash.search("B_" + std::to_string((i * 7) % N));
    }
    auto t4 = std::chrono::high_resolution_clock::now();
    auto tempoHashSearch = std::chrono::duration_cast<std::chrono::microseconds>(t4 - t3).count();

    //test mergesort
    auto t5 = std::chrono::high_resolution_clock::now();
    benchAC.mergeSortutenti(benchUtenti, 0, N - 1);
    auto t6 = std::chrono::high_resolution_clock::now();
    auto tempoMerge = std::chrono::duration_cast<std::chrono::microseconds>(t6 - t5).count();

    //test heap inserisco e poi estraggo tutto
    auto t7 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) benchHeap.insert(i, (i * 37) % 1000);
    for (int i = 0; i < N; i++) benchHeap.extractMin();
    auto t8 = std::chrono::high_resolution_clock::now();
    auto tempoHeap = std::chrono::duration_cast<std::chrono::microseconds>(t8 - t7).count();

    std::cout << "N = " << N
        << " | Hash Ins: " << tempoHashIns / 1000.0 << " ms"
        << " | 1k Search: " << tempoHashSearch << " us"
        << " | MergeSort: " << tempoMerge / 1000.0 << " ms"
        << " | MinHeap: " << tempoHeap / 1000.0 << " ms\n";

    delete[] benchUtenti;//ricordarsi di cancelare per non saturare la ram
}