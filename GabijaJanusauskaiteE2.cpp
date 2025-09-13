// Gabija Janušauskaitė 4 grupė
// Egzamino užduotis: 2
// Užduotį reikia kompiliuoti su -Wno-unused-parameter, kadangi negalime tvarkyti main funkcijos vidaus, taip nebus jokių warningų.

#include <set>

class Object {
    struct Proxy {
        int b() const { return 8; }
    };

public:
    Object() = default;
    Object(const Object&) = default;
    Object& operator=(const Object&) = default;
    ~Object() = default;

    // operator ++
    Object& operator++() { return *this; }

    // operator ()
    Object operator()(const Object&) const { return Object(); }

    // operator- su int
    Object operator-(int) const { return Object(); }

    // metodas b()
    int b() const { return 8; }

    // operator <
    bool operator<(const Object&) const { return false; }

    Proxy a;
};

template <typename Object>
void test(){
 Object a, b = a(a) - (++a).b();
 std::set<Object> s; s.insert(a); 
 if (b.a.b() == 8){
 return;
 }
}

int main(int argc, char** argv) {

    test<Object>(); 
    return 0;
}
