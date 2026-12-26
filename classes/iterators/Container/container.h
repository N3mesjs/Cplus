#ifndef CONTAINER_H
#define CONTAINER_H

/**
The methods like begin or end are inside the container class
because it has the compete view of the list and also have access
to the first element

This is differente for iterator, his main purpose is to remember
the node and then has some methods to compare so we can see if
the specific node is the same as the other or stop


We define the operator[](iterator), so if we have an array
of type Iterator it will return the info field of our iterator,
So basically the container has the node class for the linked list
and the iterator class that saves a certain node, and gives
us the possibility to compare them. It could be possible to 
make it without it, but you would need to expose, the list directly.

Also from c++ 11, if you nest a class inside the public it will garant
access to all the properties of the class, for example iterator will
have access to container fields, but container cannot access all the fields
of iterator, so at the start you can see the friedn keyword.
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
                Container::Node* ptr;
            public:
                bool operator==(const Iterator&);
                bool operator!=(const Iterator&);
                Iterator& operator++();
        };

        Iterator begin() const;
        Iterator end() const;
        int& operator[](const Iterator& it) const;
};

#endif