#pragma once // sono al corrente di usare sia ifdef che pragma once(sono passato da VSC a VS nel mentre del progetto
#include <string>
#include <climits>//serve per calcolare una lattenza enorme(inf per cavo rotto)

enum TCG_Nodes
{
	//TCG = tennis club genova struttura che userò da esempio per gestire i graph e il sistema totale.
	MAINSERVER = 0,// SEGRETERIA
	CAMPO_1 = 1,
	CAMPO_2 = 2,
	CAMPO_3 = 3,
	CAMPO_4 = 4,
	CAMPO_5 = 5,
	CAMPO_6 = 6,
	CAMPO_7 = 7,
	PADDEL_8 =8,
	PADDEL_9 =9,
	CANCELLOPRINCIPALE =10 ,//VIALE SAULI
	GATEPEDONALESDT = 11,//SDT SALITA DELLA TOSSE
	GATEPEDONALEVCC =12,//VIA CARCASSI
	RISTORANTE= 13,
	SPOGLIATOIOMX=14,
	SPOGLIATOIOFX=15,
	PALESTRA =16,
	NUM_NODI = 17
	
};
// Array di supporto per associare gli enum alle stringhe stampabili
const std::string NOMI_NODI[] = {
	"MAINSERVER", "CAMPO_1", "CAMPO_2", "CAMPO_3",
	"CAMPO_4", "CAMPO_5", "CAMPO_6", "CAMPO_7",
	"PADDEL_8", "PADDEL_9", "CANCELLOPRINCIPALE",
	"GATEPEDONALESDT", "GATEPEDONALEVCC", "RISTORANTE",
	"SPOGLIATOIOMX", "SPOGLIATOIOFX","PALESTRA"
};
struct EdgeNode { //identifica la struttura dell'arco
	//indice nodo destinazione
	int dest;

	/* latenza del cavo:
	   1) nel contesto di routing la latenza identifica il costo del collegamento
	   2) negli algoritmi di routing rende facile il ritrovo del percorso minimo
	   3) gli standard IEEE (ethernet e bridging) la latenza crea colli
		  di bottiglia ed è cruciale per i Quality of Services (QoS) */
	int latency;

	//puntatore al prossimo collegamento 
	EdgeNode* next;
};

class Graph
{
public:
	Graph(int v);
	~Graph();
	void addEdge(int src, int dest, int lat);
	void setNomeNodo(int id, std::string nome);
	void printGraph();
	void dijkstra(int startNode, int endNode);//alg di djikstra
	
private:
	int numNodes; //totale dei nodi
	EdgeNode** adjList; //array dinamico di puntatori

	//esce a video il nome piuttosto che il valore di enum 
	std::string* nomeNodi;
};

