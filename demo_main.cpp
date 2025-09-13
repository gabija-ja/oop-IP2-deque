#include "deque.h"
#include <iostream>
#include <cassert>
#include <string>

void printDeque(const Deque& d, const std::string& title)
{
    std::cout << title << "  [ ";
    Deque tmp = d;
    while (!tmp.empty()) {
        std::cout << tmp.front() << ' ';
        tmp.pop_front();
    }
    std::cout << "]\n";
}

void checkContent(Deque d, std::initializer_list<int> expected)
{
    assert(d.size() == expected.size());
    auto it = expected.begin();
    while (!d.empty()) {
        assert(d.front() == *it);
        d.pop_front();
        ++it;
    }
}

int main()
{
    std::cout << "Demonstration: Deque (double-ended queue)\n\n";

    Deque d;
    assert(d.empty());

    //Insert(both ends)
    std::cout << "Push_back / push_front\n";
    d.push_back(10);
    d.push_front(5);
    d.push_back(20);
    d.push_front(1);
    printDeque(d, "After insertion");
    checkContent(d, {1,5,10,20});

    //Access
    std::cout << "\nFront / back values\n";
    std::cout << "Front: " << d.front() << "  Back: " << d.back() << "\n";
    assert(d.front() == 1 && d.back() == 20);

    //Pop 
    std::cout << "\nPop_front / pop_back\n";
    d.pop_front();
    d.pop_back();
    printDeque(d, "After eliminations");
    checkContent(d, {5,10});

    //Insert(where wanted)
    std::cout << "\nInsert(pos, value)\n";
    d.push_back(15);
    d.push_back(25);
    d.insert(2, 99);
    printDeque(d, "Ater insert(2, 99)");
    checkContent(d, {5,10,99,15,25});

    //Erase by position
    std::cout << "\nErase(pos)\n";
    d.erase(2);
    printDeque(d, "After erase(2)");
    checkContent(d, {5,10,15,25});

    //Reverse
    std::cout << "\nReverse()\n";
    d.reverse();
    printDeque(d, "After reverse()");
    checkContent(d, {25,15,10,5});


    //Rotate
    std::cout << "\nRotate(k)\n";
    d.rotate(1);
    printDeque(d, "After rotate(1)");
    checkContent(d, {5,25,15,10});

    d.rotate(2);
    printDeque(d, "After rotate(2)");
    checkContent(d, {15,10,5,25});

    d.rotate(-1);
    printDeque(d, "After rotate(-1)");
    checkContent(d, {10,5,25,15});

    //Copy constructor/assignment operator
    std::cout << "\nCopy and assigm\n";
    Deque copy(d);
    printDeque(copy, "Copy");
    checkContent(copy, {10,5,25,15});

    Deque assigned;
    assigned = d;         
    printDeque(assigned, "Assigned copy");
    checkContent(assigned, {10,5,25,15});

    //Clear deque
    std::cout << "\nClear()\n";
    d.clear();
    assert(d.empty());
    printDeque(d, "After clear() has to be empty");

    std::cout << "\nAll tests passed\n";
    return 0;
}

