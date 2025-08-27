#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace std;

struct Stock {
    string name;
    double price;
};

int main() {
    srand(time(0));
    
    vector<Stock> stocks = {
        {"Reliance", 2951.50},
        {"TCS", 3850.75},
        {"HDFC_Bank", 1650.25},
        {"Infosys", 1870.30},
        {"ICICI_Bank", 1120.40},
        {"HUL", 2453.60},
        {"Bajaj_Finance", 7850.35},
        {"SBI", 750.80},
        {"Airtel", 1125.90},
        {"ITC", 430.45},
        {"Axis_Bank", 990.60},
        {"Kotak_Bank", 1750.25},
        {"L&T", 3259.40},
        {"Asian_Paints", 3150.75},
        {"Maruti", 8900.20},
        {"HCL_Tech", 1250.30},
        {"Sun_Pharma", 980.45},
        {"Tata_Steel", 1350.60},
        {"NTPC", 320.25},
        {"Power_Grid", 280.90}
    };
    
    
    map<string, int> portfolio;
    double balance = 1000000.0;
    
    cout << "Welcome to Stock Trading Simulator!\n";
    cout << "You have 10,00,000 to start trading.\n\n";
    cout << "Available commands:\n";
    cout << "show         - Show current stock prices\n";
    cout << "buy <qty> <company>  - Buy stocks\n";
    cout << "sell <qty> <company> - Sell stocks\n";
    cout << "portfolio    - Show your portfolio\n";
    cout << "exit         - Exit the program\n\n";
    cout << "Example: buy 5 Reliance, sell 3 TCS\n\n";
    
    string command;
    
    while (true) {
        cout << "\nEnter command: ";
        getline(cin, command);
        
        if (command.empty()) continue;
        
        string firstWord = command.substr(0, command.find(' '));
        
        if (firstWord == "exit") {
            cout << "Thank you for trading!\n";
            break;
        }
        else if (firstWord == "show") {
            for (auto& stock : stocks) {
                double change = (rand() % 100 - 50) / 10.0;
                stock.price = max(10.0, stock.price + change);
            }
            
            cout << "\nCurrent Stock Prices:\n";
            cout << "----------------------------\n";
            cout << setw(15) << left << "Company" 
                 << setw(10) << right << "Price " 
                 << endl;
            cout << "----------------------------\n";
            
            for (const auto& stock : stocks) {
                cout << setw(15) << left << stock.name
                     << setw(10) << right << fixed << setprecision(2) << stock.price
                     << endl;
            }
            cout << "----------------------------\n";
        }
        else if (firstWord == "buy") {
            stringstream ss(command);
            string cmd;
            int quantity;
            string companyName;
            
            ss >> cmd >> quantity >> companyName;
            
            if (companyName.empty()) {
                cout << "Error: Please specify company name. Example: buy 5 Reliance\n";
                continue;
            }
            
            
            double currentPrice = 0.0;
            for (const auto& stock : stocks) {
                if (stock.name == companyName) {
                    currentPrice = stock.price;
                    break;
                }
            }
            
            if (currentPrice == 0.0) {
                cout << "Error: Company '" << companyName << "' not found. Use exact name from 'show' command.\n";
                continue;
            }
            
            double totalCost = quantity * currentPrice;
            
            if (totalCost > balance) {
                cout << "Error: Need " << totalCost << " but only have " << balance << "\n";
                continue;
            }
            
        
            portfolio[companyName] += quantity;
            balance -= totalCost;
            
            cout << "Bought " << quantity << " shares of " << companyName 
                 << " at " << currentPrice << " per share\n";
            cout << "Total cost: " << totalCost << "\n";
            cout << "Remaining balance: " << balance << "\n";
        }
        else if (firstWord == "sell") {
            stringstream ss(command);
            string cmd;
            int quantity;
            string companyName;
            
            ss >> cmd >> quantity >> companyName;
            
            if (companyName.empty()) {
                cout << "Error: Please specify company name. Example: sell 3 TCS\n";
                continue;
            }
            
        
            if (portfolio.find(companyName) == portfolio.end()) {
                cout << "Error: You don't own any shares of " << companyName << "\n";
                continue;
            }
            
            if (portfolio[companyName] < quantity) {
                cout << "Error: You only own " << portfolio[companyName] 
                     << " shares of " << companyName << "\n";
                continue;
            }
            
        
            double currentPrice = 0.0;
            for (const auto& stock : stocks) {
                if (stock.name == companyName) {
                    currentPrice = stock.price;
                    break;
                }
            }
            
            double totalValue = quantity * currentPrice;
            
        
            portfolio[companyName] -= quantity;
            if (portfolio[companyName] == 0) {
                portfolio.erase(companyName);
            }
            balance += totalValue;
            
            cout << "Sold " << quantity << " shares of " << companyName 
                 << " at " << currentPrice << " per share\n";
            cout << "Total received: " << totalValue << "\n";
            cout << "New balance: " << balance << "\n";
        }
        else if (firstWord == "portfolio") {
            for (auto& stock : stocks) {
                double change = (rand() % 100 - 50) / 10.0;
                stock.price = max(10.0, stock.price + change);
            }
            
            if (portfolio.empty()) {
                cout << "\nYour portfolio is empty. Buy some stocks first!\n";
                continue;
            }
            
            cout << "\nYour Portfolio:\n";
            cout << "----------------------------\n";
            cout << setw(15) << left << "Company" 
                 << setw(8) << right << "Qty"
                 << setw(12) << "Value"
                 << endl;
            cout << "----------------------------\n";
            
            double totalPortfolioValue = 0;
            
            for (const auto& portfolioItem : portfolio) {
                const string& stockName = portfolioItem.first;
                int qty = portfolioItem.second;
                
                double currentPrice = 0.0;
                for (const auto& stock : stocks) {
                    if (stock.name == stockName) {
                        currentPrice = stock.price;
                        break;
                    }
                }
                double value = qty * currentPrice;
                totalPortfolioValue += value;
                
                cout << setw(15) << left << stockName
                     << setw(8) << right << qty
                     << setw(12) << fixed << setprecision(2) << value
                     << endl;
            }
            
            cout << "----------------------------\n";
            cout << "Cash balance: " << fixed << setprecision(2) << balance << "\n";
            cout << "Total worth: " << totalPortfolioValue + balance << "\n";
        }
        else {
            cout << "Unknown command. Available commands: show, buy, sell, portfolio, exit\n";
        }
    }
    
    return 0;
}
