template <typename T>
class dList;

template <typename T>
class dList {
    private:
    class Node {
        friend class dList;
        private:
        T value;
        Node* next;
        Node* prec;
        public:
        Node(const T& val) : value(val), next(nullptr), prec(nullptr) {};
    };

    Node* head;
    Node* tail;

    void distruggi(Node*);

    public:
    class const_Iterator {
        friend class dList;
        private:
        Node* current;
        public:
        bool operator==(const const_Iterator&) const;
        bool operator!=(const const_Iterator&) const;
        const_Iterator& operator++(); //++it
        const_Iterator operator++(int); //it++
        const T& operator*() const {
            return current->value;
        }
        const T* operator->() const {
            return &(current->value);
        }
    };

    dList(int, const T&);
    dList(const dList&);
    ~dList();
    void insertHead(const T&);
    void insertTail(const T&);

    dList& operator=(const dList&);

    const_Iterator begin() const {
        const_Iterator aux;
        aux.current = head;
        return aux;
    };
    const_Iterator end() const {
        const_Iterator aux;
        aux.current = nullptr;
        return aux;
    };

    const T& operator[](const const_Iterator& it) const {
        return it.current->value;
    };

    bool operator<(const dList&) const;
};

//Helpers for constructor, copy constructor and Deep deletion

template <typename T>
void dList<T>::insertHead(const T& val){
    Node* node = new Node(val);

    if(head == nullptr){
        head = tail = node;
    } else {
        node->next = head;
        head->prec = node;
        head = node;
    }
}

template <typename T>
void dList<T>::insertTail(const T& val){
    Node* node = new Node(val);

    if(tail == nullptr){
        head = tail = node;
    } else {
        node->prec = tail;
        tail->next = node;
        tail = node;
    }
}

template <typename T>
void dList<T>::distruggi(typename dList<T>::Node* nodo) {
    if(nodo == nullptr) return;

    distruggi(nodo->next);
    delete nodo;
}

//Constructors and Deletion

template <typename T>
dList<T>::dList(int k, const T& val) : head(nullptr), tail(nullptr) {
    for(int i=0; i<k; i++){
        insertHead(val);
    }
}

template <typename T>
dList<T>::dList(const dList<T>& list) : head(nullptr), tail(nullptr) {
    Node* curr = list.head;
    while(curr != nullptr) {
        insertTail(curr->value);

        curr = curr->next;
    }
}

template <typename T>
dList<T>::~dList() {
    distruggi(head);
    head = tail = nullptr;
}

template <typename T>
dList<T>& dList<T>::operator=(const dList& list) {
    if(this == &list) return *this;

    distruggi(head);
    head = tail = nullptr;

    Node* curr = list.head;
    while(curr != nullptr){
        insertTail(curr->value);

        curr = curr->next;
    }

    return *this;
}

// iterator class definition
template <typename T>
bool dList<T>::const_Iterator::operator==(const typename dList<T>::const_Iterator& it) const {
    return current == it.current;
}

template <typename T>
bool dList<T>::const_Iterator::operator!=(const typename dList<T>::const_Iterator& it) const {
    return current != it.current;
}

template <typename T>
typename dList<T>::const_Iterator& dList<T>::const_Iterator::operator++() { //++it
    if(current) current = current->next;

    return *this;
}

template <typename T>
typename dList<T>::const_Iterator dList<T>::const_Iterator::operator++(int) { //++it
    const_Iterator aux;
    aux.current = current;

    if(current) current = current->next;

    return aux;
}

template <typename T>
bool dList<T>::operator<(const dList<T>& it) const {
    Node* firstList = head;
    Node* secondList = it.head;

    while(firstList != nullptr && secondList != nullptr){
        if(firstList->value < secondList->value) return true;
        if(secondList->value < firstList->value) return false;

        firstList = firstList->next;
        secondList = secondList->next;
    }

    return firstList == nullptr && secondList != nullptr; 
}