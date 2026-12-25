#ifndef CONTAINER_H
#define CONTAINER_H

/**
The methods like begin or end are inside the container class
because it has the compete view of the list and also have access
to the first element

This is differente for iterator, his main purpose is to remember
the node and then has some methods to compare so we can see if
the specific node is the same as the other or stop

*/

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
            friend class Container;
            private:
                Contenitore::Node* ptr;
            public:
                bool operator==(const Iterator&);
                bool operator!=(cont Iterator&);
                Iterator& operator++();
        }

        Iterator begin() const;
        Iterator end() const;
        int& operator[](const Iterator& it) const;
}

#endif