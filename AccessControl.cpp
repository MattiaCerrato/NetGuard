#include "AccessControl.h"
#include <iostream>
#include <string>
#include "Core/Graph.h"

// creazione utente di default
utente::utente() {

	nome = "SCONOSCIUTO";
	cognome = "SCONOSCIUTO";
	badge = "B_000";       // id a 3 cifre
	clearance = VISITATORE; // livello base
	gender = 'N';           // non specificato

}

utente::utente(std::string n, std::string c, std::string b, PassUtente p, char g) {
	nome = n;
	cognome = c;
	badge = b;
	clearance = p;
	gender = g;
}

AccessControl::AccessControl() {}
AccessControl::~AccessControl() {}

bool AccessControl::AccessConsent(utente& u, int node_id) {

	//metto subito questo controllo all'inizio cosi non devo controllare tutti i case dopo
	//lo staff deve poter entrare dappertutto anche nel server centrale
	if (u.clearance == STAFF) {
		return true;
	}

	switch (node_id) {
	case MAINSERVER:
		// staff
		return false;

	case SPOGLIATOIOMX: {

		if (u.gender == 'N') {
			std::cout << "utente " << u.nome << " " << u.cognome << " non ha un genere predefinito\n";
		}

		//ho deciso che i visitatori non possono usare gli spogliatoi anche se sono maschi
		//devono avere almeno il pass padel o tennis questo per rendere piu interessante la simulazione
		if (u.gender == 'M' && u.clearance != VISITATORE) {
			return true;
		}
		else {
			return false;
		}
	}

	case SPOGLIATOIOFX: {
		if (u.gender == 'N') {
			std::cout << "utente " << u.nome << " " << u.cognome << " non ha un genere predefinito\n";
		}

		//no visitatori come per gli uomimi
		if (u.gender == 'F' && u.clearance != VISITATORE) {
			return true;
		}
		else {
			return false;
		}
	}

	case CAMPO_1: case CAMPO_2: case CAMPO_3: case CAMPO_4:
	case CAMPO_5: case CAMPO_6: case CAMPO_7:case PALESTRA:
		//solo chi gioca a paddle o visitatore non può entrare in palesta o campi tennis
		if (u.clearance >= SOCIOTENNIS) {
			return true;
		}
		return false;

	case PADDEL_8: case PADDEL_9:
		//qui entrano sia quelli del padel che quelli del tennis perche hanno livello piu alto (2 >= 1)
		if (u.clearance >= SOCIOPADEL) {
			return true;
		}
		return false;

	case CANCELLOPRINCIPALE: case GATEPEDONALESDT:
	case GATEPEDONALEVCC: case RISTORANTE:

		//zone comuni del circolo
		//anche chi ha livello 0 (visitatore) puo entrare al ristorante o passare dai cancelli
		if (u.clearance >= VISITATORE) {
			return true;
		}
		return false;

	default:
		//se arriva un id varco sbagliato blocco tutto per sicurezza
		return false;
	}

}

//funzione per decidere chi mettere prima nell'ordinamento
//ho messo <= e >= invece di < e > cosi se due hanno lo stesso cognome o livello restano nell'ordine di prima
bool vienePrima(const utente& a, const utente& b, int criterio) {

	if (criterio == 1) {
		return a.cognome <= b.cognome;
	}
	else if (criterio == 2) {
		return a.nome <= b.nome;
	}
	else if (criterio == 3) {
		return a.badge <= b.badge;
	}
	else {
		//di default ordino per grado piu alto perche nel menu e la prima opzione (3 -> 0)
		return a.clearance >= b.clearance;
	}
}

void AccessControl::merge(utente arr[], int left, int mid, int right, int criterio) {

	int n1 = mid - left + 1;
	int n2 = right - mid;

	//uso new perche non so quanto sono grandi i pezzi dell'array e visual studio non mi fa fare utente L[n1]
	utente* L = new utente[n1];
	utente* R = new utente[n2];

	//copio i dati nei due array di appoggio
	for (int i = 0; i < n1; i++) {
		L[i] = arr[left + i];
	}
	for (int j = 0; j < n2; j++) {
		R[j] = arr[mid + 1 + j];
	}

	int i = 0;
	int j = 0;
	int k = left;

	while (i < n1 && j < n2) {
		if (vienePrima(L[i], R[j], criterio)) {
			arr[k] = L[i];
			i++;
		}
		else {
			arr[k] = R[j];
			j++;
		}
		k++;
	}

	//se rimangono elementi a sinistra li copio tutti dentro
	while (i < n1) {
		arr[k] = L[i];
		i++;
		k++;
	}

	//stessa cosa se avanzano elementi a destra
	while (j < n2) {
		arr[k] = R[j];
		j++;
		k++;
	}

	//li cancello subito se no mi riempiono la memoria
	delete[] L;
	delete[] R;

}

void AccessControl::mergeSortutenti(utente arr[], int left, int right, int criterio) {
	if (left < right) {

		//divido a meta l'array
		int mid = (left + right) / 2;

		//richiamo prima sulla meta sinistra poi su quella destra e alla fine le unisco
		mergeSortutenti(arr, left, mid, criterio);
		mergeSortutenti(arr, mid + 1, right, criterio);
		merge(arr, left, mid, right, criterio);

	}
}