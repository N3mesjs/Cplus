/*
Definire un template di classe albero<T> i cui oggetti rappresentano
un albero 3-ario dove i nodi memorizzano dei valori di tipo T ed hanno
3 figli (invece dei 2 figli di un usuale albero binario). Il template
albero<T> deve soddisfare i seguenti vincoli:
1. Deve essere disponibile un costruttore di default che costruisce l'albero vuoto.
2. Gestione della memoria senza condivisione.
3. Metodo void insert(const T&): a.insert(t) inserisce nell'albero a una nuova radice che memorizza il 
valore t ed avente come figli 3 copie di a.
4. Metodo bool search(const T&): a.search(t) ritorna true se t occorre nell'albero a, altrimenti       
ritorna false.
5. Overloading dell'operatore di uguaglianza.
6. Overloading dell'operatore di output.
*/
#include <iostream>

// forward declaration del template di classe albero<T>
template <class T>
class Tree;

// dichiarazione del template di funzione operator<<
template <class T>
std::ostream& operator<<(std::ostream&, const Tree<T>&);

template <class T>
class Tree {
    private:
    class Node {
        
    }

    public:
        Tree() 
}