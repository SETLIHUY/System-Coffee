#include <iostream>
#include <string>
#include <vector>
#include "../includes/database/Database.h"
#include "../includes/display/Display.h"
#include "../includes/models/Models.h"
#include "../includes/services/MenuService.h"
#include "../includes/services/OrderService.h"
#include "../includes/utils/Utils.h"

using namespace std;

/*===================================================*\
                        Main
\*===================================================*/
int main()
{
    vector<OrderItem> cart;
    vector<SessionSale> sessionSales;
    string currentSession;
    double discountPercent = 0.0;
    int choice = 0;

    // Load previous saved sales so reports and customer IDs continue across runs
    Load_Session_Sales_From_CSV(sessionSales);
    int customerId = Get_Last_Customer_Id() + 1;

    // Cashier selects initial session at startup
    Select_Session(currentSession);

    do
    {
        List_Option("System Management Coffee", 22, 22, 70, currentSession);
        choice = Get_Valid_Int("Enter your choice: ");

        switch (choice)
        {
            case 1: Order_Menu("Order", 31, 32, 70, cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 2: Print_Receipt(cart, customerId, discountPercent); break;
            case 3: Checkout_Order(cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 4: Apply_Discount(discountPercent); break;
            case 5: Print_Session_Sales(sessionSales); break;
            case 6: Select_Session(currentSession); break;
            case 11: cout << "Exit successful!\n"; break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 11);

    return 0;
}
