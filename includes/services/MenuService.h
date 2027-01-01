#ifndef MENU_H
#define MENU_H
#include <string>
#include <vector>
#include "../models/Models.h"
using namespace std;

void Hot_Coffee(vector<OrderItem>& cart);
void Ice_Coffee(vector<OrderItem>& cart);
void Frappe_Coffee(vector<OrderItem>& cart);
void Fruit_Tea(vector<OrderItem>& cart);
void Milk_Tea(vector<OrderItem>& cart);
void Coffee(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart);
void Tea(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart);
void Drinks(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart);
void Food(vector<OrderItem>& cart);
void Cake(vector<OrderItem>& cart);
void Foods(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart);
void Order_Menu(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession);

#endif
