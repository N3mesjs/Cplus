#ifndef CONTAINER_H
#define CONTAINER_H

class Container {
    private:
        class Node {
            public:
                int info;
                Node * next;
                Node(int, Node*);
        };

        Node* first;
    
    public:
        Container();
        void aggiungiInTesta(int);

        class Iterator {
            private:
                Contenitore::Node* ptr;
            public:
                bool operator==(const Iterator&);
                bool operator!=(cont Iterator&);
                Iterator& operator++();
        }
}

#endif