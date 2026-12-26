#include <iostream>
#include <string>
#include "Graph.h"
#include "MinHeap.h"
#include <climits>

//COSTRUTTORE GRAPH
Graph::Graph(int v) {
	//quanti nodi avra in totale la mappa del tennis club
	numNodes = v;

	//creo il vettore dove ogni casella puntera alla lista dei cavi di quel nodo
	adjList = new EdgeNode * [numNodes];
	nomeNodi = new std::string[numNodes];

	//all'inizio stacco tutti i cavi (nullptr) e metto un nome provvisorio per non avere spazzatura in ram
	for (int i = 0; i < numNodes; i++) {
		adjList[i] = nullptr;
		nomeNodi[i] = "SCONOSCIUTO";
	}
}

Graph::~Graph() {
	//giro tutto il grafo casella per casella per demolire le catene di collegamenti senza lasciare roba appesa
	for (int i = 0; i < numNodes; i++) {

		EdgeNode* current = adjList[i];

		//finche il vagone esiste mi salvo l'indirizzo di quello dopo prima di farlo saltare in aria col delete
		while (current != nullptr) {
			EdgeNode* nextNode = current->next;
			delete current;
			current = nextNode;
		}
	}

	// anche i due array principali delete per chiudere tutto il grafo e liberare la memoria
	delete[] adjList;
	delete[] nomeNodi;
}

void Graph::setNomeNodo(int id, std::string nome) {
	//controllo doppio per essere sicuro di non scrivere fuori dall'array se mi passa un numero sballato
	if (id >= 0) {
		if (id < numNodes) {
			nomeNodi[id] = nome;
		}
	}
}

void Graph::addEdge(int src, int dest, int lat) {
	//siccome i cavi di rete vanno in entrambi i versi se tiro un filo da A a B devo metterlo pure da B ad A

	//primo verso: parto da src e vado verso dest
	EdgeNode* src2dest = new EdgeNode();
	src2dest->dest = dest;
	src2dest->latency = lat;
	//lo incastro in testa alla lista spingendo indietro quelli che cerano gia
	src2dest->next = adjList[src];
	adjList[src] = src2dest;

	//secondo verso: faccio la stessa identica trafila al contrario da dest verso src
	EdgeNode* dest2src = new EdgeNode();
	dest2src->dest = src;
	dest2src->latency = lat;
	dest2src->next = adjList[dest];
	adjList[dest] = dest2src;
}

void Graph::printGraph() {
	for (int i = 0; i < numNodes; i++) {
		std::cout << "Nodo {" << nomeNodi[i] << "} connesso a: ";

		EdgeNode* current = adjList[i];

		//se la testa punta al vuoto vuol dire che questo nodo e rimasto isolato dal resto del circolo
		if (current == nullptr) {
			std::cout << "nessun collegamento";
		}
		else {
			//altrimenti salto da un anello all'altro della catena finche non finiscono i vicini
			while (current != nullptr) {
				int indiceVicino = current->dest;
				int costoCavo = current->latency;

				std::cout << "-> " << nomeNodi[indiceVicino]
					<< " (Latenza: " << costoCavo << "ms) ";

				current = current->next;
			}
		}

		std::cout << std::endl;
	}
}

void Graph::dijkstra(int startNode, int endNode) {
	//preparo i tre array di appoggio per segnarmi distanze, passi fatti e nodi gia controllati
	int* dist = new int[numNodes];
	int* prev = new int[numNodes];
	bool* visto = new bool[numNodes];

	for (int i = 0; i < numNodes; i++) {
		dist[i] = INT_MAX; //all'inizio sono tutti lontanissimi (infinito)
		prev[i] = -1;
		visto[i] = false;
	}

	//il nodo da cui parto ha distanza zero da se stesso ovviamente
	dist[startNode] = 0;

	//uso il minheap per pescare sempre il nodo piu vicino senza dovermi girare tutto l'array a mano ogni volta
	MinHeap coda(numNodes);
	coda.insert(startNode, 0);

	while (coda.isEmpty() == false) {
		//tiro fuori dalla cima del mucchio quello che costa meno raggiungere
		HeapNode attuale = coda.extractMin();
		int id_nodo_attuale = attuale.id;
		visto[id_nodo_attuale] = true;

		//prendo la lista di tutti i cavi che partono da questo nodo e inizio a esplorarli
		EdgeNode* vicino = adjList[id_nodo_attuale];

		while (vicino != nullptr) {
			int destinazione = vicino->dest;
			int pesoArco = vicino->latency;

			//sommo la strada fatta fin qui con la latenza di questo singolo cavo
			int nuovaDistanza = dist[id_nodo_attuale] + pesoArco;

			//se passando da qui ci metto meno rispetto alla strada vecchia allora aggiorno tutto
			if (nuovaDistanza < dist[destinazione]) {
				dist[destinazione] = nuovaDistanza;
				//mi segno da dove sono arrivato cosi poi posso ricostruire la strada al contrario
				prev[destinazione] = id_nodo_attuale;
				coda.insert(destinazione, nuovaDistanza);
			}

			//passo al cavo successivo collegato a questo nodo
			vicino = vicino->next;
		}

	}

	//controllo se alla fine il nodo di arrivo e rimasto a infinito (vuol dire che hanno tranciato tutti i cavi per arrivarci)
	if (dist[endNode] == INT_MAX) {
		std::cout << "\n[ALLARME] Destinazione irraggiungibile! Cavi di rete interrotti." << std::endl;
	}
	else {
		std::cout << "\n[ROUTING] Percorso piu veloce trovato. Latenza totale: " << dist[endNode] << "ms" << std::endl;
		std::cout << "Rotta a ritroso (Destinazione -> Sorgente): ";

		//parto dal fondo e torno indietro come un gambero seguendo le briciole lasciate dentro prev[]
		int step = endNode;
		while (step != -1) {
			std::cout << "[" << nomeNodi[step] << "]";
			step = prev[step];

			if (step != -1) {
				std::cout << " <- ";
			}
		}
		std::cout << std::endl;
	}

	//pulisco i tre array temporanei per non saturare la memoria ogni volta che lancio un calcolo
	delete[] dist;
	delete[] prev;
	delete[] visto;
}