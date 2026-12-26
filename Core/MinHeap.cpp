#include "MinHeap.h"
#include <iostream>
//====================================================================
//costruttore e distruttore
MinHeap::MinHeap(int dim) {
    capacity = dim;
    size = 0;
    heapArray = new HeapNode[capacity];
}

MinHeap::~MinHeap() {
    delete[] heapArray;
}
//====================================================================
// spostamento fra parrent e child
//funzionamento standard conforme al heap binario
// La radice è in posizione 0, quindi il padre di un nodo in posizione i è (i-1)/2
// Il figlio sinistro di un nodo in posizione i è 2*i + 1
// Il figlio destro di un nodo in posizione i è 2*i + 2


int MinHeap::parent(int i) const { return (i - 1) / 2; }
int MinHeap::leftChild(int i) const { return (2 * i) + 1; }
int MinHeap::rightChild(int i) const { return (2 * i) + 2; }

// scambio nodi permette di mantenere la proprietà dell'heap che il nodo padre deve avere priorità minore dei figli
void MinHeap::swapNodes(int i, int j) {
    HeapNode temp = heapArray[i];
    heapArray[i] = heapArray[j];
    heapArray[j] = temp;
}
//=====================================================================

// inserzione che aggiunge un nuovo nodo alla heap
// Dopo heapup ripristina propiretà del heap
void MinHeap::insert(int id, int priority) {
    if (size == capacity) {
        std::cout << "ERRORE: MinHeap pieno!\n";
        return;
    }

    
	//inserzione del nuovo nodo in fondo all'array e poi si fa risalire
    int i = size;
    heapArray[i].id = id;
    heapArray[i].priority = priority;
	size++;

    heapUp(i);
}

void MinHeap::heapUp(int i) {
    // Finché non sono alla radice e la mia priorità è MINORE di quella di mio padre
    while (i != 0 && heapArray[i].priority < heapArray[parent(i)].priority) {
        swapNodes(i, parent(i));
        i = parent(i);
    }
}

//estrarre il nodo con priorità minima
HeapNode MinHeap::extractMin() {
	if (size <= 0) return { -1, -1 }; // Errore se vuoto

    if (size == 1) {
        size--;
        return heapArray[0];
    }




    // Salva il minimo e metti l'ultimo in cima
    HeapNode root = heapArray[0];
    heapArray[0] = heapArray[size - 1];
    size--;

    // Fai sprofondare il nodo per ripristinare le regole dell'heap
    heapDown(0);

    return root;
}




//scendiamo per mantenere proprietà corrette
// Se il nodo corrente è più grande di uno dei suoi figli, scambialo con il più piccolo dei due figli e continua a scendere
//finchè current node>= min(leftChild, rightChild)
void MinHeap::heapDown(int i) {
    int smallest = i;
    int left = leftChild(i);
    int right = rightChild(i);

    // Controlla se il figlio sinistro è più piccolo del nodo corrente
    if (left < size && heapArray[left].priority < heapArray[smallest].priority)
        smallest = left;

    // Controlla se il figlio destro è ancora più piccolo
    if (right < size && heapArray[right].priority < heapArray[smallest].priority)
        smallest = right;

    // Se il più piccolo non è il nodo corrente, scambiali e continua a scender
    if (smallest != i) {
        swapNodes(i, smallest);
        heapDown(smallest);
    }
}
//verifica utile per djikstra
bool MinHeap::isEmpty() const {
    return size == 0;
}