#include <stdio.h>
#include <string.h>

#define MAX 100

// Union
typedef union
{
    char pan[20];
    char voterID[20];
} Identification;

// Customer Structure
typedef struct
{
    char name[50];
    int idType;
    Identification id;
} Customer;

// Bank Account Structure
typedef struct
{
    int accountNumber;
    Customer customer;
    float balance;
} BankAccount;

// Transaction Structure
typedef struct
{
    int accountNumber;
    char type[30];
    float amount;
} Transaction;

// Global bank code
int bankCode = 1001;

// Function declarations
int findAccount(BankAccount accounts[], int count, int number);
void saveAccounts(BankAccount accounts[], int count);
void loadAccounts(BankAccount accounts[], int *count);
void logTransaction(int number, char type[], float amount);
void createAccount(BankAccount accounts[], int *count);
void depositMoney(BankAccount accounts[], int count);
void withdrawMoney(BankAccount accounts[], int count);
void transferMoney(BankAccount accounts[], int count);
void checkBalance(BankAccount accounts[], int count);
void viewTransactions(void);

// Find account
int findAccount(BankAccount accounts[], int count, int number)
{
    register int i;

    for (i = 0; i < count; i++)
    {
        if (accounts[i].accountNumber == number)
            return i;
    }

    return -1;
}

// Save account details
void saveAccounts(BankAccount accounts[], int count)
{
    FILE *fp = fopen("accounts.dat", "wb");

    if (fp == NULL)
    {
        printf("File opening error!\n");
        return;
    }

    fwrite(accounts, sizeof(BankAccount), count, fp);
    fclose(fp);
}

// Load account details
void loadAccounts(BankAccount accounts[], int *count)
{
    FILE *fp = fopen("accounts.dat", "rb");

    *count = 0;

    if (fp == NULL)
        return;

    while (*count < MAX &&
           fread(&accounts[*count], sizeof(BankAccount), 1, fp) == 1)
    {
        (*count)++;
    }

    fclose(fp);
}

// Store transaction history
void logTransaction(int number, char type[], float amount)
{
    static int transactionCount = 0;
    Transaction t;

    FILE *fp = fopen("transactions.txt", "a");

    if (fp == NULL)
    {
        printf("Transaction file error!\n");
        return;
    }

    transactionCount++;

    t.accountNumber = number;
    strcpy(t.type, type);
    t.amount = amount;

    fprintf(fp, "%d. Account: %d | %s | Rs. %.2f\n",
            transactionCount,
            t.accountNumber,
            t.type,
            t.amount);

    fclose(fp);
}

// Create new account
void createAccount(BankAccount accounts[], int *count)
{
    if (*count >= MAX)
    {
        printf("Account limit reached!\n");
        return;
    }

    BankAccount *p = &accounts[*count];

    printf("\nEnter Customer Name: ");
    scanf(" %49[^\n]", p->customer.name);

    printf("Enter Identification Type (1.PAN 2.Voter ID): ");
    scanf("%d", &p->customer.idType);

    if (p->customer.idType == 1)
    {
        printf("Enter PAN Number: ");
        scanf("%19s", p->customer.id.pan);
    }
    else if (p->customer.idType == 2)
    {
        printf("Enter Voter ID: ");
        scanf("%19s", p->customer.id.voterID);
    }
    else
    {
        printf("Invalid identification type!\n");
        return;
    }

    p->accountNumber = bankCode + *count;
    p->balance = 0;

    printf("\nAccount Created Successfully!\n");
    printf("Account Number: %d\n", p->accountNumber);
    printf("Initial Balance: Rs. 0.00\n");

    (*count)++;

    saveAccounts(accounts, *count);
}

// Deposit money
void depositMoney(BankAccount accounts[], int count)
{
    int number, index;
    auto float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &number);

    index = findAccount(accounts, count, number);

    if (index == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid Amount!\n");
        return;
    }

    accounts[index].balance += amount;

    printf("Money Deposited Successfully!\n");
    printf("Current Balance: Rs. %.2f\n",
           accounts[index].balance);

    logTransaction(number, "Deposit", amount);
    saveAccounts(accounts, count);
}

// Withdraw money
void withdrawMoney(BankAccount accounts[], int count)
{
    int number, index;
    auto float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &number);

    index = findAccount(accounts, count, number);

    if (index == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid Amount!\n");
    }
    else if (amount > accounts[index].balance)
    {
        printf("Insufficient Balance!\n");
    }
    else
    {
        accounts[index].balance -= amount;

        printf("Withdrawal Successful!\n");
        printf("Remaining Balance: Rs. %.2f\n",
               accounts[index].balance);

        logTransaction(number, "Withdrawal", amount);
        saveAccounts(accounts, count);
    }
}

// Transfer money
void transferMoney(BankAccount accounts[], int count)
{
    int from, to, i, j;
    auto float amount;

    printf("\nEnter Sender Account Number: ");
    scanf("%d", &from);

    printf("Enter Receiver Account Number: ");
    scanf("%d", &to);

    i = findAccount(accounts, count, from);
    j = findAccount(accounts, count, to);

    if (i == -1 || j == -1 || i == j)
    {
        printf("Invalid Account Details!\n");
        return;
    }

    printf("Enter Transfer Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid Amount!\n");
    }
    else if (amount > accounts[i].balance)
    {
        printf("Insufficient Balance!\n");
    }
    else
    {
        accounts[i].balance -= amount;
        accounts[j].balance += amount;

        printf("Money Transferred Successfully!\n");

        logTransaction(from, "Transfer Sent", amount);
        logTransaction(to, "Transfer Received", amount);

        saveAccounts(accounts, count);
    }
}

// Check balance
void checkBalance(BankAccount accounts[], int count)
{
    int number, index;

    printf("\nEnter Account Number: ");
    scanf("%d", &number);

    index = findAccount(accounts, count, number);

    if (index == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("\nAccount Holder: %s\n",
           accounts[index].customer.name);

    printf("Account Number: %d\n",
           accounts[index].accountNumber);

    printf("Available Balance: Rs. %.2f\n",
           accounts[index].balance);

    if (accounts[index].balance < 500)
    {
        printf("LOW BALANCE ALERT!\n");
    }
}

// View transaction history
void viewTransactions(void)
{
    int ch;
    FILE *fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo Transaction History Available!\n");
        return;
    }

    printf("\n===== TRANSACTION HISTORY =====\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
    }

    fclose(fp);
}

// Main function
int main(void)
{
    BankAccount accounts[MAX];

    int count = 0;
    int choice;

    loadAccounts(accounts, &count);

    do
    {
        printf("\n\n================================\n");
        printf("     BANKING AND ATM SYSTEM\n");
        printf("================================\n");
        printf("Bank Code: %d\n", bankCode);

        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Transfer Money");
        printf("\n5. Check Balance");
        printf("\n6. View Transaction History");
        printf("\n7. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount(accounts, &count);
                break;

            case 2:
                depositMoney(accounts, count);
                break;

            case 3:
                withdrawMoney(accounts, count);
                break;

            case 4:
                transferMoney(accounts, count);
                break;

            case 5:
                checkBalance(accounts, count);
                break;

            case 6:
                viewTransactions();
                break;

            case 7:
                printf("\nThank You For Using Our Bank!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    return 0;
}
