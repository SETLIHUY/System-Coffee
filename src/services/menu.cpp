#include "../../includes/services/MenuService.h"
#include <iostream>   
#include <map>
#include <string>
#include "../../includes/display/Display.h"
#include "../../includes/services/OrderService.h"
#include "../../includes/utils/Utils.h"

using namespace std;

/*===================================================*\
                    Function Hot Coffee
\*===================================================*/
void Hot_Coffee(vector<OrderItem>& cart)
{
    map<string, MenuItem> hot_coffee =
    {
        {"h1", {"Hot Espresso", 1.00, 1.50, 2.00}},
        {"h2", {"Hot Latte", 1.00, 1.50, 2.00}},
        {"h3", {"Hot Mocha", 1.25, 1.75, 2.00}},
        {"h4", {"Hot Cappuccino", 1.50, 1.75, 2.00}},
        {"h5", {"Hot Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Hot Coffee", 29, 29, 70);
    Print_Item(hot_coffee, 70);
    Select_Item(hot_coffee, cart, true);
}

/*===================================================*\
                    Function Ice Coffee
\*===================================================*/
void Ice_Coffee(vector<OrderItem>& cart)
{
    map<string, MenuItem> ice_coffee =
    {
        {"i1", {"Ice Espresso", 1.00, 1.50, 2.00}},
        {"i2", {"Ice Latte", 1.00, 1.50, 2.00}},
        {"i3", {"Ice Mocha", 1.25, 1.75, 2.00}},
        {"i4", {"Ice Cappuccino", 1.50, 1.75, 2.00}},
        {"i5", {"Ice Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Ice Coffee", 29, 29, 70);
    Print_Item(ice_coffee, 70);
    Select_Item(ice_coffee, cart, true);
}

/*===================================================*\
                Function Frappe Coffee
\*===================================================*/
void Frappe_Coffee(vector<OrderItem>& cart)
{
    map<string, MenuItem> frappe_coffee =
    {
        {"fr1", {"Frappe Espresso", 1.00, 1.50, 2.00}},
        {"fr2", {"Frappe Latte", 1.00, 1.50, 2.00}},
        {"fr3", {"Frappe Mocha", 1.25, 1.75, 2.00}},
        {"fr4", {"Frappe Cappuccino", 1.50, 1.75, 2.00}},
        {"fr5", {"Frappe Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Frappe Coffee", 27, 28, 70);
    Print_Item(frappe_coffee, 70);
    Select_Item(frappe_coffee, cart, true);
}

/*===================================================*\
                    Function Fruit Tea
\*===================================================*/
void Fruit_Tea(vector<OrderItem>& cart)
{
    map<string, MenuItem> fruit_tea =
    {
        {"ft1", {"Lemon Jasmine Tea", 0.75, 1.00, 1.25}},
        {"ft2", {"Kiwi Fruit Tea", 0.75, 1.00, 1.25}},
        {"ft3", {"Peach Oolong Tea", 0.75, 1.00, 1.25}},
        {"ft4", {"Strawberry Lemon Tea", 0.75, 1.00, 1.25}},
        {"ft5", {"Peach Strawberry Tea", 0.75, 1.00, 1.25}}
    };
    List_Menu("Fruit Tea", 29, 30, 70);
    Print_Item(fruit_tea, 70);
    Select_Item(fruit_tea, cart, true);
}

/*===================================================*\
                    Function Milk Tea
\*===================================================*/
void Milk_Tea(vector<OrderItem>& cart)
{
    map<string, MenuItem> milk_tea =
    {
        {"mf1", {"Jasmine Milk Tea", 1.00, 1.50, 2.00}},
        {"mf2", {"Pearl Milk Tea", 1.00, 1.50, 2.00}},
        {"mf3", {"Taro Ball Milk Tea", 1.00, 1.50, 2.00}},
        {"mf4", {"Spring Oolong Milk Tea", 1.00, 1.50, 2.00}},
        {"mf5", {"Matcha Latte", 1.00, 1.50, 2.00}}
    };
    List_Menu("Milk Tea", 30, 30, 70);
    Print_Item(milk_tea, 70);
    Select_Item(milk_tea, cart, true);
}

/*===================================================*\
                    Function Coffee
\*===================================================*/
void Coffee(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Hot Coffee\n";
        cout << "2. Ice Coffee\n";
        cout << "3. Frappe Coffee\n";
        cout << "4. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Coffee option: ");

        switch (choice)
        {
            case 1: Hot_Coffee(cart); break;
            case 2: Ice_Coffee(cart); break;
            case 3: Frappe_Coffee(cart); break;
            case 4: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 4);
}

/*===================================================*\
                    Function Tea
\*===================================================*/
void Tea(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Fruit Tea\n";
        cout << "2. Milk Tea\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Tea option: ");

        switch (choice)
        {
            case 1: Fruit_Tea(cart); break;
            case 2: Milk_Tea(cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 3);
}

/*===================================================*\
                    Function Drinks
\*===================================================*/
void Drinks(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Coffee\n";
        cout << "2. Tea\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Drinks option: ");

        switch (choice)
        {
            case 1: Coffee("Coffee", 31, 31, 70, cart); break;
            case 2: Tea("Tea", 32, 33, 70, cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 3);
}

/*===================================================*\
                    Function Food
\*===================================================*/
void Food(vector<OrderItem>& cart)
{
    map<string, MenuItem> food =
    {
        {"f1", {"Pizza", 5.00, 10.00, 15.00}},
        {"f2", {"Burgers", 2.50, 3.50, 4.00}},
        {"f3", {"Tacos", 2.50, 3.50, 4.00}},
        {"f4", {"Sandwiches", 3.00, 4.00, 5.00}},
        {"f5", {"Chicken Nuggets", 3.00, 4.00, 5.00}}
    };
    List_Menu("Food", 32, 32, 70);
    Print_Item(food, 70);
    Select_Item(food, cart, false);
}

/*===================================================*\
                    Function Cake
\*===================================================*/
void Cake(vector<OrderItem>& cart)
{
    map<string, MenuItem> cake =
    {
        {"c1", {"Chocolate Cake", 5.00, 10.00, 15.00}},
        {"c2", {"Tiramisu Cake", 5.00, 10.00, 15.00}},
        {"c3", {"Molten Caramel Cake", 5.00, 10.00, 15.00}},
        {"c4", {"Pistachio Cake", 5.00, 10.00, 15.00}},
        {"c5", {"Cheesecake (Classic)", 5.00, 10.00, 15.00}}
    };
    List_Menu("Cake", 32, 32, 70);
    Print_Item(cake, 70);
    Select_Item(cake, cart, false);
}

/*===================================================*\
                    Function Foods
\*===================================================*/
void Foods(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Food\n";
        cout << "2. Cake\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Foods option: ");

        switch (choice)
        {
            case 1: Food(cart); break;
            case 2: Cake(cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 3);
}

/*===================================================*\
                    Function Order
\*===================================================*/
void Order_Menu(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "Session: " << currentSession
             << " | Customer: " << Format_Customer_ID(customerId)
             << " | Discount: " << discountPercent << "%\n";
        cout << "1. Foods\n";
        cout << "2. Drinks\n";
        cout << "3. View Receipt\n";
        cout << "4. Apply Discount\n";
        cout << "5. Checkout (New Customer)\n";
        cout << "6. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Order option: ");

        switch (choice)
        {
            case 1: Foods("Foods", 31, 32, 70, cart); break;
            case 2: Drinks("Drinks", 31, 31, 70, cart); break;
            case 3: Print_Receipt(cart, customerId, discountPercent); break;
            case 4: Apply_Discount(discountPercent); break;
            case 5: Checkout_Order(cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 6: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 6);
}
