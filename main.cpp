```cpp
#include <iostream>
#include <string>
using namespace std;

enum Category
{
    ELECTRONICS,
    CLOTHING,
    BOOKS,
    GROCERIES
};

class Product
{
private:
    int productID;
    string name;
    double price;
    int stock;
    Category category;

public:
    Product(int id, string n, double p, int s, Category c)
    {
        productID = id;
        name = n;
        price = p;
        stock = s;
        category = c;
    }

    void displayProduct()
    {
        cout << "ID: " << productID
             << " | Name: " << name
             << " | Price: " << price
             << " | Stock: " << stock << endl;
    }

    void updateStock(int quantity)
    {
        stock += quantity;
    }

    bool checkAvailability(int quantity)
    {
        return stock >= quantity;
    }

    int getProductID()
    {
        return productID;
    }

    double getPrice()
    {
        return price;
    }

    int getStock()
    {
        return stock;
    }
};

class Customer
{
private:
    int customerID;
    string name;
    string email;
    string phone;
    string address;

public:
    Customer(int id, string n, string e, string p, string a)
    {
        customerID = id;
        name = n;
        email = e;
        phone = p;
        address = a;
    }

    void displayCustomer()
    {
        cout << "ID: " << customerID
             << " | Name: " << name
             << " | Email: " << email
             << " | Phone: " << phone
             << " | Address: " << address << endl;
    }

    void updateCustomer()
    {
        cout << "Enter name: ";
        cin >> name;

        cout << "Enter email: ";
        cin >> email;

        cout << "Enter phone: ";
        cin >> phone;

        cout << "Enter address: ";
        cin >> address;

        cout << "Customer updated.\n";
    }

    int getCustomerID()
    {
        return customerID;
    }
};

enum OrderStatus
{
    CREATED,
    CONFIRMED,
    CANCELLED,
    DELIVERED
};

enum PaymentStatus
{
    PENDING,
    SUCCESS,
    FAILED
};

enum PaymentMethod
{
    CREDIT_CARD,
    UPI,
    CASH
};

union PaymentInfo
{
    char cardLastFour[5];
    char upiID[50];
};

struct Order
{
    int orderID;
    int customerID;
    double totalAmount;
    OrderStatus orderStatus;
    PaymentStatus paymentStatus;
    PaymentMethod paymentMethod;
    PaymentInfo paymentInfo;

    Order()
    {
        orderID = 0;
        customerID = 0;
        totalAmount = 0;
        orderStatus = CREATED;
        paymentStatus = PENDING;
        paymentMethod = CASH;
    }

    void displayOrder()
    {
        cout << "Order ID: " << orderID
             << " | Customer ID: " << customerID
             << " | Amount: " << totalAmount;

        cout << " | Order Status: ";

        if (orderStatus == CREATED)
            cout << "Created";
        else if (orderStatus == CONFIRMED)
            cout << "Confirmed";
        else if (orderStatus == CANCELLED)
            cout << "Cancelled";
        else
            cout << "Delivered";

        cout << " | Payment: ";

        if (paymentStatus == PENDING)
            cout << "Pending";
        else if (paymentStatus == SUCCESS)
            cout << "Success";
        else
            cout << "Failed";

        cout << endl;
    }
};

int findProduct(Product products[], int totalProducts, int id)
{
    for (int i = 0; i < totalProducts; i++)
    {
        if (products[i].getProductID() == id)
            return i;
    }

    return -1;
}

int findCustomer(Customer customers[], int totalCustomers, int id)
{
    for (int i = 0; i < totalCustomers; i++)
    {
        if (customers[i].getCustomerID() == id)
            return i;
    }

    return -1;
}

int findOrder(Order orders[], int totalOrders, int id)
{
    for (int i = 0; i < totalOrders; i++)
    {
        if (orders[i].orderID == id)
            return i;
    }

    return -1;
}

void createOrder(
    Product products[],
    int totalProducts,
    Customer customers[],
    int totalCustomers,
    Order orders[],
    int &totalOrders
)
{
    int orderID, customerID, productID, quantity;

    cout << "Order ID: ";
    cin >> orderID;

    if (findOrder(orders, totalOrders, orderID) != -1)
    {
        cout << "Order ID already exists.\n";
        return;
    }

    cout << "Customer ID: ";
    cin >> customerID;

    int customerIndex =
        findCustomer(customers, totalCustomers, customerID);

    if (customerIndex == -1)
    {
        cout << "Invalid customer ID.\n";
        return;
    }

    cout << "Product ID: ";
    cin >> productID;

    int productIndex =
        findProduct(products, totalProducts, productID);

    if (productIndex == -1)
    {
        cout << "Invalid product ID.\n";
        return;
    }

    cout << "Quantity: ";
    cin >> quantity;

    if (quantity <= 0)
    {
        cout << "Invalid quantity.\n";
        return;
    }

    if (!products[productIndex].checkAvailability(quantity))
    {
        cout << "Product out of stock.\n";
        return;
    }

    double amount =
        products[productIndex].getPrice() * quantity;

    cout << "Total amount: " << amount << endl;

    int method;

    cout << "1. Credit Card\n";
    cout << "2. UPI\n";
    cout << "3. Cash\n";
    cout << "Payment method: ";
    cin >> method;

    if (method < 1 || method > 3)
    {
        cout << "Invalid payment method.\n";
        return;
    }

    Order newOrder;

    newOrder.orderID = orderID;
    newOrder.customerID = customerID;
    newOrder.totalAmount = amount;

    if (method == 1)
    {
        newOrder.paymentMethod = CREDIT_CARD;

        string card;

        cout << "Last 4 digits: ";
        cin >> card;

        if (card.length() != 4)
        {
            cout << "Invalid card details.\n";
            return;
        }

        for (int i = 0; i < 4; i++)
        {
            newOrder.paymentInfo.cardLastFour[i] = card[i];
        }

        newOrder.paymentInfo.cardLastFour[4] = '\0';
    }
    else if (method == 2)
    {
        newOrder.paymentMethod = UPI;

        string upi;

        cout << "UPI ID: ";
        cin >> upi;

        for (int i = 0; i < upi.length() && i < 49; i++)
        {
            newOrder.paymentInfo.upiID[i] = upi[i];
            newOrder.paymentInfo.upiID[i + 1] = '\0';
        }
    }
    else
    {
        newOrder.paymentMethod = CASH;
    }

    int payment;

    cout << "1. Payment Successful\n";
    cout << "2. Payment Failed\n";
    cout << "Payment status: ";
    cin >> payment;

    if (payment == 1)
    {
        newOrder.paymentStatus = SUCCESS;

        products[productIndex].updateStock(-quantity);

        orders[totalOrders] = newOrder;
        totalOrders++;

        cout << "Order created successfully.\n";
    }
    else if (payment == 2)
    {
        newOrder.paymentStatus = FAILED;
        cout << "Payment failed. Order not created.\n";
    }
    else
    {
        cout << "Invalid payment status.\n";
    }
}

void confirmOrder(Order orders[], int totalOrders)
{
    int id;

    cout << "Order ID: ";
    cin >> id;

    int index = findOrder(orders, totalOrders, id);

    if (index == -1)
    {
        cout << "Invalid order ID.\n";
        return;
    }

    if (orders[index].paymentStatus != SUCCESS)
    {
        cout << "Cannot confirm. Payment failed or pending.\n";
        return;
    }

    if (orders[index].orderStatus == CANCELLED)
    {
        cout << "Cannot confirm cancelled order.\n";
        return;
    }

    orders[index].orderStatus = CONFIRMED;

    cout << "Order confirmed.\n";
}

void updateOrder(Order orders[], int totalOrders)
{
    int id;

    cout << "Order ID: ";
    cin >> id;

    int index = findOrder(orders, totalOrders, id);

    if (index == -1)
    {
        cout << "Invalid order ID.\n";
        return;
    }

    if (orders[index].orderStatus == CANCELLED)
    {
        cout << "Cannot update cancelled order.\n";
        return;
    }

    if (orders[index].orderStatus == DELIVERED)
    {
        cout << "Cannot update delivered order.\n";
        return;
    }

    int choice;

    cout << "1. Payment Successful\n";
    cout << "2. Payment Failed\n";
    cout << "3. Mark Delivered\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1)
    {
        orders[index].paymentStatus = SUCCESS;
        cout << "Payment updated.\n";
    }
    else if (choice == 2)
    {
        orders[index].paymentStatus = FAILED;
        cout << "Payment updated.\n";
    }
    else if (choice == 3)
    {
        if (orders[index].paymentStatus != SUCCESS)
        {
            cout << "Payment not successful.\n";
            return;
        }

        if (orders[index].orderStatus != CONFIRMED)
        {
            cout << "Order is not confirmed.\n";
            return;
        }

        orders[index].orderStatus = DELIVERED;

        cout << "Order delivered.\n";
    }
    else
    {
        cout << "Invalid choice.\n";
    }
}

void cancelOrder(Order orders[], int totalOrders)
{
    int id;

    cout << "Order ID: ";
    cin >> id;

    int index = findOrder(orders, totalOrders, id);

    if (index == -1)
    {
        cout << "Invalid order ID.\n";
        return;
    }

    if (orders[index].orderStatus == DELIVERED)
    {
        cout << "Cannot cancel delivered order.\n";
        return;
    }

    if (orders[index].orderStatus == CANCELLED)
    {
        cout << "Order already cancelled.\n";
        return;
    }

    orders[index].orderStatus = CANCELLED;

    cout << "Order cancelled.\n";
}

void makePayment(Order orders[], int totalOrders)
{
    int id;

    cout << "Order ID: ";
    cin >> id;

    int index = findOrder(orders, totalOrders, id);

    if (index == -1)
    {
        cout << "Invalid order ID.\n";
        return;
    }

    if (orders[index].orderStatus == CANCELLED)
    {
        cout << "Cannot pay for cancelled order.\n";
        return;
    }

    if (orders[index].paymentStatus == SUCCESS)
    {
        cout << "Payment already successful.\n";
        return;
    }

    orders[index].paymentStatus = SUCCESS;

    cout << "Payment successful.\n";
}

void updateCustomer(Customer customers[], int totalCustomers)
{
    int id;

    cout << "Customer ID: ";
    cin >> id;

    int index = findCustomer(customers, totalCustomers, id);

    if (index == -1)
    {
        cout << "Invalid customer ID.\n";
        return;
    }

    customers[index].updateCustomer();
}

int main()
{
    Product products[10] =
    {
        Product(101, "Laptop", 55000, 10, ELECTRONICS),
        Product(102, "T-Shirt", 999, 20, CLOTHING),
        Product(103, "C++ Book", 799, 15, BOOKS),
        Product(104, "Rice", 450, 25, GROCERIES)
    };

    int totalProducts = 4;

    Customer customers[10] =
    {
        Customer(1, "Naman", "naman@gmail.com", "9876543210", "Punjab"),
        Customer(2, "Rahul", "rahul@gmail.com", "9876501234", "Delhi")
    };

    int totalCustomers = 2;

    Order orders[20];

    int totalOrders = 0;

    int choice;

    do
    {
        cout << "\n1. Display Products\n";
        cout << "2. Display Customers\n";
        cout << "3. Update Customer\n";
        cout << "4. Create Order\n";
        cout << "5. Update Order\n";
        cout << "6. Confirm Order\n";
        cout << "7. Cancel Order\n";
        cout << "8. Make Payment\n";
        cout << "9. Display Orders\n";
        cout << "10. Exit\n";

        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            displayProducts(products, totalProducts);
        }
        else if (choice == 2)
        {
            displayCustomers(customers, totalCustomers);
        }
        else if (choice == 3)
        {
            updateCustomer(customers, totalCustomers);
        }
        else if (choice == 4)
        {
            createOrder(
                products,
                totalProducts,
                customers,
                totalCustomers,
                orders,
                totalOrders
            );
        }
        else if (choice == 5)
        {
            updateOrder(orders, totalOrders);
        }
        else if (choice == 6)
        {
            confirmOrder(orders, totalOrders);
        }
        else if (choice == 7)
        {
            cancelOrder(orders, totalOrders);
        }
        else if (choice == 8)
        {
            makePayment(orders, totalOrders);
        }
        else if (choice == 9)
        {
            displayOrders(orders, totalOrders);
        }
        else if (choice == 10)
        {
            cout << "Program ended.\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 10);

    return 0;
}
```
