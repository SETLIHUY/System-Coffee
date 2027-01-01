#ifndef DATABASE_H
#define DATABASE_H
#include <string>
#include <vector>
#include "../models/Models.h"

using namespace std;

void Save_Order_To_CSV(const vector<OrderItem>& cart, int customerId, double discountPercent);
void Save_Session_Sale_To_CSV(const SessionSale& sale);
void Load_Session_Sales_From_CSV(vector<SessionSale>& sessionSales);
int Get_Last_Customer_Id();

#endif
