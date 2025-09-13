#ifndef DEQUE_H
#define DEQUE_H

#include <cstddef>
#include <stdexcept>

class Deque {
    struct Node {
        int data;
        Node* next;
        Node* prev;
        Node(int v) : data(v), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::size_t sz;

    void copyFrom(const Deque& other);
    Node* nodeAt(std::size_t index) const;

public:
    Deque();
    Deque(const Deque& other);
    Deque& operator=(const Deque& other);
    ~Deque();

    void push_front(int value);
    void push_back(int value);
    void pop_front();
    void pop_back();

    int  front() const;
    int  back()  const;

    bool empty() const;
    std::size_t size() const;
    void clear();

    void insert(std::size_t pos, int value); 
    void erase (std::size_t pos);
    void reverse();
    void rotate(long long k);
};

#endif
