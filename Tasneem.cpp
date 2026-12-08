// SHOPLIX - OOP GROUP PROJECT
// Member-wise source file. See the proposal for each member's viva responsibilities.
// Compile/run Tasneem.cpp only. It includes the other three member files in order.
// Do not compile all four files separately as separate translation units.

#include "Gulsher_Bahadur.cpp"
#include "Mariyam_Fiaz.cpp"
#include "Komal_Muzzafar.cpp"

// MEMBER 4: TASNEEM
// Responsibility: Shoplix class and menu, Cart and CartItem,
// Customer, Invoice with friend function, Order with static counter.

// -------------------- CUSTOMER CLASS --------------------
// Private data shows ENCAPSULATION.
class Customer
{
private:
    string name;
    string phone;
public:
    void setDetails(string n, string p)
    {
        name = n;
        phone = p;
    }
    string getName() const
    {
        return name;
    }
    string getPhone() const
    {
        return phone;
    }
};
// -------------------- CART ITEM CLASS --------------------
// CartItem only points to a Product. This is AGGREGATION.
class CartItem
{
public:
    Product* product;
    int quantity;
    CartItem(Product* p, int q)
    {
        product = p;
        quantity = q;
    }
    double getTotal() const
    {
        return product->getPrice() * quantity;
    }
};
// -------------------- CART CLASS --------------------
// Cart owns its CartItems. This is COMPOSITION.
class Cart
{
private:
    vector<CartItem> items;
public:
    void addProduct(Product* p, int qty)
    {
        if (qty <= 0 || qty > p->getStock())
        {
            cout << "Invalid quantity or not enough stock." << endl;
            return;
        }
        for (int i = 0; i < (int)items.size(); i++)
        {
            if (items[i].product->getId() == p->getId())
            {
                cout << "Product is already in the cart." << endl;
                return;
            }
        }
        items.push_back(CartItem(p, qty));
        cout << "Product added to cart." << endl;
    }
    bool isEmpty() const
    {
        return items.empty();
    }
    double getTotal()
    {
        Money total;
        for (int i = 0; i < (int)items.size(); i++)
            total = total + Money(items[i].getTotal());
        return total.getAmount();
    }
    void showCart()
    {
        if (isEmpty())
        {
            cout << "Cart is empty." << endl;
            return;
        }
        for (int i = 0; i < (int)items.size(); i++)
            cout << items[i].product->getName() << "  x"
                 << items[i].quantity << "  = Rs. "
                 << items[i].getTotal() << endl;
        cout << "Grand Total: Rs. " << getTotal() << endl;
    }
    void updateStock()
    {
        for (int i = 0; i < (int)items.size(); i++)
            items[i].product->reduceStock(items[i].quantity);
    }
    void clearCart()
    {
        items.clear();
    }
};
// -------------------- INVOICE CLASS --------------------
// printInvoice() is a FRIEND FUNCTION.
// It is not a member, but it can use private data.
class Invoice
{
private:
    Customer customer;
    Cart cart;
public:
    Invoice(Customer c, Cart ct)
    {
        customer = c;
        cart = ct;
    }
    friend void printInvoice(Invoice inv);
};
void printInvoice(Invoice inv)
{
    cout << "\n------ INVOICE ------" << endl;
    cout << "Name: " << inv.customer.getName() << endl;
    cout << "Phone: " << inv.customer.getPhone() << endl;
    inv.cart.showCart();
}
// -------------------- ORDER CLASS --------------------
// totalOrders is a STATIC MEMBER shared by all orders.
class Order
{
private:
    int orderId;
    static int totalOrders;
public:
    Order()
    {
        totalOrders++;
        orderId = totalOrders;
    }
    int getOrderId() const
    {
        return orderId;
    }
    static int getTotalOrders()
    {
        return totalOrders;
    }
};
int Order::totalOrders = 0;
// -------------------- SHOPLIX CLASS --------------------
// Main class that controls the menu and the shopping process.
class Shoplix
{
private:
    vector<Product*> products;
    Cart cart;
    Customer customer;
    int nextId;
    void loadProducts()
    {
        products.push_back(new Electronics(1, "Laptop", 85000, 5, 12));
        products.push_back(new Electronics(2, "Headphones", 3500, 20, 6));
        products.push_back(new Clothing(3, "T-Shirt", 1200, 30, "M"));
        products.push_back(new Clothing(4, "Jeans", 2500, 15, "L"));
        products.push_back(new SmartDevice(5, "Smart Watch", 15000, 8, 12, "WearOS"));
        nextId = 6;
    }
public:
    Shoplix()
    {
        loadProducts();
    }
    // Destructor deletes all products created with new.
    ~Shoplix()
    {
        for (int i = 0; i < (int)products.size(); i++)
            delete products[i];
    }
    void showProducts()
    {
        for (int i = 0; i < (int)products.size(); i++)
            products[i]->display();   // polymorphism
    }
    Product* searchProduct(int id)
    {
        for (int i = 0; i < (int)products.size(); i++)
            if (products[i]->getId() == id)
                return products[i];
        return NULL;
    }
    void buyProduct()
    {
        int id, qty;
        showProducts();
        cout << "Enter product ID and quantity: ";
        cin >> id >> qty;
        Product* p = searchProduct(id);
        if (p == NULL)
            cout << "Product not found." << endl;
        else
            cart.addProduct(p, qty);
    }
    void checkout()
    {
        if (cart.isEmpty())
        {
            cout << "Cart is empty." << endl;
            return;
        }
        string name, phone;
        int choice;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter phone: ";
        getline(cin, phone);
        customer.setDetails(name, phone);
        Invoice inv(customer, cart);
        printInvoice(inv);
        cout << "Payment (1. Cash  2. Card): ";
        cin >> choice;
        Payment* payment;
        if (choice == 2)
            payment = new CardPayment(cart.getTotal());
        else
            payment = new CashPayment(cart.getTotal());
        payment->pay();   // polymorphism
        delete payment;
        cart.updateStock();
        Order order;
        cout << "Order ID: " << order.getOrderId() << endl;
        cart.clearCart();
    }
    void addNewProduct()
    {
        int type, stock;
        double price;
        string name;
        cout << "Category (1. Electronics  2. Clothing): ";
        cin >> type;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter price and stock: ";
        cin >> price >> stock;
        if (type == 1)
        {
            int warranty;
            cout << "Enter warranty (months): ";
            cin >> warranty;
            products.push_back(new Electronics(nextId, name, price, stock, warranty));
        }
        else
        {
            string size;
            cout << "Enter size: ";
            cin >> size;
            products.push_back(new Clothing(nextId, name, price, stock, size));
        }
        nextId++;
        cout << "Product added." << endl;
    }
    void restockProduct()
    {
        int id, qty;
        cout << "Enter product ID and quantity: ";
        cin >> id >> qty;
        Product* p = searchProduct(id);
        if (p == NULL || qty <= 0)
            cout << "Invalid input." << endl;
        else
        {
            p->addStock(qty);
            cout << "Stock updated." << endl;
        }
    }
    void run()
    {
        int choice;
        do
        {
            cout << "\n===== SHOPLIX MENU =====" << endl;
            cout << "1. View Products\n2. Buy Product\n3. View Cart\n4. Checkout\n";
            cout << "5. Add New Product\n6. Restock Product\n7. Total Orders\n8. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice)
            {
            case 1: showProducts(); break;
            case 2: buyProduct(); break;
            case 3: cart.showCart(); break;
            case 4: checkout(); break;
            case 5: addNewProduct(); break;
            case 6: restockProduct(); break;
            case 7: cout << "Total orders: " << Order::getTotalOrders() << endl; break;
            case 8: cout << "Thank you for using Shoplix!" << endl; break;
            default: cout << "Invalid choice." << endl;
            }
        } while (choice != 8);
    }
};
int main()
{
    Shoplix shop;
    shop.run();
    return 0;
}
