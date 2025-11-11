#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
#include <ctime>  
using namespace std;

const int Juice_Amount = 10;

int Juice_Quantity, Cart_Items = 0, Total_Items = 0;

double Amount_Paid = 0.00, Change = 0.00, Total_Cost = 0.00;

string Juice_Menu[Juice_Amount] =
{
    "Orange Juice", "Apple Juice", "Grape Juice", "Mango Juice", "Pineapple Juice",
    "Pear Juice", "Kiwi Juice", "Melon Juice", "Strawberry Juice", "Blueberry Juice"
};

int Juice_Stock[Juice_Amount] = { 20, 15, 10, 12, 8, 16, 25, 11, 6, 13 };

double Juice_Price[Juice_Amount] =
{
    3.00, 2.50, 3.20, 2.30, 2.90,
    3.70, 4.50, 3.40, 4.00, 4.90
};

string Cart_Name[100];
int Cart_Quantities[100];
double Cart_Price[100];

string GetCurrentDate()
{
    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);
    return string(buffer);
}

void Display_Menu()
{
    cout << "\nWelcome to Juice Vending Machine\n";
    cout << "===== Vending Machine Menu =====\n";
    for (int i = 0; i < Juice_Amount; ++i)
    {
        cout << i + 1 << ". " << Juice_Menu[i] << fixed << setprecision(2) << " - " << "RM" << Juice_Price[i]
            << " (Stock: " << Juice_Stock[i] << " available)" << endl;
    }
    cout << "===============================\n";
}

void Add_Item_To_Cart(int choice, int quantity)
{
    if (choice < 1 || choice > Juice_Amount)
    {
        cout << "Invalid Choice! Please choose a valid item number, thank you (^_^)\n";
        return;
    }

    if (quantity > Juice_Stock[choice - 1])
    {
        cout << "Sorry, we only have " << Juice_Stock[choice - 1] << " units of " << Juice_Menu[choice - 1] << " in stock.\n";
        return;
    }

    bool itemExists = false;
    for (int i = 0; i < Cart_Items; ++i)
    {
        if (Cart_Name[i] == Juice_Menu[choice - 1])
        {
            Cart_Quantities[i] += quantity;
            itemExists = true;
            break;
        }
    }

    if (!itemExists)
    {
        Cart_Name[Cart_Items] = Juice_Menu[choice - 1];
        Cart_Quantities[Cart_Items] = quantity;
        Cart_Price[Cart_Items] = Juice_Price[choice - 1];
        Cart_Items++;
    }

    Juice_Stock[choice - 1] -= quantity;
    cout << quantity << " " << Juice_Menu[choice - 1] << "(s) added to your cart.\n";
}

void Display_Cart()
{
    if (Cart_Items == 0)
    {
        cout << "Your cart is empty.\n";
        return;
    }

    double totalCost = 0.00;
    cout << "\nYour Cart\n";
    for (int i = 0; i < Cart_Items; ++i)
    {
        double itemTotal = Cart_Quantities[i] * Cart_Price[i];
        totalCost += itemTotal;
        cout << Cart_Name[i] << " (x" << Cart_Quantities[i] << ") - RM" << fixed << setprecision(2) << itemTotal << endl;
    }

    cout << "\nTotal Cost: RM" << fixed << setprecision(2) << totalCost << endl;
    Total_Cost = totalCost;
}

void Process_Payment()
{
    cout << "\nPlease enter the amount you will pay: RM " << fixed << setprecision(2);
    cin >> Amount_Paid;

    while (Amount_Paid < Total_Cost)
    {
        double remainingAmount = Total_Cost - Amount_Paid;
        remainingAmount = round(remainingAmount * 100.0) / 100.0;

        cout << "You still have to pay RM " << fixed << setprecision(2) << remainingAmount
            << ".\n" << "Please set an amount above the price : RM ";
        cin >> Amount_Paid;
    }

    if (Amount_Paid >= Total_Cost)
    {
        Change = Amount_Paid - Total_Cost;
        Change = round(Change * 100.0) / 100.0;

        cout << "\n--- Payment Successful ---\n";
        cout << "Amount Paid: " << fixed << setprecision(2) << "RM" << Amount_Paid << endl;
        cout << "Change: " << fixed << setprecision(2) << "RM" << Change << endl;

        cout << "\n--- Receipt ---\n";
        ofstream receiptFile("receipt.txt");
        if (receiptFile.is_open())
        {
            receiptFile << "============================\n";
            receiptFile << "|      Customer Receipt    |\n";
            receiptFile << "============================\n";
            receiptFile << "Date: " << GetCurrentDate() << "\n\n";
            double totalCost = 0.0;
            for (int i = 0; i < Cart_Items; ++i)
            {
                double itemTotal = Cart_Quantities[i] * Cart_Price[i];
                totalCost += itemTotal;
                receiptFile << Cart_Name[i] << " (x" << Cart_Quantities[i] << ") - RM" << fixed << setprecision(2) << itemTotal << endl;
            }
            receiptFile << "----------------------------\n";
            receiptFile << "\nTotal Cost:        RM" << fixed << setprecision(2) << totalCost << endl;
            receiptFile << "Amount Paid:       RM" << fixed << setprecision(2) << Amount_Paid << endl;
            receiptFile << "Change:            RM" << fixed << setprecision(2) << Change << endl;
            receiptFile << "Thank you for your purchase!\n";
            receiptFile << "----------------------------\n";
            receiptFile.close();
            cout << "Receipt saved to 'receipt.txt'.\n";
        }
        else
        {
            cout << "Unable to save receipt to file.\n";
        }
    }
}

int main()
{
    int choice, quantity;
    char userChoice;

    while (true)
    {
        Display_Menu();
        cout << "Enter the number of the juice you want to buy (1-10): ";
        cin >> choice;
        cout << "Enter the quantity: ";
        cin >> quantity;

        if (quantity <= 0)
        {
            cout << "Invalid quantity. Please enter a valid quantity.\n";
            continue;
        }

        Add_Item_To_Cart(choice, quantity);

        cout << "\nDo you want to add more items (Enter Y) or proceed to checkout (Enter N)? (Y/N): ";
        cin >> userChoice;

        if (userChoice == 'N' || userChoice == 'n')
        {
            Display_Cart();
            Process_Payment();
            break;
        }
    }

    return 0;
}