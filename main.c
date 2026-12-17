#include <stdio.h>
#include <string.h>

#define MAX 100

int account_status;
double initial_balance;
char name[31];
char mobile[20];

void banner(void){
    printf("============================================================\n");
    printf("\t\tPREPAID MOBILE RECHARGE SYSTEM\n");
    printf("============================================================\n\n");
}

void read_subscriber(void){
    printf("Enter Account Status: ");
    scanf("%d", &account_status);

    printf("Initial Balance: ");
    scanf("%lf", &initial_balance);
}

void calculate_bonus(double balance, double *bonus, double *final_balance){
    *bonus = 20.50;
    *final_balance = balance + *bonus;
}

void print_subscriber(double final_balance){
    printf("\nSubscriber Record:-\n");
    printf("Account Status\t: %d\n", account_status);
    printf("Subscriber Name\t: %s\n", name);
    printf("Mobile No.\t: %s\n", mobile);
    printf("Plan Code\t: 101\n");
    printf("Initial Balance\t: %.2f BDT\n", initial_balance);
    printf("Final Balance\t: %.2f BDT (With Bonus)\n", final_balance);
    printf("Minutes Used\t: 120 mins\n");
    printf("Data Used\t: 1500 MB\n");
}

int main(void){
    int choice, i, count = 0;
    double current_balance, recharge_amount, bonus;
    double history[MAX];
    int plans[3][2] = {
        {101, 100},
        {102, 400},
        {103, 120}
    };
    FILE *fp;

    strcpy(name, "Mushtaq_Zaman");
    strcpy(mobile, "018855091005");

    banner();
    read_subscriber();
    calculate_bonus(initial_balance, &bonus, &current_balance);
    printf("Bonus Added: %.2f BDT\n", bonus);
    print_subscriber(current_balance);

    do {
    printf("\n========== SYSTEM MENU ==========\n");
    printf("1. Recharge\n");
    printf("2. Log usage\n");
    printf("3. Check balance\n");
    printf("4. Compare plans\n");
    printf("5. Low-balance list\n");
    printf("6. Save & load\n");
    printf("7. Exit\n");

    printf("\nEnter your choice(1-7): ");
    scanf("%d", &choice);

    switch (choice) {

    case 1:
        printf("Enter Recharge Amount: ");
        scanf("%lf", &recharge_amount);

        if (recharge_amount > 0 && count < MAX) {
            current_balance += recharge_amount;
            history[count] = recharge_amount;
            count++;
            printf("Recharge successful!\n");
            printf("New balance: %.2f BDT.\n", current_balance);
        }
        else if (count >= MAX) {
            printf("Recharge history limit reached.\n");
        }
        else {
            printf("Invalid recharge amount.\n");
        }
        break;

    case 2:
        printf("This month usage: 200 BDT, 100 Minutes, 4GBs\n");
        break;

    case 3:
        printf("Current Balance: %.2f BDT\n", current_balance);
        if (count > 0) {
            printf("Recharge History: ");
            for (i = 0; i < count; i++)
                printf("%.2f ", history[i]);
            printf("\n");
        }
        break;

    case 4:
        printf("Plan Code\tPrice (BDT)\n");
        for (i = 0; i < 3; i++)
            printf("%d\t\t%d Tk\n", plans[i][0], plans[i][1]);
        break;

    case 5:
        if (current_balance < 50)
            printf("Low balance! Current balance: %.2f BDT\n", current_balance);
        else
            printf("You have enough balance now!\n");
        break;

    case 6:
        fp = fopen("subscriber.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "%d %s %s %.2f\n", account_status, name, mobile, current_balance);
            fclose(fp);
        }

        fp = fopen("subscriber.txt", "r");
        if (fp != NULL) {
            fscanf(fp, "%d %s %s %lf", &account_status, name, mobile, &current_balance);
            fclose(fp);
            printf("Saved and loaded! Name: %s, Balance: %.2f BDT\n", name, current_balance);
        }
        break;

    case 7:
        printf("Thank you for using our system.Goodbye!\n");
        break;

    default:
        printf("Invalid choice! Please choose 1 to 7.\n");
        }
    } while(choice != 7);

    return 0;
}
