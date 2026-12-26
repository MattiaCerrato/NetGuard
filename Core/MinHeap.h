#ifndef MINHEAP_H
#define MINHEAP_H

/* 
minheap(parente sempre il minore)
ogni elemento del heap salva: 
id(numero del nodo o del pacchetto)
un livelloo di priorità
*/
struct HeapNode
{
 int id; //id del nodo
 int priority; // identifica la priorità di 
               // un evento su un'altro nella heap
};

class MinHeap{
private:
HeapNode* heapArray;
int capacity;//dimensione massima array
int size; // numero di elementi interni
//funzioni di priorità
int parent(int i) const;
int leftChild(int i) const;
int rightChild (int i) const;
void heapUp(int i);
void heapDown(int i);
void swapNodes(int i, int j);
public:
//costruttore
MinHeap(int dim);
//distruttore
~MinHeap();
//funzione di inserzione
void insert(int id, int priority);
//funzione di estrazione
HeapNode extractMin();
//funzione di verifica se la heap è vuota(heap vuota =true)
bool isEmpty() const;

};








#endif