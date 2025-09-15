#include "deque.h"

Deque::Deque() : head(nullptr), tail(nullptr), sz(0) {}

Deque::Deque(const Deque& other) : head(nullptr), tail(nullptr), sz(0) {
    copyFrom(other);
}

Deque& Deque::operator=(const Deque& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

Deque::~Deque() {
    clear();
}

void Deque::copyFrom(const Deque& other) {
    for (Node* cur = other.head; cur; cur = cur->next) {
        push_back(cur->data);
    }
}

void Deque::clear() {
    while (!empty()) pop_front();
}

bool Deque::empty() const { return sz == 0; }
std::size_t Deque::size() const { return sz; }

void Deque::push_front(int value) {

    Node* n = new Node(value);
    n->next = head;
    if (head) head->prev = n; else tail = n;
    head = n;
    ++sz;
}

void Deque::push_back(int value) {
    Node* n = new Node(value);
    n->prev = tail;
    if (tail) tail->next = n; else head = n;
    tail = n;
    ++sz;
}

void Deque::pop_front() {
    if (empty()) throw std::underflow_error("Deque is empty");
    Node* n = head;
    head = head->next;
    if (head) head->prev = nullptr; else tail = nullptr;
    delete n;
    --sz;
}

void Deque::pop_back() {
    if (empty()) throw std::underflow_error("Deque is empty");
    Node* n = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr; else head = nullptr;
    delete n;
    --sz;
}

int Deque::front() const {
    if (empty()) throw std::underflow_error("Deque is empty");
    return head->data;
}

int Deque::back() const {
    if (empty()) throw std::underflow_error("Deque is empty");
    return tail->data;
}

Deque::Node* Deque::nodeAt(std::size_t index) const {
    if (index >= sz) throw std::out_of_range("Index out of range");
    Node* cur;
    if (index < sz/2) {
        cur = head;
        for (std::size_t i=0; i<index; ++i) cur = cur->next;
    } else {
        cur = tail;
        for (std::size_t i=sz-1; i>index; --i) cur = cur->prev;
    }
    return cur;
}

void Deque::insert(std::size_t pos, int value) {
    if (pos > sz) throw std::out_of_range("Index out of range");
    if (pos == 0) { push_front(value); return; }
    if (pos == sz) { push_back(value);  return; }

    Node* nxt = nodeAt(pos);
    Node* prv = nxt->prev;
    Node* n   = new Node(value);
    n->next = nxt; n->prev = prv;
    prv->next = n; nxt->prev = n;
    ++sz;
}

void Deque::erase(std::size_t pos) {
    if (pos >= sz) throw std::out_of_range("Index out of range");
    if (pos == 0) { pop_front(); return; }
    if (pos == sz-1) { pop_back(); return; }

    Node* victim = nodeAt(pos);
    victim->prev->next = victim->next;
    victim->next->prev = victim->prev;
    delete victim;
    --sz;
}

void Deque::reverse() {
    Node* cur = head;
    Node* tmp = nullptr;
    while (cur) {
        tmp = cur->prev;
        cur->prev = cur->next;
        cur->next = tmp;
        cur = cur->prev;
    }
    tmp = head;
    head = tail;
    tail = tmp;
}

void Deque::rotate(long long k) {
    if (sz == 0) return;
    long long m = (k % static_cast<long long>(sz) + sz) % sz;
    if (k < 0) return;
    if (m == 0) return;

    Node* newHead = nodeAt(sz - m);
    Node* newTail = newHead->prev;

    if (newTail) newTail->next = nullptr;
    newHead->prev = nullptr;

    tail->next = head;
    head->prev = tail;

    head = newHead;
    tail = newTail;

    tail->next = nullptr;
    head->prev = nullptr;
}


