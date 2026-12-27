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
    friend std::ostream& operator<< <T>(std::ostream&, const Tree&);

    private:
    class Node {
        friend class Tree<T>;

        T info;
        Node* sx;
        Node* cx;
        Node* dx;
        public:
            Node(const T& val, Node* s, Node* c, Node* d) 
                : info(val), sx(s), cx(c), dx(d) {};
    };

    Node* root;

    Node* copia(Node*);
    void distruggi(Node*);
    bool searchHelper(const T&, Node*) const;

    void printHelper(std::ostream&, Node*) const;

    public:
        Tree() : root(nullptr) {}; 
        Tree(const Tree&);
        ~Tree();
        void insert(const T& val);
        Tree& operator=(const Tree&);
        bool search(const T&) const;
};

template <typename T>
Tree<T>::Tree(const Tree<T>& tr) {
    root = copia(tr.root);
}

template <typename T>
void Tree<T>::distruggi(typename Tree<T>::Node* r) {
    if(r != nullptr){
        distruggi(r->sx);
        distruggi(r->cx);
        distruggi(r->dx);
        delete r;
    }
}

template <typename T>
Tree<T>::~Tree() {
    distruggi(root);
}

template <typename T>
typename Tree<T>::Node* Tree<T>::copia(typename Tree<T>::Node* r) {
    if(!r) return nullptr;

    return new typename Tree<T>::Node(r->info, copia(r->sx), copia(r->cx), copia(r->dx));
}

template <typename T>
void Tree<T>::insert(const T& val) {
    typename Tree<T>::Node* newRoot = new Tree<T>::Node(val, copia(root), copia(root), copia(root));
    typename Tree<T>::Node* aux = root;
    root = newRoot;

    distruggi(aux);
}

template <typename T>
Tree<T>& Tree<T>::operator=(const Tree<T>& b){
    if(this != &b) {
        distruggi(root);
        root = copia(b.root);
    }

    return *this;
}

template <typename T>
bool Tree<T>::searchHelper(const T& val, typename Tree<T>::Node* node) const {
    if(node == nullptr) return false;
    if(node->info == val) return true;

    return searchHelper(val, node->sx) || searchHelper(val, node->cx) || searchHelper(val, node->dx);
}

template <typename T>
bool Tree<T>::search(const T& val) const {
    return searchHelper(val, root);
}

template <typename T>
void Tree<T>::printHelper(std::ostream& os, Node* node) const {
    if(node == nullptr) return;
    os << node->info << " ";
    printHelper(os, node->sx);
    os << " ";
    printHelper(os, node->cx);
    os << " ";
    printHelper(os, node->dx);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Tree<T>& tr) {
    tr.printHelper(os, tr.root);
    return os;
}