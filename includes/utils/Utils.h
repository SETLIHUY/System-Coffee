#ifndef UTILS_H
#define UTILS_H
#include <string>
using namespace std;

int Get_Valid_Int(const string& prompt);
double Get_Valid_Double(const string& prompt);
string To_Lower(string text);
string Get_Current_DateTime();
string Format_Customer_ID(int customerId);
void Select_Session(string& currentSession);

#endif
