#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
#include <cstdlib>

/**
Notice that the constructor don't need the explicit type definition 
"i.e. QueueItem<T>"

Also we give the definition before so we can define the << operator
and also to add it as friend, if we do not declare it before we cannot
friend it!
*/

template <typename T> class Queue;
template <typename T> class QueueItem;
template <typename T>
std::ostream& operator<<(std::ostream&, const Queue<T>&);

template <typename T>
std::ostream& operator<<(std::ostream&, const QueueItem<T>&);

template <typename T>
class QueueItem {
    friend class Queue<T>;
    friend std::ostream& operator<< <T>(std::ostream&, const Queue<T>&);
    friend std::ostream& operator<< <T>(std::ostream&, const QueueItem<T>&);

    private:
        QueueItem(const T& val) : info(val), next(0) {};
        T info;
        QueueItem* next;
};

template <typename T>
class Queue {
    friend std::ostream& operator<< <T> (std::ostream&, const Queue<T>&);
    private:
        QueueItem<T>* first;
        QueueItem<T>* last;

        static int contatore;
    public: 
        Queue();
        ~Queue();
        bool empty() const;
        void push(const T&);
        T pop();
};

/*
this is the syntax for external implementation!
Templates also allow inline or inside the class implementation!
*/

template <typename T>
Queue<T>::Queue() : first(nullptr), last(nullptr) {}

template <typename T>
Queue<T>::contatore = 0;

template <typename T>
bool Queue<T>::empty() const {
    return first == nullptr;
}

template <typename T>
void Queue<T>::push(const T& val) {
    if(empty()){
        first = last = new QueueItem<T>(val);
    } else {
        last->next = new QueueItem<T>(val);
        last = last->next;
    }

    contatore++;
}

template <typename T>
T Queue<T>::pop(){
    if(empty()){
        std::cerr << "La coda è vuota! non e possibile fare un pop!" << std::endl;
        exit(1);
    }

    QueueItem<T>* p = first;
    first = first->next;
    if(first == nullptr) last = first;

    T aux = p->info;
    delete p;

    contatore--;
    return aux;
}

template <typename T>
Queue<T>::~Queue() {
    while(!empty()) pop();
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const QueueItem<T>& qi) {
    os << qi.info;
    return os;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Queue<T>& q) {
    os << "[ ";

    QueueItem<T>* qi = q.first;
    for(; qi!=nullptr; qi = qi->next){
        os << *qi << " ";
    }

    os << "]" << std::endl;
    return os;
}

#endif