#include <string>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <cassert>
using namespace std;

class Trip {
    public:
    string destination;
    string transport;
    double price;
    bool paid;
    static int count;
    static int nextId;
    int id;

    Trip(string dest, string trans)
        : destination(dest), transport(trans), price(0.0), paid(false)
    {
        id = nextId++;
        count++;
    }

    Trip(string dest, string trans, double pr, bool pd)
        : destination(dest), transport(trans), price(pr), paid(pd)
    {
        id = nextId++;
        count++;
    }
    Trip(const Trip&) = delete;
    Trip& operator=(const Trip&) = delete;

    ~Trip() { count--; }

    void setPrice(double pr) { 
        if (pr <= 0) 
        throw invalid_argument("Price have to be greater than 0 ");
        price = pr;
    }

    void setPaid(bool pd) { paid = pd; }

    string getDestination() const { return destination; }
    string getTransport() const { return transport; }
    double getPrice() const { return price; }
    bool isPaid() const { return paid; }
    int getId() const { return id; }
    static int getCount() { return count; }

    string toString() const {
        stringstream ss;
        ss << id << " " << destination << " " << transport << " " << price << " " << paid;
        return ss.str();
    }
};

int Trip::count = 0;
int Trip::nextId = 1;

int main() {
    Trip t1("Paris", "plane");
    assert(Trip::getCount() == 1);
    t1.setPrice(199.99);
    t1.setPaid(true);
    assert(t1.getPrice() == 199.99);
    assert(t1.isPaid());

    Trip t2("Berlin", "train", 49.50, false);
    assert(Trip::getCount() == 2);
    assert(t2.getId() == 2);
    
    Trip t3("Torino", "car", 159.00, true);
    assert(Trip::getCount() == 3);
    assert(t3.getId() == 3);

    cout << t1.toString() << endl;
    cout << t2.toString() << endl;
    cout << t3.toString() << endl;

    return 0;
}
