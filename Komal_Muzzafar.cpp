// SHOPLIX - OOP GROUP PROJECT
// Member-wise source file. See the proposal for each member's viva responsibilities.
// Compile/run Tasneem.cpp only. It includes the other three member files in order.
// Do not compile all four files separately as separate translation units.

// MEMBER 2: KOMAL MUZZAFAR
// Responsibility: Electronics, Clothing and SmartDevice product categories;
// hierarchical, multilevel and multiple inheritance; function overriding.

// -------------------- ELECTRONICS CLASS --------------------
// Electronics inherits Product, Shippable and Discountable.
// This demonstrates MULTIPLE INHERITANCE.
class Electronics : public Product,
                    public Shippable,
                    public Discountable
{
private:
    int warranty;
public:
    Electronics(int id, string name, double price,
                int stock, int months)
        : Product(id, name, price, stock)
    {
        warranty = months;
    }
    string getCategory() const override
    {
        return "Electronics";
    }
    double shippingCost() const override
    {
        return 300;
    }
    double getDiscount() const override
    {
        return getPrice() * 0.05;
    }
    void display() const override
    {
        Product::display();
        cout << "   Warranty: " << warranty << " months" << endl;
    }
};
// -------------------- CLOTHING CLASS --------------------
// Clothing also inherits Product.
// Electronics and Clothing show HIERARCHICAL INHERITANCE.
class Clothing : public Product
{
private:
    string size;
public:
    Clothing(int id, string name, double price,
             int stock, string itemSize)
        : Product(id, name, price, stock)
    {
        size = itemSize;
    }
    string getCategory() const override
    {
        return "Clothing";
    }
    void display() const override
    {
        Product::display();
        cout << "   Size: " << size << endl;
    }
};
// -------------------- SMART DEVICE CLASS --------------------
// SmartDevice inherits Electronics.
// Product -> Electronics -> SmartDevice demonstrates
// MULTILEVEL INHERITANCE.
class SmartDevice : public Electronics
{
private:
    string operatingSystem;
public:
    SmartDevice(int id, string name, double price,
                int stock, int warranty, string os)
        : Electronics(id, name, price, stock, warranty)
    {
        operatingSystem = os;
    }
    string getCategory() const override
    {
        return "Smart Device";
    }
    void display() const override
    {
        Electronics::display();
        cout << "   Operating System: "
             << operatingSystem << endl;
    }
};
