# NetGuard — Tennis Club Genova (TCG 1893)

Simulatore modulare in **C++** per la gestione integrata della sicurezza fisica, del controllo accessi e della resilienza dell'infrastruttura di rete del **Tennis Club Genova** (struttura modellata come un grafo pesato a 17 nodi).

Progetto realizzato per il corso di **Progettazione e Analisi di Algoritmi**.

---

## Funzionalità principali

* **Controllo Accessi & Anti-Clonaggio RFID (`AccessControl` + `HashTable`)**
  * Gestione di una gerarchia di permessi (`VISITATORE`, `SOCIOPADEL`, `SOCIOTENNIS`, `STAFF`) con regole specifiche per genere sugli spogliatoi e accesso esclusivo al `MAINSERVER`.
  * Ricerca e aggiornamento della posizione dei badge in tempo medio **$O(1)$** tramite **Hash Table con Separate Chaining** (fattore di carico $\alpha = 0.5$ e funzione hash **DJB2**).
  * Rilevamento automatico di **clonazione RFID**: se lo stesso badge viene rilevato in due varchi diversi a distanza di meno di `10` secondi, viene generato un allarme critico.

* **Gestione Priorità Allarmi (`MinHeap`)**
  * Coda di priorità implementata su array contiguo senza puntatori per massimizzare la località di cache.
  * Operazioni di inserimento (`heapUp`) ed estrazione (`heapDown`) in **$O(\log N)$**, con urgenza inversamente proporzionale al valore numerico (`1` = allarme critico di clonazione, `10` = accesso negato ordinario).

* **Routing Resiliente e Tolleranza ai Guasti (`Graph` + Dijkstra)**
  * Topologia di rete modellata con **liste di adiacenza pesate** ($\Theta(V + E)$), dove `1` lunghezza di campo ($\approx 24\text{ m}$) corrisponde a `1 ms` di latenza.
  * Algoritmo di **Dijkstra** ottimizzato con `MinHeap` ($O((V + E)\log V)$) per calcolare il percorso a minima latenza tra due nodi.
  * Simulazione dinamica di **guasti sui cavi**: permette di escludere un arco specifico a scelta e confrontare il percorso su rete integra rispetto alla deviazione sull'anello di ridondanza (o rilevare l'isolamento di un nodo foglia).

* **Ordinamento Anagrafica (`Merge Sort`)**
  * Implementazione del **Merge Sort** stabile ($O(N \log N)$ garantito in tutti i casi, Caso 2 del Teorema Master) per l'ordinamento multi-criterio degli utenti:
    * Gerarchia (`clearance` decrescente)
    * Cognome (`A -> Z`)
    * Nome (`A -> Z`)
    * Badge (`B_001 -> B_150`)

* **Benchmark e Profilazione (`<chrono>`)**
  * Modulo di test integrato per verificare empiricamente la scalabilità delle strutture dati su input crescenti (`1.000`, `10.000`, `100.000` record): inserimento e ricerca nella `HashTable`, `MergeSort` e ciclo `insert` + `extractMin` del `MinHeap`.

---

## Struttura del progetto

* `main.cpp` — Menu interattivo CLI per testare varchi, routing Dijkstra, ordinamento utenti, estrazione allarmi e benchmark.
* `controlEngine.h / .cpp` — Caricamento cablaggio del grafo (`caricaCablaggioTCG`), parsing del dataset TSV (`caricaUtenti`) e funzione `benchmark(int N)`.
* `AccessControl.h / .cpp` — Definizione struttura `utente`, logica dei permessi (`AccessConsent`) e `mergeSortutenti` multi-criterio.
* `Core/Graph.h / .cpp` — Grafo a liste di adiacenza e algoritmo di Dijkstra.
* `Core/HashTable.h / .cpp` — Hash Table con Separate Chaining.
* `Core/MinHeap.h / .cpp` — Min-Heap binario su array.
* `dataset.txt` — Anagrafica utenti in formato TSV (`badge`, `nome`, `cognome`, `clearance`, `gender`).

---

## Compilazione ed esecuzione

```bash
g++ -std=c++17 main.cpp controlEngine.cpp AccessControl.cpp Core/Graph.cpp Core/HashTable.cpp Core/MinHeap.cpp -o netguard
./netguard
