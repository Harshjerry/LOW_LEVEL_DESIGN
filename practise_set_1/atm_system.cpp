
#include <bits/stdc++.h>
using namespace std;

class Account {
private:
    string accountNumber;
    string accountHolderName;
    double balance;

public:
    Account(string accNum, string accHolder, double bal) {
        accountNumber = accNum;
        accountHolderName = accHolder;
        balance = bal;
    }

    void deposit(double amount) {
        if (amount > 0)
            balance += amount;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || balance < amount)
            return false;

        balance -= amount;
        return true;
    }

    double getBalance() {
        return balance;
    }
};

class Card {
private:
    string cardNumber;
    string cardHolderName;
    string expiryDate;
    string accountNumber;

public:
    Card(string cardNum, string holder, string expiry, string accNum) {
        cardNumber = cardNum;
        cardHolderName = holder;
        expiryDate = expiry;
        accountNumber = accNum;
    }

    string getCardNumber() {
        return cardNumber;
    }

    string getAccountNumber() {
        return accountNumber;
    }
};

class Bank {
private:
    unordered_map<string, Account*> accounts;
    unordered_map<string, Card*> cards;
    unordered_map<string, int> cardPinMap;

public:
    Bank(unordered_map<string, Account*> accs,
         unordered_map<string, Card*> crds,
         unordered_map<string, int> pinMap) {

        accounts = accs;
        cards = crds;
        cardPinMap = pinMap;
    }

    Account* getAccount(string accountNumber) {
        if (accounts.find(accountNumber) != accounts.end())
            return accounts[accountNumber];

        return nullptr;
    }

    Card* getCard(string cardNumber) {
        if (cards.find(cardNumber) != cards.end())
            return cards[cardNumber];

        return nullptr;
    }

    bool validatePin(Card* card, int pin) {
        if (card == nullptr)
            return false;

        string cardNumber = card->getCardNumber();

        if (cardPinMap.find(cardNumber) != cardPinMap.end())
            return cardPinMap[cardNumber] == pin;

        return false;
    }
};

class ATM {
private:
    int cash;
    Bank* bank;

public:
    ATM(Bank* b, int initialCash) {
        bank = b;
        cash = initialCash;
    }

    void withdraw(Card* card, int pin, double amount) {
        if (amount <= 0) {
            cout << "Invalid amount." << endl;
            return;
        }

        if (!bank->validatePin(card, pin)) {
            cout << "Invalid PIN." << endl;
            return;
        }

        Account* account = bank->getAccount(card->getAccountNumber());

        if (account == nullptr) {
            cout << "Account not found." << endl;
            return;
        }

        if (cash < amount) {
            cout << "ATM does not have enough cash." << endl;
            return;
        }

        if (!account->withdraw(amount)) {
            cout << "Insufficient account balance." << endl;
            return;
        }

        cash -= amount;

        cout << "Withdrawal successful. New balance: "
             << account->getBalance() << endl;
    }
};

int main() {
    Account* account1 = new Account("123456", "John Doe", 1000.0);
    Account* account2 = new Account("654321", "Jane Smith", 500.0);

    Card* card1 = new Card("1111222233334444", "John Doe", "12/27", "123456");
    Card* card2 = new Card("5555666677778888", "Jane Smith", "11/27", "654321");

    unordered_map<string, Account*> accounts;
    accounts["123456"] = account1;
    accounts["654321"] = account2;

    unordered_map<string, Card*> cards;
    cards["1111222233334444"] = card1;
    cards["5555666677778888"] = card2;

    unordered_map<string, int> cardPinMap;
    cardPinMap["1111222233334444"] = 1234;
    cardPinMap["5555666677778888"] = 5678;

    Bank* bank = new Bank(accounts, cards, cardPinMap);

    ATM* atm = new ATM(bank, 5000);

    atm->withdraw(card1, 1234, 200);
    atm->withdraw(card2, 5678, 600);

    delete atm;
    delete bank;
    delete card1;
    delete card2;
    delete account1;
    delete account2;

    return 0;
}
