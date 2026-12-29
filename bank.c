
#include <stdio.h>
#include <string.h>

#define MAX 100
#define MAX_TRANS 100

struct Transaction
{
    char type[20];
    float amount;
    float balance;
};

struct Bank
{
    int acc_no;
    char name[50];
    float balance;

    struct Transaction trans[MAX_TRANS];
    int trans_count;
};

struct Bank b[MAX];
int count = 0;

                                                                  // Save Data 
void save()
{
    FILE *fp;

    fp = fopen("customersDetails.dat", "wb");

    if (fp == NULL)
    {
        printf("File Cannot Open!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(b, sizeof(struct Bank), count, fp);

    fclose(fp);
}

                                                                // Load Data                         
void load()
{
    FILE *fp;

    fp = fopen("customersDetails.dat", "rb");

    if (fp == NULL)
        return;

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > MAX)
    {
        count = 0;
        fclose(fp);
        return;
    }

    if (fread(b, sizeof(struct Bank), count, fp) != count)
        count = 0;

    fclose(fp);

    printf("Records Loaded Successfully!\n");
}

                                                                                  // Find Account 
int search(int acc)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (b[i].acc_no == acc)
            return i;
    }

    return -1;
}

                                                                                            // Add Transaction 
void add_transaction(int i, char type[], float amount)
{
    int n;

    n = b[i].trans_count;

    if (n >= MAX_TRANS)
    {
        printf("Transaction Limit Reached!\n");
        return;
    }

    strcpy(b[i].trans[n].type, type);
    b[i].trans[n].amount = amount;
    b[i].trans[n].balance = b[i].balance;

    b[i].trans_count++;
}

                                                                                                    // Create Account 
void create_account()
{
    int acc;

    if (count >= MAX)
    {
        printf("Account Limit Reached!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    if (search(acc) != -1)
    {
        printf("Account Already Exists!\n");
        return;
    }

    b[count].acc_no = acc;

    printf("Enter Name: ");
    scanf(" %49[^\n]", b[count].name);

    printf("Enter Initial Balance: ");
    scanf("%f", &b[count].balance);

    if (b[count].balance < 0)
    {
        printf("Invalid Balance!\n");
        return;
    }

    b[count].trans_count = 0;

    add_transaction(count, "Opening", b[count].balance);

    count++;

    save();

    printf("Account Created Successfully!\n");
}

                                                                            // View One Account 
void view_account()
{
    int acc, i;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("\nAccount Number: %d\n", b[i].acc_no);
    printf("Name: %s\n", b[i].name);
    printf("Balance: %.2f\n", b[i].balance);
}

                                                                                              // View All Accounts 
void view_all()
{
    int i;

    if (count == 0)
    {
        printf("No Accounts Available!\n");
        return;
    }

    printf("\nACCOUNT DETAILS\n");

    for (i = 0; i < count; i++)
    {
        printf("\nAccount Number: %d\n", b[i].acc_no);
        printf("Name: %s\n", b[i].name);
        printf("Balance: %.2f\n", b[i].balance);
    }
}

                                                                          // Update Account 
void update_account()
{
    int acc, i;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter New Name: ");
    scanf(" %49[^\n]", b[i].name);

    save();

    printf("Account Updated Successfully!\n");
}

                                                                                    // Delete Account 
void delete_account()
{
    int acc, i, j;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    for (j = i; j < count - 1; j++)
    {
        b[j] = b[j + 1];
    }

    count--;

    save();

    printf("Account Deleted Successfully!\n");
}

                                                                                // Deposit Money 
void deposit()
{
    int acc, i;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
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

    if (b[i].trans_count >= MAX_TRANS)
    {
        printf("Transaction Limit Reached!\n");
        return;
    }

    b[i].balance += amount;

    add_transaction(i, "Deposit", amount);

    save();

    printf("Deposit Successful!\n");
    printf("Current Balance: %.2f\n", b[i].balance);
}

                                                                          // Withdraw Money 
void withdraw()
{
    int acc, i;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("Enter Withdraw Amount: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount > b[i].balance)
    {
        printf("Invalid Amount or Insufficient Balance!\n");
        return;
    }

    if (b[i].trans_count >= MAX_TRANS)
    {
        printf("Transaction Limit Reached!\n");
        return;
    }

    b[i].balance -= amount;

    add_transaction(i, "Withdraw", amount);

    save();

    printf("Withdrawal Successful!\n");
    printf("Current Balance: %.2f\n", b[i].balance);
}

                                                                    // Transaction History 
void transaction_history()
{
    int acc, i, j;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    i = search(acc);

    if (i == -1)
    {
        printf("Account Not Found!\n");
        return;
    }

    printf("\nTRANSACTION HISTORY\n");

    for (j = 0; j < b[i].trans_count; j++)
    {
        printf("\nType: %s\n", b[i].trans[j].type);
        printf("Amount: %.2f\n", b[i].trans[j].amount);
        printf("Balance: %.2f\n", b[i].trans[j].balance);
    }
}

                                                                    // Main Function 
int main()
{
    int choice;

    load();

    while (1)
    {
        printf("\n===== BANKING MANAGEMENT SYSTEM =====\n");

        printf("1. Create Account\n");
        printf("2. Update Account\n");
        printf("3. Delete Account\n");
        printf("4. View Account\n");
        printf("5. Deposit Money\n");
        printf("6. Withdraw Money\n");
        printf("7. View All Accounts\n");
        printf("8. Transaction History\n");
        printf("9. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create_account();
                break;

            case 2:
                update_account();
                break;

            case 3:
                delete_account();
                break;

            case 4:
                view_account();
                break;

            case 5:
                deposit();
                break;

            case 6:
                withdraw();
                break;

            case 7:
                view_all();
                break;

            case 8:
                transaction_history();
                break;

            case 9:
                save();
                printf("Thank You!\n");
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}
