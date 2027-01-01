#include "../../includes/database/Database.h"
#include <cctype>       // isdigit
#include <fstream>      // File input and output
#include <iomanip>      // Format output (setprecision)
#include <iostream>     
#include <sstream>      // String parsing (istringstream)
#include "../../includes/utils/Utils.h"
using namespace std;

/*===================================================*\
            Helper: Auto-Save Order to CSV
\*===================================================*/
void Save_Order_To_CSV(const vector<OrderItem>& cart, int customerId, double discountPercent)
{
    const string filename = "sales_history.csv";

    ifstream checkFile(filename);
    bool isEmpty = (!checkFile.is_open() || checkFile.peek() == ifstream::traits_type::eof());
    checkFile.close();

    ofstream outFile(filename, ios::app);
    if (!outFile.is_open())
    {
        cout << "Error: Could not open " << filename << " to save order.\n";
        return;
    }

    if (isEmpty)
    {
        outFile << "Customer_ID,Date_Time,Item_ID,Item_Name,Size,Sugar,Price,Quantity,Item_Total,Discount_Percent,Order_Subtotal,Order_Discount_Amount,Order_Grand_Total\n";
    }

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        subtotal += cart[i].total;
    }
    double discountAmount = subtotal * (discountPercent / 100.0);
    double grandTotal = subtotal - discountAmount;

    string custIdStr = Format_Customer_ID(customerId);
    string dateTimeStr = Get_Current_DateTime();

    outFile << fixed << setprecision(2);
    for (size_t i = 0; i < cart.size(); ++i)
    {
        const OrderItem& item = cart[i];
        outFile << custIdStr << ","
                << "\"" << dateTimeStr << "\","
                << item.id << ","
                << "\"" << item.name << "\","
                << item.size << ","
                << item.sugar << ","
                << item.price << ","
                << item.quantity << ","
                << item.total << ","
                << discountPercent << ","
                << subtotal << ","
                << discountAmount << ","
                << grandTotal << "\n";
    }

    outFile.close();
    cout << "Order auto-saved to " << filename << "!\n";
}

/*===================================================*\
       Helper: Save Session Summary to Excel CSV
\*===================================================*/
void Save_Session_Sale_To_CSV(const SessionSale& sale)
{
    const string filename = "session_sales.csv";

    ifstream checkFile(filename);
    bool isEmpty = (!checkFile.is_open() || checkFile.peek() == ifstream::traits_type::eof());
    checkFile.close();

    ofstream outFile(filename, ios::app);
    if (!outFile.is_open())
    {
        cout << "Error: Could not open " << filename << " to save session sale.\n";
        return;
    }

    if (isEmpty)
    {
        outFile << "Session,ID-CUS,Unit Total ($),Discount (%),Grand Total ($)\n";
    }

    outFile << fixed << setprecision(2);
    outFile << sale.session << ","
            << sale.customerId << ","
            << sale.unitTotal << ","
            << sale.discountPercent << ","
            << sale.grandTotal << "\n";

    outFile.close();
    cout << "Session sale auto-saved to " << filename << "!\n";
}

/*===================================================*\
      Helper: Trim trailing carriage return
\*===================================================*/
static string Trim_CR(string line)
{
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
    return line;
}

/*===================================================*\
      Helper: Load Session Sales from CSV
\*===================================================*/
void Load_Session_Sales_From_CSV(vector<SessionSale>& sessionSales)
{
    ifstream inFile("session_sales.csv");
    if (!inFile.is_open())
    {
        return;
    }

    string line;
    bool firstLine = true;
    while (getline(inFile, line))
    {
        line = Trim_CR(line);
        if (line.empty())
        {
            continue;
        }
        if (firstLine)
        {
            firstLine = false;
            // Skip the header row if present
            if (line.rfind("Session,", 0) == 0)
            {
                continue;
            }
        }

        istringstream ss(line);
        string session, customerId, unitTotal, discountPercent, grandTotal;
        if (!getline(ss, session, ',')) continue;
        if (!getline(ss, customerId, ',')) continue;
        if (!getline(ss, unitTotal, ',')) continue;
        if (!getline(ss, discountPercent, ',')) continue;
        if (!getline(ss, grandTotal, ',')) continue;

        try
        {
            SessionSale sale;
            sale.session = session;
            sale.customerId = customerId;
            sale.unitTotal = stod(unitTotal);
            sale.discountPercent = stod(discountPercent);
            sale.grandTotal = stod(grandTotal);
            sessionSales.push_back(sale);
        }
        catch (...)
        {
            // Skip malformed row
        }
    }
}

/*===================================================*\
      Helper: Extract highest CUS-xxx id from a line
\*===================================================*/
static int Extract_Max_Customer_Id(const string& text)
{
    int maxId = 0;
    size_t pos = 0;
    while ((pos = text.find("CUS-", pos)) != string::npos)
    {
        pos += 4;
        size_t end = pos;
        while (end < text.size() && isdigit(static_cast<unsigned char>(text[end])))
        {
            ++end;
        }
        if (end > pos)
        {
            int id = stoi(text.substr(pos, end - pos));
            if (id > maxId)
            {
                maxId = id;
            }
        }
    }
    return maxId;
}

/*===================================================*\
      Helper: Find last used customer id
\*===================================================*/
int Get_Last_Customer_Id()
{
    int maxId = 0;
    const char* files[] = {"sales_history.csv", "session_sales.csv"};

    for (size_t f = 0; f < 2; ++f)
    {
        ifstream inFile(files[f]);
        if (!inFile.is_open())
        {
            continue;
        }
        string line;
        while (getline(inFile, line))
        {
            int id = Extract_Max_Customer_Id(line);
            if (id > maxId)
            {
                maxId = id;
            }
        }
    }
    return maxId;
}
