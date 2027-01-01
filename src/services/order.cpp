#include "../../includes/services/OrderService.h"
#include <cctype>       // toupper
#include <cstdlib>      // exit
#include <iostream>    
#include <limits>       // numeric_limits
#include "../../includes/database/Database.h"
#include "../../includes/display/Display.h"
#include "../../includes/utils/Utils.h"

using namespace std;

/*===================================================*\
                Function Apply_Discount
\*===================================================*/
void Apply_Discount(double& discountPercent)
{
    while (true)
    {
        double input = Get_Valid_Double("Enter discount percentage for this order (0 - 100): ");
        if (input >= 0.0 && input <= 100.0)
        {
            discountPercent = input;
            cout << "Discount set to " << discountPercent << "% for this order.\n";
            return;
        }
        cout << "Invalid discount! Please enter a value between 0 and 100.\n";
    }
}

/*===================================================*\
                Function Checkout_Order
\*===================================================*/
void Checkout_Order(vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession)
{
    if (cart.empty())
    {
        cout << "\nNo items in cart to checkout.\n";
        return;
    }

    Print_Receipt(cart, customerId, discountPercent);
    Save_Order_To_CSV(cart, customerId, discountPercent);

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        subtotal += cart[i].total;
    }
    double grandTotal = subtotal - (subtotal * (discountPercent / 100.0));

    SessionSale sale;
    sale.session = currentSession;
    sale.customerId = Format_Customer_ID(customerId);
    sale.unitTotal = subtotal;
    sale.discountPercent = discountPercent;
    sale.grandTotal = grandTotal;

    sessionSales.push_back(sale);
    Save_Session_Sale_To_CSV(sale);

    cout << "Order completed for " << sale.customerId << " (" << currentSession << " session)! Thank you!\n";
    cart.clear();
    discountPercent = 0.0;
    customerId++;
    cout << "Next customer ID: " << Format_Customer_ID(customerId) << "\n";
}

/*===================================================*\
                    Function Select_Item
\*===================================================*/
void Select_Item(const map<string, MenuItem>& menu, vector<OrderItem>& cart, bool isDrink)
{
    while (true)
    {
        string id;
        cout << "Enter Item ID to order (or 0 to go back): ";
        if (!(cin >> id))
        {
            if (cin.eof())
            {
                cout << "\nEnd of input detected. Exiting...\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (id == "0")
        {
            return;
        }

        id = To_Lower(id);
        map<string, MenuItem>::const_iterator it = menu.find(id);
        if (it == menu.end())
        {
            cout << "Invalid Item ID! Please try again.\n";
            continue;
        }

        const MenuItem& selected = it->second;

        // Validate Size
        string sizeInput;
        char sizeChar = ' ';
        double unitPrice = 0.0;
        while (true)
        {
            cout << "Enter Size (S / M / L): ";
            cin >> sizeInput;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (sizeInput.length() == 1)
            {
                sizeChar = static_cast<char>(toupper(static_cast<unsigned char>(sizeInput[0])));
                if (sizeChar == 'S') { unitPrice = selected.priceS; break; }
                if (sizeChar == 'M') { unitPrice = selected.priceM; break; }
                if (sizeChar == 'L') { unitPrice = selected.priceL; break; }
            }
            cout << "Invalid size! Please enter S, M, or L.\n";
        }

        // Validate Sugar (only for drinks)
        string sugarLevel = "N/A";
        if (isDrink)
        {
            while (true)
            {
                int sugarChoice = Get_Valid_Int("Select Sugar (0, 25, 50, 75, 100): ");
                if (sugarChoice == 0 || sugarChoice == 25 || sugarChoice == 50 ||
                    sugarChoice == 75 || sugarChoice == 100)
                {
                    sugarLevel = to_string(sugarChoice) + "%";
                    break;
                }
                cout << "Invalid sugar level! Choose 0, 25, 50, 75, or 100.\n";
            }
        }

        // Validate Quantity
        int qty = 0;
        while (true)
        {
            qty = Get_Valid_Int("Enter Quantity: ");
            if (qty > 0)
            {
                break;
            }
            cout << "Quantity must be greater than 0.\n";
        }

        string sizeStr(1, sizeChar);

        // Merge with existing cart item if ID, size, and sugar match
        bool merged = false;
        for (size_t i = 0; i < cart.size(); ++i)
        {
            if (cart[i].id == id && cart[i].size == sizeStr && cart[i].sugar == sugarLevel)
            {
                cart[i].quantity += qty;
                cart[i].total = cart[i].price * cart[i].quantity;
                merged = true;
                break;
            }
        }

        if (!merged)
        {
            OrderItem newOrder;
            newOrder.id = id;
            newOrder.name = selected.name;
            newOrder.size = sizeStr;
            newOrder.sugar = sugarLevel;
            newOrder.price = unitPrice;
            newOrder.quantity = qty;
            newOrder.total = unitPrice * qty;
            cart.push_back(newOrder);
        }

        cout << "Added " << qty << "x " << selected.name << " (" << sizeChar << ") to receipt!\n\n";
    }
}
