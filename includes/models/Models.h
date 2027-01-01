#ifndef MODELS_H
#define MODELS_H
#include <string>
using namespace std;

/*===================*\
    Struct MenuItem
\*===================*/
struct MenuItem
{
    string name;
    double priceS;
    double priceM;
    double priceL;
};

/*===================*\
    Struct OrderItem
\*===================*/
struct OrderItem
{
    string id;
    string name;
    string size;
    string sugar;
    double price;
    int quantity;
    double total;
};

/*===================*\
  Struct SessionSale
\*===================*/
struct SessionSale
{
    string session;
    string customerId;
    double unitTotal;
    double discountPercent;
    double grandTotal;
};

#endif
