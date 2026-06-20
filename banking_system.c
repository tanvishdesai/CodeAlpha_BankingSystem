#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "accounts.dat"
#define MAX_NAME 50

typedef struct {
    int accountNo;
    char holderName[MAX_NAME];
    float balance;
} Account;

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int findAccountIndex(Account accounts[], int count, int accountNo) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNo == accountNo) {
            return i;
        }
    }
    return -1;
}

int loadAccounts(Account accounts[], int maxCount) {
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        return 0;
    }

    int count = (int)fread(accounts, sizeof(Account), (size_t)maxCount, file);
    fclose(file);
    return count;
}

int saveAccounts(Account accounts[], int count) {
    FILE *file = fopen(DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Unable to save account data.\n");
        return 0;
    }

    fwrite(accounts, sizeof(Account), (size_t)count, file);
    fclose(file);
    return 1;
}

void createAccount(Account accounts[], int *count, int maxCount) {
    if (*count >= maxCount) {
        printf("Error: Maximum account limit reached.\n");
        return;
    }

    Account newAccount;
    printf("\nEnter Account Number: ");
    if (scanf("%d", &newAccount.accountNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    if (findAccountIndex(accounts, *count, newAccount.accountNo) != -1) {
        printf("Error: Account number already exists.\n");
        return;
    }

    printf("Enter Account Holder Name: ");
    if (fgets(newAccount.holderName, MAX_NAME, stdin) == NULL) {
        printf("Invalid input.\n");
        return;
    }
    newAccount.holderName[strcspn(newAccount.holderName, "\n")] = '\0';

    printf("Enter Initial Deposit: ");
    if (scanf("%f", &newAccount.balance) != 1 || newAccount.balance < 0) {
        clearInputBuffer();
        printf("Invalid deposit amount.\n");
        return;
    }
    clearInputBuffer();

    accounts[*count] = newAccount;
    (*count)++;

    if (saveAccounts(accounts, *count)) {
        printf("Account created successfully.\n");
    }
}

void depositMoney(Account accounts[], int count) {
    int accountNo;
    float amount;

    printf("\nEnter Account Number: ");
    if (scanf("%d", &accountNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    int index = findAccountIndex(accounts, count, accountNo);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to deposit: ");
    if (scanf("%f", &amount) != 1 || amount <= 0) {
        clearInputBuffer();
        printf("Invalid deposit amount.\n");
        return;
    }
    clearInputBuffer();

    accounts[index].balance += amount;
    if (saveAccounts(accounts, count)) {
        printf("Deposit successful. New balance: Rs. %.2f\n", accounts[index].balance);
    }
}

void withdrawMoney(Account accounts[], int count) {
    int accountNo;
    float amount;

    printf("\nEnter Account Number: ");
    if (scanf("%d", &accountNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    int index = findAccountIndex(accounts, count, accountNo);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to withdraw: ");
    if (scanf("%f", &amount) != 1 || amount <= 0) {
        clearInputBuffer();
        printf("Invalid withdrawal amount.\n");
        return;
    }
    clearInputBuffer();

    if (amount > accounts[index].balance) {
        printf("Error: Insufficient balance.\n");
        return;
    }

    accounts[index].balance -= amount;
    if (saveAccounts(accounts, count)) {
        printf("Withdrawal successful. New balance: Rs. %.2f\n", accounts[index].balance);
    }
}

void balanceEnquiry(Account accounts[], int count) {
    int accountNo;

    printf("\nEnter Account Number: ");
    if (scanf("%d", &accountNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    int index = findAccountIndex(accounts, count, accountNo);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount Number : %d\n", accounts[index].accountNo);
    printf("Account Holder : %s\n", accounts[index].holderName);
    printf("Current Balance: Rs. %.2f\n", accounts[index].balance);
}

void showMenu(void) {
    printf("\n=== Bank Account Management System ===\n");
    printf("1. Create Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Balance Enquiry\n");
    printf("5. Exit\n");
    printf("Enter choice: ");
}

int main(void) {
    Account accounts[100];
    int count = loadAccounts(accounts, 100);
    int choice;

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                createAccount(accounts, &count, 100);
                break;
            case 2:
                depositMoney(accounts, count);
                break;
            case 3:
                withdrawMoney(accounts, count);
                break;
            case 4:
                balanceEnquiry(accounts, count);
                break;
            case 5:
                printf("Thank you for using our banking system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
