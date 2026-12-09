// SHOPLIX - OOP GROUP PROJECT
// Member-wise source file. See the proposal for each member's viva responsibilities.
// Compile/run Tasneem.cpp only. It includes the other three member files in order.
// Do not compile all four files separately as separate translation units.

// MEMBER 4: TASNEEM
// Responsibility: Customer, CartItem, Cart, Invoice, Order, Shoplix menu and
// shopping workflow, product search/add/restock, checkout, and cleanup.

// Include the other members' code in dependency order so this file is the
// single entry point for building the complete project.
#include "Gulsher_Bahadur.cpp"
#include "Mariyam_Fiaz.cpp"
#include "Komal_Muzzafar.cpp"

// -------------------- CUSTOMER CLASS --------------------
// Customer data is private, so this is ENCAPSULATION.
class Customer
{
private:
    string name;
    string phone;
public:
    Customer()
    {
        name = "Guest";
        phone = "Not provided";
    }
    void setDetails(string n, string p)
    {
        name = n;
        phone = p;
    }
    string getName() const
    {
        return name;
    }
    void display() const
    {
        cout << "Customer: " << name << endl;
        cout << "Phone: " << phone << endl;
    }
};
// -------------------- CART ITEM CLASS --------------------
// CartItem stores a pointer to Product.
// This is an example of AGGREGATION.
class CartItem
{
private:
    Product* product;
    int quantity;
public:
    CartItem(Product* p, int q)
    {
        product = p;
        quantity = q;
    }
    Product* getProduct() const
    {
        return product;
    }
    int getQuantity() const
    {
        return quantity;
    }
    double getTotal() const
    {
        return product->getPrice() * quantity;
    }
};
// -------------------- CART CLASS --------------------
// Cart contains CartItem objects.
// This demonstrates COMPOSITION.
class Cart
{
private:
    vector<CartItem> items;
public:
    void addProduct(Product* p, int quantity)
    {
        if (p == NULL || quantity <= 0)
        {
            cout << "Invalid product or quantity.\n";
            return;
        }
        if (quantity > p->getStock())
        {
            cout << "Not enough stock available.\n";
            return;
        }
        for (int i = 0; i < (int)items.size(); i++)
        {
            if (items[i].getProduct()->getId() == p->getId())
            {
                cout << "Product is already in cart.\n";
                return;
            }
        }
        items.push_back(CartItem(p, quantity));
        cout << "Product added to cart.\n";
    }
    void showCart() const
    {
        if (items.empty())
        {
            cout << "Cart is empty.\n";
            return;
        }
        cout << "\nProduct              Quantity    Total\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < (int)items.size(); i++)
        {
            cout << left << setw(21)
                 << items[i].getProduct()->getName()
                 << setw(12) << items[i].getQuantity()
                 << items[i].getTotal() << endl;
        }
        cout << "----------------------------------------\n";
        cout << "Grand Total: Rs. " << getTotal() << endl;
    }
    double getTotal() const
    {
        double total = 0;
        for (int i = 0; i < (int)items.size(); i++)
            total += items[i].getTotal();
        return total;
    }
    bool isEmpty() const
    {
        return items.empty();
    }
    // Reduce product stock after successful purchase.
    void updateStock()
    {
        for (int i = 0; i < (int)items.size(); i++)
        {
            items[i].getProduct()->reduceStock(
                items[i].getQuantity());
        }
    }
    void clearCart()
    {
        items.clear();
    }
};

// -------------------- INVOICE CLASS --------------------
// FRIEND FUNCTION can access private members of Invoice.
class Invoice
{
private:
    string customerName;
    double total;
public:
    Invoice(string name, double amount)
    {
        customerName = name;
        total = amount;
    }
    friend void printInvoice(Invoice bill);
};
void printInvoice(Invoice bill)
{
    cout << "\n========== SHOPLIX INVOICE ==========\n";
    cout << "Customer: " << bill.customerName << endl;
    cout << "Total: Rs. " << bill.total << endl;
    cout << "=====================================\n";
}
// -------------------- ORDER CLASS --------------------
// Static variable is shared by all Order objects.
class Order
{
private:
    static int orderCount;
    int orderId;
public:
    Order()
    {
        orderCount++;
        orderId = orderCount;
    }
    void showOrder() const
    {
        cout << "Your order ID is: " << orderId << endl;
    }
    static int getOrderCount()
    {
        return orderCount;
    }
};
int Order::orderCount = 0;

