#include <stdio.h>
#include <string.h>

#define MAX 100

int account_status[MAX];
char name[MAX][30];
char mobile[MAX][20];
double balance[MAX];
int n=0;

void banner(void){
    printf("============================================================\n");
    printf("\t\tPREPAID MOBILE RECHARGE SYSTEM\n");
    printf("============================================================\n\n");
}

void calculate_bonus(double initial_balance, double *bonus, double *final_balance){
    *bonus = 20.50;
    *final_balance = initial_balance + *bonus;
}

void read_subscriber(void){
    double initial_balance, bonus;

    printf("Enter Subscriber Name (use _ for space): ");
    scanf("%s", name[n]);

    printf("Enter Mobile No.: ");
    scanf("%s", mobile[n]);

    printf("Enter Account Status: ");
    scanf("%d", &account_status[n]);

    printf("Initial Balance: ");
    scanf("%lf", &initial_balance);

    calculate_bonus(initial_balance, &bonus, &balance[n]);
    printf("Bonus Added: %.2f BDT\n", bonus);
    n++;
}

void print_subscriber(int i){
    printf("\nSubscriber Record:-\n");
    printf("Account Status\t: %d\n", account_status[i]);
    printf("Subscriber Name\t: %s\n", name[i]);
    printf("Mobile No.\t: %s\n", mobile[i]);
    printf("Plan Code\t: 101\n");
    printf("Final Balance\t: %.2f BDT (With Bonus)\n", balance[i]);
    printf("Minutes Used\t: 120 mins\n");
    printf("Data Used\t: 1500 MB\n");
}

int main(void){
    int choice,i;
    double recharge_amount;
    FILE *fp;

    banner();

    account_status[0]=1;
    strcpy(name[0], "Mushtaq_Zaman");
    strcpy(mobile[0], "018855091005");
    balance[0]=35.00;
    n=1;

    read_subscriber();
    print_subscriber(n-1);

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

        if (recharge_amount > 0) {
        balance[n-1] += recharge_amount;
        printf("Recharge successful!\n");
        printf("New balance: %.2f BDT.\n", balance[n-1]);
        }
        else {
        printf("Invalid recharge amount.\n");
        }
        break;

    case 2: printf("This month usage: 200 BDT, 100 Minutes, 4GBs\n");
        break;

    case 3:
        for(i=0; i<n; i++){
        printf("%s: %.2f BDT\n", name[i], balance[i]);
        }
        break;

    case 4: printf("3GB-100Tk 3days/10GB-400Tk 10days/100 Minute-120Tk 7 days\n");
        break;

    case 5:
        for(i=0; i<n; i++){
          if(balance[i] < 50){
          printf("%s: %.2f BDT\n", name[i], balance[i]);
          }
        }
        break;

    case 6:
        fp = fopen("subscribers.txt", "w");
        if(fp != NULL){
          for(i=0; i<n; i++)
          fprintf(fp, "%d %s %s %.2f\n", account_status[i], name[i], mobile[i], balance[i]);
          fclose(fp);
        }

        fp = fopen("subscribers.txt", "r");
        if(fp != NULL){
          n=0;
          while(fscanf(fp, "%d %s %s %lf", &account_status[n], name[n], mobile[n], &balance[n]) == 4)
          n++;
          fclose(fp);
        }
        printf("Saved and loaded %d record(s)!\n", n);
        break;

    case 7: printf("Thank you for using our system.Goodbye!\n");
        break;

    default:
        printf("Invalid choice! Please choose 1 to 7.\n");
        }
    } while(choice!=7);

    return 0;
}
