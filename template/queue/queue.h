#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>

/**
Notice that the constructor don't need the explicit type definition 
"i.e. QueueItem<T>"
*/

template <typename T>
class QueueItem {
    public:
        QueueItem(const T&);
        T info;
        QueueItem* next;
}

template <typename T>
class Queue {
    private:
        QueueItem<T>* first;
        QueueItem<T>* last;
    public: 
        Queue();
        ~Queue();
        bool empty() const;
        void push(const T&);
        T pop();
}

/*
this is the syntax for external implementation!
Templates also allow inline or inside the class implementation!
*/

template <typename T>
Queue<T>::Queue() : start(nullptr), last(nullptr) {}

template <typename T>
bool Queue<T>::empty() const {
    return first == nullptr;
}

template <typename T>
void Queue<T>::push(const T& val) {
    if(empty()){
        first = last = new QueueItem<T>(val)
    } else {
        last->next = new QueueItem<T>(val);
        last = last->next;
    }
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

    return aux;
}

template <typename T>
Queue<T>::~Queue() {
    while(!empty()) pop();
}

#endif