#include <iostream>
#include <string>
#include <vector>
using namespace std;
class MenuItem
{
private:
    int itemID;
    string itemName;
    string category;
    double itemPrice;
    bool available;

public:
    MenuItem(int id, string name, string cat, double price, bool av = true)
    {
        if (name.empty())
        {
            cout << "Invalid item name." << endl;
            this->itemName = "Unknown";
        }
        else
        {
            this->itemName = name;
        }
        if (price < 0)
        {
            cout << "Invalid item price." << endl;
            this->itemPrice = 0;
        }
        else
        {
            this->itemPrice = price;
        }
        if (id <= 0)
        {
            cout << "Invalid item id." << endl;
            this->itemID = 0;
        }
        else
        {
            this->itemID = id;
        }
        this->category = cat;
        this->available = av;
    }
    int getID() const
    {
        return itemID;
    }
    string getName() const
    {
        return itemName;
    }
    string getCategory() const
    {
        return category;
    }
    double getPrice() const
    {
        return itemPrice;
    }
    bool getAvailability() const
    {
        return available;
    }

    void update_availability(bool av)
    {
        this->available = av;
    }
    void displayItem() const
    {
        cout << "Item id: " << itemID
             << "\nItem Name: " << itemName
             << "\nItem Price: " << itemPrice
             << "\nItem Category: " << category
             <<endl
             << (available ? "Available" : "Not Available");
    }
};

class OrderItem
{
private:
    MenuItem *item;
    int quantity;

public:
    OrderItem(MenuItem *i, int q)
    {
        this->quantity = q;
        this->item = i;
    }
    double calculateLineTotal() const
    {
        return item->getPrice() * quantity;
    }

    int getItemID() const
    {
        return item->getID();
    }

    void display() const
    {
        cout << item->getName()
             << " x " << quantity
             << " = " << calculateLineTotal()
             << endl;
    }
};
class Order
{
private:
    int orderID;
    string customer;
    vector<OrderItem> items;
    string status;
    double total;

public:
    Order(int id, string cus)
    {
        this->orderID = id;
        this->customer = cus;
        this->status = "Pending";
        this->total = 0;
    }
    int getID() const
    {
        return orderID;
    }
    string getCustomer() const
    {
        return customer;
    }
    double getTotal() const
    {
        return total;
    }
    string getStatus() const
    {
        return status;
    }

    void calculateTotal()
    {
        total = 0;

        for (auto i = items.begin(); i != items.end(); i++)
        {
            total += i->calculateLineTotal();
        }
    }

    bool addItem(MenuItem *item, int quantity)
    {
        if (status == "Completed")
        {
            cout << "Cann't edit completed order." << endl;
            return false;
        }
        if (quantity <= 0)
        {
            cout << "Quantity must be greater than zero." << endl;
            return false;
        }
        if (!item->getAvailability())
        {
            cout << "Item unavailable." << endl;
            return false;
        }
        if (item == nullptr)
        {
            cout << "Invalid menu item." << endl;
            return false;
        }
        items.push_back(OrderItem(item, quantity));
        calculateTotal();
        return true;
    }

    bool removeItem(int itemID)
    {
        if (status == "Completed")
        {
            cout << "Cann't edit completed order." << endl;
            return false;
        }

        for (auto i = items.begin(); i != items.end(); i++)
        {
            if (i->getItemID() == itemID)
            {
                items.erase(i);
                calculateTotal();
                return true;
            }
        }

        cout << "Item not found in order." << endl;
        return false;
    }

    bool confirmOrder()
    {
        if (items.empty())
        {
            cout << "Order must contain at least one item." << endl;
            return false;
        }
        return true;
    }
    bool changeStatus(string newStatus)
    {
        if (status == "Pending" && newStatus == "Preparing")
        {
            status = newStatus;
            return true;
        }

        if (status == "Preparing" && newStatus == "Ready")
        {
            status = newStatus;
            return true;
        }

        if (status == "Ready" && newStatus == "Completed")
        {
            status = newStatus;
            return true;
        }
        cout << "Invalid status transition." << endl;
        return false;
    }

