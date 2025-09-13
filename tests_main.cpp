#include "deque.h"
#include <cassert>
#include <iostream>
#include <initializer_list>

static void eq(const char* tag, const Deque& d, std::initializer_list<int> v){
    if (d.size() != v.size()) {
        std::cerr << "[FAIL size] " << tag
                  << " got=" << d.size()
                  << " expected=" << v.size() << "\n";
        assert(false);
    }
Deque tmp = d;
auto it = v.begin();
    while (!tmp.empty()) {
        int got = tmp.front();
        int exp = *it++;
        if (got != exp) {
            std::cerr << "[FAIL elem] " << tag
                      << " got=" << got
                      << " expected=" << exp << "\n";
            assert(false);
        }
        tmp.pop_front();
    }
}


int main() {
    {
        Deque d;
        d.push_back(1); d.push_back(2); d.push_back(3);
        d.push_front(0);
        eq("after pushes 0..3", d, {0,1,2,3});
        d.pop_front(); d.pop_back();
        eq("after pops", d, {1,2});
    }

    {
        Deque d;
        for (int i=1;i<=5;++i) d.push_back(i);
        d.insert(0, 99);
        d.insert(3, 77);
        d.insert(d.size(), 55);
        eq("after inserts", d, {99,1,2,77,3,4,5,55});

        d.erase(0);
        d.erase(2);
        d.erase(d.size()-1);
        eq("after erases", d, {1,2,3,4,5});
    }

    {
        Deque d;
        for (int i=1;i<=5;++i) d.push_back(i);
        d.reverse();
        eq("reverse",   d, {5,4,3,2,1});
        d.rotate(1);
        eq("rotate +1", d, {1,5,4,3,2});
        d.rotate(2);
        eq("rotate +2", d, {3,2,1,5,4});
        d.rotate(-3);
        eq("rotate -3", d, {5,4,3,2,1});
    }

    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
