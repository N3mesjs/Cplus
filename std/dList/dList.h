template <typename T>
class dList;

template <typename T>
class dList {
    private:
    class Node {
        private:
        T value;
        Node* next;
        public:
        Node() : next(nullptr) {};
        Node(const T& val) : value(val), next(nullptr) {};
    };

    class Iterator {
        private:
        Node* current;
        public:
        bool operator==(const Iterator&);
        bool operator!=(const Iterator&);
        Iterator& operator++(); //++it
        Iterator operator++(int); //it++

    };

    Node* head;
    Node* tail;

    public:
    dList(int, const T&);
}


template <typename T>
dList<T>::dList(int k, const T& val){
    for(int i=0; i<k; )
}