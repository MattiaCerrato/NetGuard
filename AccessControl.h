#pragma once
#include <string>

// CREIAMO UNA GERARCHIA DI PERMESSI ED ACCESSI
enum PassUtente {
	VISITATORE = 0, // ACCESSO: RISTORANTE E CANCELLO PRINCIPALE
	SOCIOPADEL = 1, // VISITATORE + PADEL + SPOGLIATOIO (IN BASE AL SESSO)
	SOCIOTENNIS = 2,// 
	STAFF = 3       // ACCESSO TOTALE
};

// GESTIONE DATI singolo utente
struct utente {
	utente();
	utente(std::string n, std::string c, std::string b, PassUtente p, char g);
	~utente() = default;
	std::string nome;
	std::string cognome;
	std::string badge;      // id RFID
	PassUtente clearance;   // livello di autorizzazione
	char gender;            // 'M' o 'F' o 'N' non specificato
};

class AccessControl {
public:
	AccessControl();
	~AccessControl();
	bool AccessConsent(utente& u, int node_id);

	// dichiar con array di utenti
	void mergeSortutenti(utente arr[], int left, int right,int criterio =0);

private:
	//= a merge sort utenti però non è ricorsivo 
	void merge(utente arr[], int left, int mid, int right,int criterio=0);
};