// SHOPLIX - OOP GROUP PROJECT
// Member-wise source file. See the proposal for each member's viva responsibilities.
// Compile/run Tasneem.cpp only. It includes the other three member files in order.
// Do not compile all four files separately as separate translation units.

// MEMBER 1: GULSHER BAHADUR
// Responsibility: Product base class, encapsulation, getters/setters,
// validation, virtual functions, and function overloading.

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
// =====================================================
// SHOPLIX - SIMPLE OOP BASED SHOPPING SYSTEM
// =====================================================
// -------------------- BASE CLASS --------------------
// Product is an abstract class.
// Private variables show ENCAPSULATION.
// Pure virtual function shows ABSTRACTION.
class Product
{
private:
    int id;
    string name;
    double price;
    int stock;
public:
    Product(int i, string n, double p, int s)
    {
        id = i;
        name = n;
        price = p;
        stock = s;
    }
    virtual ~Product() { }
    int getId() const
    {
        return id;
    }
    string getName() const
    {
        return name;
    }
    double getPrice() const
    {
        return price;
    }
    int getStock() const
    {
        return stock;
    }
    void setPrice(double p)
    {
        if (p >= 0)
            price = p;
    }
    void addStock(int quantity)
    {
        if (quantity > 0)
            stock += quantity;
    }
    bool reduceStock(int quantity)
    {
        if (quantity <= 0 || quantity > stock)
            return false;
        stock -= quantity;
        return true;
    }
    // Pure virtual function: every child class must define it.
    virtual string getCategory() const = 0;
    // Virtual function: child classes can override this.
    virtual void display() const
    {
        cout << left << setw(6) << id
             << setw(20) << name
             << setw(12) << price
             << setw(8) << stock
             << getCategory() << endl;
    }
    // FUNCTION OVERLOADING:
    // Same function name, but different parameters.
    void updatePrice(double newPrice)
    {
        setPrice(newPrice);
    }
    void updatePrice(double newPrice, double discount)
    {
        if (discount >= 0 && discount <= 100)
            setPrice(newPrice - (newPrice * discount / 100));
    }
};
