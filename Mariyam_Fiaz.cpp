// SHOPLIX - OOP GROUP PROJECT
// Member-wise source file. See the proposal for each member's viva responsibilities.
// Compile/run Tasneem.cpp only. It includes the other three member files in order.
// Do not compile all four files separately as separate translation units.

// MEMBER 3: MARIYAM FIAZ
// Responsibility: Abstraction interfaces, payment abstraction and polymorphism,
// Cash/Card payment implementations, and Money operator overloading.

// -------------------- INTERFACE CLASSES --------------------
// These abstract classes are used for multiple inheritance.
class Shippable
{
public:
    virtual double shippingCost() const = 0;
    virtual ~Shippable() { }
};
class Discountable
{
public:
    virtual double getDiscount() const = 0;
    virtual ~Discountable() { }
};

// -------------------- PAYMENT ABSTRACT CLASS --------------------
// Payment is another example of ABSTRACTION.
class Payment
{
protected:
    double amount;
public:
    Payment(double a)
    {
        amount = a;
    }
    virtual void pay() = 0;
    virtual ~Payment() { }
};
// -------------------- CASH PAYMENT --------------------
class CashPayment : public Payment
{
public:
    CashPayment(double a) : Payment(a) { }
    void pay() override
    {
        cout << "Cash payment received: Rs. "
             << amount << endl;
    }
};
// -------------------- CARD PAYMENT --------------------
class CardPayment : public Payment
{
public:
    CardPayment(double a) : Payment(a) { }
    void pay() override
    {
        cout << "Card payment successful: Rs. "
             << amount << endl;
    }
};

// -------------------- MONEY CLASS --------------------
// OPERATOR OVERLOADING: + operator is given a new meaning.
class Money
{
private:
    double amount;
public:
    Money(double a = 0)
    {
        amount = a;
    }
    Money operator+(Money other)
    {
        return Money(amount + other.amount);
    }
    double getAmount() const
    {
        return amount;
    }
};
