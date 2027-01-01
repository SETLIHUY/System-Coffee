#ifndef DISPLAY_H
#define DISPLAY_H
#include <map>
#include <string>
#include <vector>
#include "../models/Models.h"

using namespace std;

void List_Menu(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal);
void List_Receipt(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, int customerId);
void List_Option(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, const string& currentSession);
void Print_Item(const map<string, MenuItem>& menu, int Multi_Equal);
void Print_Receipt(const vector<OrderItem>& cart, int customerId, double discountPercent);
void Print_Session_Sales(const vector<SessionSale>& sessionSales);

#endif