    void displayReceipt() const
    {
        cout << "\t\tReceipt\t\t\n";
        cout << "Order ID: " << orderID << endl;
        cout << "Customer/Table: " << customer << endl;
        cout << "Status: " << status << endl;
        for (const auto &item : items)
        {
            item.display();
        }
        cout << "Total Bill: " << total << endl;
        cout << "==========" << endl;
    }
};

class Restaurant
{
private:
    vector<MenuItem> menu;
    vector<Order> orders;

public:
    bool itemExist(int id)
    {
        for (auto &item : menu)
        {
            if (item.getID() == id)
            {
                return true;
            }
        }
        return false;
    }
    bool orderExist(int id)
    {
        for (auto &order : orders)
        {
            if (order.getID() == id)
            {
                return true;
            }
        }
        return false;
    }
    void addMenuItem(MenuItem item)
    {
        if (itemExist(item.getID()))
        {
            cout << "Duplicate Menu Item ID." << endl;
            return;
        }
        menu.push_back(item);
    }

    MenuItem *searchMenu(int id)
    {
        for (auto &item : menu)
        {
            if (item.getID() == id)
            {
                return &item;
            }
        }
        return nullptr;
    }
    void createOrder(int id, string customer)
    {
        if (orderExist(id))
        {
            cout << "Duplicate Order ID." << endl;
            return;
        }
        orders.push_back(Order(id, customer));
    }

    Order *findOrder(int id)
    {
        for (auto &order : orders)
        {
            if (order.getID() == id)
            {
                return &order;
            }
        }
        return nullptr;
    }

    void displayPendingOrders()
    {
        cout << "\nPending Orders\n";
        for (auto &order : orders)
        {
            if (order.getStatus() != "Completed")
            {
                cout << "Order ID: "
                     << order.getID()
                     << "\nStatus: "
                     << order.getStatus()
                     << endl;
            }
        }
    }
};
int main()
{
    Restaurant restaurant;

    cout << "\n--- Creating Menu Items ---\n";

    restaurant.addMenuItem(MenuItem(101, "Burger", "Fast Food", 10));
    restaurant.addMenuItem(MenuItem(102, "Pizza", "Fast Food", 15));
    restaurant.addMenuItem(MenuItem(103, "Pasta", "Italian", 12));

    MenuItem unavailable(104, "Fries", "Snack", 5, false);

    restaurant.addMenuItem(unavailable);

    cout << "\n--- Search Menu Item ---\n";

    MenuItem *item = restaurant.searchMenu(102);

    if (item)
        item->displayItem();

    cout << "\n--- Create Order ---\n";

    restaurant.createOrder(1, "Table-5");

    Order *order = restaurant.findOrder(1);

    if (order)
    {
        order->addItem(restaurant.searchMenu(101), 2);
        order->addItem(restaurant.searchMenu(102), 3);

        cout << "\nInvalid Quantity Test:\n";
        order->addItem(restaurant.searchMenu(103), 0);

        cout << "\nUnavailable Item Test:\n";
        order->addItem(restaurant.searchMenu(104), 1);

        order->displayReceipt();

        cout << "\n--- Remove Item ---\n";
        order->removeItem(101);

        order->displayReceipt();

        cout << "\n--- Invalid Status Change ---\n";
        order->changeStatus("Ready");

        cout << "\n--- Valid Status Changes ---\n";

        order->changeStatus("Preparing");
        order->changeStatus("Ready");
        order->changeStatus("Completed");

        order->displayReceipt();

        cout << "\n--- Edit Completed Order ---\n";
        order->addItem(restaurant.searchMenu(103), 2);

        cout << "\n--- Invalid Transition After Completion ---\n";
        order->changeStatus("Preparing");
    }

    cout << "\n--- Pending Orders ---\n";
    restaurant.displayPendingOrders();

    return 0;
}