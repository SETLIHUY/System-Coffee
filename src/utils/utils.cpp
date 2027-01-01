#include "../../includes/utils/Utils.h"
#include <cctype>       // Character conversion (tolower, toupper)
#include <cstdlib>      // exit
#include <ctime>        // Current date and time
#include <iomanip>      // Format output (setw, setprecision)
#include <iostream>     
#include <limits>       // Input stream limits
#include <sstream>      // String formatting (ostringstream)

using namespace std;

/*===================================================*\
            Helper: Safe Integer Input
\*===================================================*/
int Get_Valid_Int(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof())
        {
            cout << "\nEnd of input detected. Exiting...\n";
            exit(0);
        }
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

/*===================================================*\
            Helper: Safe Double Input
\*===================================================*/
double Get_Valid_Double(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof())
        {
            cout << "\nEnd of input detected. Exiting...\n";
            exit(0);
        }
        cout << "Invalid input! Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

/*===================================================*\
            Helper: Lowercase String
\*===================================================*/
string To_Lower(string text)
{
    for (size_t i = 0; i < text.length(); ++i)
    {
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

/*===================================================*\
        Helper: Current Date & Time
        Format: M/D/YYYY | HH:MM:SS
\*===================================================*/
string Get_Current_DateTime()
{
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);

    ostringstream oss;
    oss << (ltm->tm_mon + 1) << "/" << ltm->tm_mday << "/" << (1900 + ltm->tm_year)
        << " | "
        << setw(2) << setfill('0') << ltm->tm_hour << ":"
        << setw(2) << setfill('0') << ltm->tm_min << ":"
        << setw(2) << setfill('0') << ltm->tm_sec;
    return oss.str();
}

/*===================================================*\
        Function Select_Session (Manual)
\*===================================================*/
void Select_Session(string& currentSession)
{
    while (true)
    {
        cout << "\n==================== Select Session ====================\n";
        cout << "1. Morning\n";
        cout << "2. Afternoon\n";
        cout << "3. Evening\n";
        cout << "========================================================\n";
        int choice = Get_Valid_Int("Choose session (1-3): ");

        if (choice == 1) { currentSession = "Morning"; break; }
        if (choice == 2) { currentSession = "Afternoon"; break; }
        if (choice == 3) { currentSession = "Evening"; break; }
        cout << "Invalid choice! Please select 1, 2, or 3.\n";
    }
    cout << "Active session set to: " << currentSession << "\n";
}

/*===================================================*\
            Helper: Format Customer ID
\*===================================================*/
string Format_Customer_ID(int customerId)
{
    ostringstream oss;
    oss << "CUS-" << setw(3) << setfill('0') << customerId;
    return oss.str();
}
