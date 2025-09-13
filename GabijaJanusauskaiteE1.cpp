// Gabija Janušauskaitė 4 grupė
// Egzamino užduotis: 1
// Užduotį reikia kompiliuoti su -Wno-unused-parameter, kadangi negalime tvarkyti main funkcijos vidaus, taip nebus jokių warningų.


class Object {
    int value;
public:
    Object() : value(0) {}
    Object(int v) : value(v) {}

  
    int x() const { 
        return value;
    }

    int y() const {
        return value;
    }

    static int z() {
        return 0;
    }
};


template <typename Object>
void test(){
    Object z, y(2);
    if (z.x() == y.y()){
        const Object x;
        if (x.y() == Object::z())
            return;
    }
}

int main(int argc, char** argv) {
    test<Object>();
    return 0;
}
