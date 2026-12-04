/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Account {
private:
    int accountNumber;
    string ownerName;
    double balance;


protected:
    void changeBalance(double amount) {
        balance += amount;
    }

public:

    Account(int number, string name, double initialBalance) {
        accountNumber = number;
        ownerName = name;
        balance = initialBalance;
    }
     virtual ~Account() {
        cout << "Account destroyed.\n";
    }

      void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful.\n";
        } else {
            cout << "Invalid amount.\n";
        }
    }
    virtual bool withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        cout << "Withdrawal successful.\n";
        return true;
    }

    cout << "Invalid withdrawal amount.\n";
    return false;
}
    int getAccountNumber() {
    return accountNumber;
}

string getOwnerName() {
    return ownerName;
}

double getBalance() {
    return balance;
}

virtual void displayInfo() = 0;

};

//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

class SavingsAccount : public Account {

private :

double interestrate;

public :

 SavingsAccount(int number, string name, double initialBalance, double rate)
        : Account(number, name, initialBalance) {
        interestrate = rate;
    }

~ SavingsAccount(){
    
    cout << "Savings Account destroyed.\n";
}
void calculateInterest() {
        double interest = getBalance() * interestrate / 100;
        cout << "Interest: " << interest << endl;
    }

    void displayInfo() override {
        cout << "\n--- Savings Account ---\n";
        cout << "Account Number: " << getAccountNumber() << endl;
        cout << "Owner Name: " << getOwnerName() << endl;
        cout << "Balance: " << getBalance() << endl;
        cout << "Interest Rate: " << interestrate << "%\n";
    }
};

//***************************************************************************

class CheckingAccount : public Account {
private:
    double overdraftLimit;
    
    public:
    CheckingAccount(int number, string name, double initialBalance, double limit)
        : Account(number, name, initialBalance) {
        overdraftLimit = limit;
    }

 ~CheckingAccount() {
        cout << "Checking Account destroyed.\n";
    }
 

bool withdraw(double amount) override {
    if (amount > 0 && amount <= getBalance() + overdraftLimit) {
        changeBalance(-amount);
        cout << "Withdrawal successful.\n";
        return true;
    }

    cout << "Withdrawal exceeds overdraft limit.\n";
    return false;
}


void displayInfo() override {
        cout << "\n--- Checking Account ---\n";
        cout << "Account Number: " << getAccountNumber() << endl;
        cout << "Owner Name: " << getOwnerName() << endl;
        cout << "Balance: " << getBalance() << endl;
        cout << "Overdraft Limit: " << overdraftLimit << endl;
}
    
};

 //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&

class Employee {
private:
    int employeeID;
    string employeeName;
    string jobTitle;
    double salary;
    
    public:
    Employee(int id, string name, string job, double empSalary) {
        employeeID = id;
        employeeName = name;
        jobTitle = job;
        salary = empSalary;
    }

    ~Employee() {
        cout << "Employee destroyed.\n";
    }
        void displayInfo() {
        cout << "\n--- Employee Information ---\n";
        cout << "Employee ID: " << employeeID << endl;
        cout << "Name: " << employeeName << endl;
        cout << "Job Title: " << jobTitle << endl;
        cout << "Salary: " << salary << endl;
    }
};

//###########################################################################

class Bank {
private:
    string bankName;
    vector<Account*> accounts;
    vector<Employee*> employees;

public:

Bank(string name) {
    bankName = name;
}
~Bank() {
    cout << "Bank destroyed.\n";
}
void addAccount(Account* account) {
    accounts.push_back(account);
}
void addEmployee(Employee* employee) {
        employees.push_back(employee);
    }
    Account* findAccount(int accountNumber) {
    for (Account* account : accounts) {
        if (account->getAccountNumber() == accountNumber) {
            return account;
        }
    }

    return nullptr;
}
void transfer(int fromAccountNumber, int toAccountNumber, double amount) {
    Account* from = findAccount(fromAccountNumber);
    Account* to = findAccount(toAccountNumber);

    if (from == nullptr || to == nullptr) {
        cout << "Account not found.\n";
        return;
    }

    if (from->withdraw(amount)) {
        to->deposit(amount);
        cout << "Transfer completed successfully.\n";
    }
    else {
        cout << "Transfer failed.\n";
    }
}
void displayAllAccounts() {
    cout << "\n===== All Accounts =====\n";

    for (Account* account : accounts) {
        account->displayInfo();
    }
}
void displayAllEmployees() {
    cout << "\n===== All Employees =====\n";

    for (Employee* employee : employees) {
        employee->displayInfo();
    }
}
};

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

int main()
{
 Bank bank("My Bank");
 
 SavingsAccount savings(101, "Ahmed", 5000, 5);
   CheckingAccount checking(102, "Omar", 3000, 1000);
   
   bank.addAccount(&savings);
bank.addAccount(&checking);

Employee employee1(1, "Ali", "Manager", 15000);
Employee employee2(2, "Mona", "Cashier", 9000);

bank.addEmployee(&employee1);
bank.addEmployee(&employee2);

savings.deposit(1000);
//savings.deposit(-500);

checking.withdraw(3500);

savings.calculateInterest();

bank.transfer(101, 102, 500);

bank.displayAllAccounts();

bank.displayAllEmployees();

   
    return 0;
}