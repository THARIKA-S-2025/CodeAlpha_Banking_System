#include <stdio.h>
#include <stdlib.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    struct Account acc;
    FILE *fp = fopen("bank.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\nAccount created successfully!\n");
}

void deposit() {
    struct Account acc;
    float amount;
    FILE *fp = fopen("bank.dat", "rb+");

    fread(&acc, sizeof(acc), 1, fp);

    printf("Enter deposit amount: ");
    scanf("%f", &amount);

    acc.balance += amount;

    fseek(fp, 0, SEEK_SET);
    fwrite(&acc, sizeof(acc), 1, fp);

    fclose(fp);
    printf("\nAmount deposited successfully!\n");
}

void withdraw() {
    struct Account acc;
    float amount;
    FILE *fp = fopen("bank.dat", "rb+");

    fread(&acc, sizeof(acc), 1, fp);

    printf("Enter withdrawal amount: ");
    scanf("%f", &amount);

    if (amount > acc.balance) {
        printf("\nInsufficient balance!\n");
    } else {
        acc.balance -= amount;
        fseek(fp, 0, SEEK_SET);
        fwrite(&acc, sizeof(acc), 1, fp);
        printf("\nWithdrawal successful!\n");
    }

    fclose(fp);
}

void checkBalance() {
    struct Account acc;
    FILE *fp = fopen("bank.dat", "rb");

    fread(&acc, sizeof(acc), 1, fp);

    printf("\nAccount Number: %d", acc.accNo);
    printf("\nAccount Holder: %s", acc.name);
    printf("\nCurrent Balance: %.2f\n", acc.balance);

    fclose(fp);
}

int main() {
    int choice;

    createAccount();

    while (1) {
        printf("\n--- BANK MENU ---\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(); break;
            case 2: withdraw(); break;
            case 3: checkBalance(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