// -------------------- SHOPLIX MAIN CLASS --------------------
class Shoplix
{
private:
    vector<Product*> products;
    Cart cart;
    Customer customer;
    int nextId;
    // Load some products when the shop starts.
    void loadProducts()
    {
        products.push_back(
            new Electronics(1, "Laptop", 150000, 5, 24));
        products.push_back(
            new Electronics(2, "Headphones", 5000, 10, 12));
        products.push_back(
            new Clothing(3, "T-Shirt", 2000, 15, "Medium"));
        products.push_back(
            new Clothing(4, "Jeans", 4500, 8, "Large"));
        products.push_back(
            new SmartDevice(5, "Smart Watch", 18000,
                            7, 12, "Android"));
        nextId = 6;
    }
    Product* searchProduct(int id)
    {
        for (int i = 0; i < (int)products.size(); i++)
        {
            if (products[i]->getId() == id)
                return products[i];
        }
        return NULL;
    }
public:
    // CONSTRUCTOR: runs automatically when Shoplix object is created.
    Shoplix()
    {
        nextId = 1;
        loadProducts();
    }
    // DESTRUCTOR: releases dynamically allocated memory.
    ~Shoplix()
    {
        for (int i = 0; i < (int)products.size(); i++)
            delete products[i];
        products.clear();
    }
    void showProducts() const
    {
        cout << "\n============== PRODUCTS ==============\n";
        cout << left << setw(6) << "ID"
             << setw(20) << "Name"
             << setw(12) << "Price"
             << setw(8) << "Stock"
             << "Category\n";
        cout << "---------------------------------------\n";
        // POLYMORPHISM:
        // Product pointer calls the correct child display() function.
        for (int i = 0; i < (int)products.size(); i++)
            products[i]->display();
        cout << "=======================================\n";
    }
    void buyProduct()
    {
        showProducts();
        int id, quantity;
        cout << "Enter product ID: ";
        cin >> id;
        cout << "Enter quantity: ";
        cin >> quantity;
        Product* p = searchProduct(id);
        if (p == NULL)
        {
            cout << "Product not found.\n";
            return;
        }
        cart.addProduct(p, quantity);
    }
    void viewCart() const
    {
        cart.showCart();
    }
    void checkout()
    {
        if (cart.isEmpty())
        {
            cout << "Your cart is empty.\n";
            return;
        }
        string name, phone;
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter your phone number: ";
        getline(cin, phone);
        customer.setDetails(name, phone);
        double total = cart.getTotal();
        Invoice bill(name, total);
        printInvoice(bill);
        cout << "\nChoose payment method:\n";
        cout << "1. Cash\n";
        cout << "2. Card\n";
        int choice;
        cout << "Enter choice: ";
        cin >> choice;
        Payment* payment = NULL;
        // Payment pointer can store different child objects.
        if (choice == 1)
            payment = new CashPayment(total);
        else if (choice == 2)
            payment = new CardPayment(total);
        else
        {
            cout << "Invalid payment method.\n";
            return;
        }
        payment->pay();
        delete payment;
        cart.updateStock();
        Order order;
        order.showOrder();
        cart.clearCart();
        cout << "Thank you for shopping!\n";
    }
    void addNewProduct()
    {
        int choice, stock;
        string name;
        double price;
        cout << "\n1. Electronics\n";
        cout << "2. Clothing\n";
        cout << "Select category: ";
        cin >> choice;
        cout << "Enter product name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter stock: ";
        cin >> stock;
        if (price < 0 || stock < 0 || name.empty())
        {
            cout << "Invalid product details.\n";
            return;
        }
        if (choice == 1)
        {
            int warranty;
            cout << "Enter warranty months: ";
            cin >> warranty;
            products.push_back(new Electronics(
                nextId, name, price, stock, warranty));
        }
        else if (choice == 2)
        {
            string size;
            cout << "Enter size: ";
            cin >> size;
            products.push_back(new Clothing(
                nextId, name, price, stock, size));
        }
        else
        {
            cout << "Invalid category.\n";
            return;
        }
        cout << "Product added successfully. ID: "
             << nextId << endl;
        nextId++;
    }
    void restockProduct()
    {
        int id, quantity;
        cout << "Enter product ID: ";
        cin >> id;
        Product* p = searchProduct(id);
        if (p == NULL)
        {
            cout << "Product not found.\n";
            return;
        }
        cout << "Enter quantity to add: ";
        cin >> quantity;
        if (quantity <= 0)
        {
            cout << "Quantity must be positive.\n";
            return;
        }
        p->addStock(quantity);
        cout << "Stock updated successfully.\n";
    }
    void run()
    {
        int choice;
        do
        {
            cout << "\n========== SHOPLIX MENU ==========\n";
            cout << "1. View Products\n";
            cout << "2. Buy Product / Add to Cart\n";
            cout << "3. View Cart\n";
            cout << "4. Checkout\n";
            cout << "5. Add New Product\n";
            cout << "6. Restock Product\n";
            cout << "7. Total Orders\n";
            cout << "8. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;
            switch (choice)
            {
                case 1:
                    showProducts();
                    break;
                case 2:
                    buyProduct();
                    break;
                case 3:
                    viewCart();
                    break;
                case 4:
                    checkout();
                    break;
                case 5:
                    addNewProduct();
                    break;
                case 6:
                    restockProduct();
                    break;
                case 7:
                    cout << "Total orders: "
                         << Order::getOrderCount() << endl;
                    break;
                case 8:
                    cout << "Thank you for using Shoplix!\n";
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 8);
    }
};
// -------------------- MAIN FUNCTION --------------------
int main()
{
    cout << fixed << setprecision(2);
    // Shoplix object is created.
    // Constructor loads the sample products.
    Shoplix shop;
    // Start the shopping system.
    shop.run();
    // Destructor runs automatically when main ends.
    return 0;
}
