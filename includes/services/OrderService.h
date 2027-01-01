#ifndef ORDER_H
#define ORDER_H

#include <map>
#include <string>
#include <vector>

#include "../models/Models.h"

using namespace std;

void Apply_Discount(double& discountPercent);
void Select_Item(const map<string, MenuItem>& menu, vector<OrderItem>& cart, bool isDrink);
void Checkout_Order(vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession);

#endif
