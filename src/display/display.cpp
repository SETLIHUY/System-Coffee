#include "../../includes/display/Display.h"
#include <iomanip>      // Format output (setw, setprecision)
#include <iostream>     
#include <sstream>      // String formatting (ostringstream)
#include "../../includes/utils/Utils.h"
using namespace std;

/*===================================================*\
                    Function List_Menu
\*===================================================*/
void List_Menu(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal)
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << left << "|"
         << setw(10) << "ID"
         << setw(25) << "Item"
         << setw(11) << "S"
         << setw(11) << "M"
         << setw(11) << "L" << "|" << "\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function List_Receipt
\*===================================================*/
void List_Receipt(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, int customerId)
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << left << "| " << setw(82) << ("ID_Customer : " + Format_Customer_ID(customerId)) << "|\n";
    cout << left << "| " << setw(82) << ("Date & Time : " + Get_Current_DateTime()) << "|\n";
    cout << string(Multi_Equal, '=') << "\n";
    cout << left << "|"
         << setw(8)  << "ID"
         << setw(25) << "Item"
         << setw(10) << "Size"
         << setw(10) << "Sugar"
         << setw(10) << "Price"
         << setw(10) << "Quantity"
         << setw(10) << "Total" << "|" << "\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function List_Option
\*===================================================*/
void List_Option(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, const string& currentSession)
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << "Active Session: " << currentSession << "\n";
    cout << string(Multi_Equal, '-') << "\n";
    cout << "1. Order\n";
    cout << "2. View Receipt\n";
    cout << "3. Checkout (New Customer)\n";
    cout << "4. Apply Discount\n";
    cout << "5. View Session Sales (Excel Report)\n";
    cout << "6. Change Session (Morning / Afternoon / Evening)\n";
    cout << "7.\n";
    cout << "8.\n";
    cout << "9.\n";
    cout << "10.\n";
    cout << "11. Exit System\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function Print_Item
\*===================================================*/
void Print_Item(const map<string, MenuItem>& menu, int Multi_Equal)
{
    cout << fixed << setprecision(2);
    for (const auto& pair : menu)
    {
        const string& id = pair.first;
        const MenuItem& item = pair.second;
        cout << left << "|"
             << setw(10) << id
             << setw(25) << item.name
             << "$" << setw(10) << item.priceS
             << "$" << setw(10) << item.priceM
             << "$" << setw(10) << item.priceL << "|" << "\n";
    }
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function Print_Receipt
\*===================================================*/
void Print_Receipt(const vector<OrderItem>& cart, int customerId, double discountPercent)
{
    if (cart.empty())
    {
        cout << "\nYour receipt is empty. Please order an item first.\n";
        return;
    }

    List_Receipt("Receipt", 38, 38, 85, customerId);
    cout << fixed << setprecision(2);

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        const OrderItem& order = cart[i];
        cout << left << "|"
             << setw(8)  << order.id
             << setw(25) << order.name
             << setw(10) << order.size
             << setw(10) << order.sugar
             << "$" << setw(9) << order.price
             << setw(10) << order.quantity
             << "$" << setw(9) << order.total << "|" << "\n";
        subtotal += order.total;
    }

    double discountAmount = subtotal * (discountPercent / 100.0);
    double grandTotal = subtotal - discountAmount;

    ostringstream discLabel;
    discLabel << "Discount (" << discountPercent << "%):";

    cout << string(85, '=') << "\n";
    cout << left << "|"
         << setw(73) << "Subtotal:"
         << "$" << setw(9) << subtotal << "|" << "\n";
    cout << left << "|"
         << setw(73) << discLabel.str()
         << "-$" << setw(8) << discountAmount << "|" << "\n";
    cout << left << "|"
         << setw(73) << "Grand Total:"
         << "$" << setw(9) << grandTotal << "|" << "\n";
    cout << string(85, '=') << "\n";
}

/*===================================================*\
            Function Print_Session_Sales
\*===================================================*/
void Print_Session_Sales(const vector<SessionSale>& sessionSales)
{
    if (sessionSales.empty())
    {
        cout << "\nNo completed sales yet.\n";
        return;
    }

    cout << "\n======================== Session Sales Report ========================\n";
    cout << left << "|"
         << setw(12) << "Session"
         << setw(12) << "ID-CUS"
         << setw(16) << "Unit Total ($)"
         << setw(14) << "Discount (%)"
         << setw(16) << "Grand Total ($)" << "|\n";
    cout << string(72, '=') << "\n";

    cout << fixed << setprecision(2);
    double morningTotal = 0.0, afternoonTotal = 0.0, eveningTotal = 0.0;

    for (size_t i = 0; i < sessionSales.size(); ++i)
    {
        const SessionSale& s = sessionSales[i];
        cout << left << "|"
             << setw(12) << s.session
             << setw(12) << s.customerId
             << setw(16) << s.unitTotal
             << setw(14) << s.discountPercent
             << setw(16) << s.grandTotal << "|\n";

        if (s.session == "Morning") morningTotal += s.grandTotal;
        else if (s.session == "Afternoon") afternoonTotal += s.grandTotal;
        else if (s.session == "Evening") eveningTotal += s.grandTotal;
    }

    cout << string(72, '=') << "\n";
    cout << "Morning Total   : $" << morningTotal << "\n";
    cout << "Afternoon Total : $" << afternoonTotal << "\n";
    cout << "Evening Total   : $" << eveningTotal << "\n";
    cout << string(72, '=') << "\n";
}
