#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

// Constants to replace magic numbers
#define MAX_NAME_LENGTH 30
#define MAX_DOB_LENGTH 30
#define MAX_PHONE_LENGTH 12
#define MAX_NIC_LENGTH 16
#define MAX_ADDRESS_LENGTH 30
#define MAX_HISTORY_LENGTH 5000
#define MAX_CONSUMER_ID_LENGTH 25
#define MAX_LOCALITY_LENGTH 25
#define MAX_STATEMENT_LENGTH 200
#define MAX_FILENAME_LENGTH 20

// Business logic constants
#define ELECTRICITY_RATE 51.00
#define WATER_RATE 6.95
#define GAS_RATE 3.95
#define MAX_UNITS_FOR_TAX 100
#define TAX_RATE 0.04
#define INTERNET_35MBPS_RATE 3500.00
#define INTERNET_25MBPS_RATE 2700.00
#define INTERNET_15MBPS_RATE 2000.00
#define TV_CABLE_CHARGE 500.00
#define OLD_CUSTOMER_DISCOUNT_10_YEARS 0.10
#define OLD_CUSTOMER_DISCOUNT_5_YEARS 0.05

// Error codes
#define SUCCESS 0
#define ERROR_FILE_OPEN -1
#define ERROR_MEMORY_ALLOCATION -2
#define ERROR_INVALID_INPUT -3
#define ERROR_INSUFFICIENT_BALANCE -4
#define ERROR_INVALID_ACCOUNT -5
#define ERROR_INVALID_PIN -6

// Utility company account numbers
#define ELECTRICITY_ACCOUNT 1
#define WATER_ACCOUNT 2
#define GAS_ACCOUNT 3
#define INTERNET_ACCOUNT 4

// Improved account structure with better field organization
struct account
{
    int acc;
    int pin;
    float bal;
    char name[MAX_NAME_LENGTH];
    char dob[MAX_DOB_LENGTH];
    char num[MAX_PHONE_LENGTH];
    char nic[MAX_NIC_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char his[MAX_HISTORY_LENGTH];
};

// Transaction structure for better history tracking
struct transaction
{
    int account_number;
    float amount;
    char type[20];
    time_t timestamp;
    char description[100];
};

// Utility consumer data structure
struct utility_consumer
{
    char consumer_id[MAX_CONSUMER_ID_LENGTH];
    char account_number[MAX_CONSUMER_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char service_start_date[MAX_DOB_LENGTH];
    char last_bill_paid[MAX_DOB_LENGTH];
    char locality[MAX_LOCALITY_LENGTH];
    char package_type[MAX_CONSUMER_ID_LENGTH]; // For internet
    char tv_service[MAX_CONSUMER_ID_LENGTH];   // For internet
};

// Locality data structure
struct locality
{
    char name[MAX_LOCALITY_LENGTH];
    int percentage_increase;
};

// Global variables (should be encapsulated in a class in C++)
struct account *info = NULL;
int numofrecords = 0;
int b = 0; // First free index in account array

// Utility data arrays (improved structure)
struct utility_consumer electricity[] = {
    {"011", "005", "Muhammad Ali", "03579246810", "24/04/2011", "16/10/2023", "Gulshan", "", ""},
    {"012", "006", "Muhammad Saad", "03362544863", "25/09/2013", "12/10/2023", "Bahadurabad", "", ""},
    {"013", "007", "Zohair Sarosh", "03332984993", "03/05/2010", "22/9/2023", "FB Area", "", ""}};

struct utility_consumer internet[] = {
    {"011", "005", "Muhammad Ali", "03579246810", "24/04/2011", "Fri Oct 13 08:37:26 2023", "Gulshan", "35", "Yes"},
    {"012", "006", "Muhammad Saad", "03362544863", "25/09/2013", "Sat Oct 09 06:54:23 2023", "Bahadurabad", "25", "No"},
    {"013", "007", "Zohair Sarosh", "03332984993", "03/05/2010", "Sun Oct 10 09:34:12 2023", "FB Area", "15", "Yes"}};

struct utility_consumer water[] = {
    {"011", "005", "Muhammad Ali", "03579246810", "24/04/2011", "16/10/2023", "Gulshan", "", ""},
    {"012", "006", "Muhammad Saad", "03362544863", "25/09/2013", "12/10/2023", "Bahadurabad", "", ""},
    {"013", "007", "Zohair Sarosh", "03332984993", "03/05/2010", "22/9/2023", "FB Area", "", ""}};

struct utility_consumer gas[] = {
    {"011", "005", "Muhammad Ali", "03579246810", "24/04/2011", "16/10/2023", "Gulshan", "", ""},
    {"012", "006", "Muhammad Saad", "03362544863", "25/09/2013", "12/10/2023", "Bahadurabad", "", ""},
    {"013", "007", "Zohair Sarosh", "03332984993", "03/05/2010", "22/9/2023", "FB Area", "", ""}};

struct locality localities[] = {
    {"Gulshan", 5},
    {"Bahadurabad", 15},
    {"FB Area", 10},
    {"Jauhar", 7},
    {"DHA", 18},
    {"Garden", 3},
    {"North Karachi", 7},
    {"Bahria", 20}};

// Function prototypes
int initialise();
void user_interface(int p);
void create_account();
void account_details(int p);
void cash_withdraw(int p);
void cash_deposit(int p);
void fund_transfer(int p);
void bills(int p);
void acc_his(int p);
void change_pin(int p);
int create_pin();
int login();
void endfun(int p);
int loginpage();
void filingW();
void cleanup();

// New validation and utility functions
bool validate_phone(const char *phone);
bool validate_nic(const char *nic);
bool validate_dob(const char *dob);
bool validate_account_number(int account_num);
bool validate_pin(int pin);
void clear_input_buffer();
int safe_input_int(const char *prompt);
float safe_input_float(const char *prompt);
void safe_input_string(const char *prompt, char *buffer, int max_length);
void log_transaction(int account_num, float amount, const char *type, const char *description);
void display_error(const char *message);
void display_success(const char *message);
void wait_for_keypress();

// Validation and utility functions implementation
bool validate_phone(const char *phone)
{
    if (!phone || strlen(phone) != 11)
        return false;
    if (phone[0] != '0')
        return false;

    for (int i = 0; i < 11; i++)
    {
        if (!isdigit(phone[i]))
            return false;
    }
    return true;
}

bool validate_nic(const char *nic)
{
    if (!nic || strlen(nic) != 15)
        return false;

    // Format: xxxxx-xxxxxxx-x
    for (int i = 0; i < 5; i++)
    {
        if (!isdigit(nic[i]))
            return false;
    }
    if (nic[5] != '-')
        return false;

    for (int i = 6; i < 13; i++)
    {
        if (!isdigit(nic[i]))
            return false;
    }
    if (nic[13] != '-')
        return false;

    if (!isdigit(nic[14]))
        return false;

    return true;
}

bool validate_dob(const char *dob)
{
    if (!dob || strlen(dob) < 10)
        return false;

    // Format: DD/MM/YYYY (first 10 characters)
    for (int i = 0; i < 2; i++)
    {
        if (!isdigit(dob[i]))
            return false;
    }
    if (dob[2] != '/')
        return false;

    for (int i = 3; i < 5; i++)
    {
        if (!isdigit(dob[i]))
            return false;
    }
    if (dob[5] != '/')
        return false;

    for (int i = 6; i < 10; i++)
    {
        if (!isdigit(dob[i]))
            return false;
    }

    return true;
}

bool validate_account_number(int account_num)
{
    return account_num > 0 && account_num <= b;
}

bool validate_pin(int pin)
{
    return pin >= 1000 && pin <= 9999;
}

void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void display_error(const char *message)
{
    printf("\nERROR: %s\n", message);
    sleep(1);
}

void display_success(const char *message)
{
    printf("\nSUCCESS: %s\n", message);
    sleep(1);
}

int safe_input_int(const char *prompt)
{
    int value;
    char input[20];

    while (1)
    {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL)
        {
            // Remove newline character
            size_t len = strlen(input);
            if (len > 0 && input[len - 1] == '\n')
            {
                input[len - 1] = '\0';
            }
            
            if (sscanf(input, "%d", &value) == 1)
            {
                return value;
            }
        }
        display_error("Invalid input. Please enter a valid number.");
    }
}

float safe_input_float(const char *prompt)
{
    float value;
    char input[20];

    while (1)
    {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL)
        {
            // Remove newline character
            size_t len = strlen(input);
            if (len > 0 && input[len - 1] == '\n')
            {
                input[len - 1] = '\0';
            }
            
            if (sscanf(input, "%f", &value) == 1 && value >= 0)
            {
                return value;
            }
        }
        display_error("Invalid input. Please enter a valid positive number.");
    }
}

void safe_input_string(const char *prompt, char *buffer, int max_length)
{
    while (1)
    {
        printf("%s", prompt);
        if (fgets(buffer, max_length, stdin) != NULL)
        {
            // Remove newline character
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n')
            {
                buffer[len - 1] = '\0';
            }

            if (strlen(buffer) > 0)
            {
                return;
            }
        }
        display_error("Invalid input. Please enter a valid string.");
    }
}

void log_transaction(int account_num, float amount, const char *type, const char *description)
{
    char filename[MAX_FILENAME_LENGTH];
    sprintf(filename, "History%03d.txt", account_num);

    FILE *file = fopen(filename, "a");
    if (file == NULL)
    {
        display_error("Error: Could not open transaction log file");
        return;
    }

    time_t now = time(NULL);
    fprintf(file, "%s %.2f PKR - %s ON %s", type, amount, description, ctime(&now));
    fclose(file);
}

void wait_for_keypress()
{
    printf("\nPress any key to continue...");
    _getch();
}

void cleanup()
{
    if (info != NULL)
    {
        free(info);
        info = NULL;
    }
}

// MAIN FUNCTION
int main()
{
    // Set up signal handlers for cleanup
    atexit(cleanup);

    int result = initialise();
    if (result != SUCCESS)
    {
        display_error("Failed to initialize system");
        return result;
    }

    int i = 1;
    while (i == 1)
    {
        i = loginpage();
    }

    cleanup();
    return 0;
}

int loginpage()
{
    int loginchoice = 0;

    while (1)
    {
        system("cls");
        printf("\n\n\n");
        printf("\n\t\t\t\t||\tWELCOME TO BANK AL-AMAN\t||\n\n\n");
        printf("\t\t\t\t||\t1. LOGIN\t\t||\n");
        printf("\t\t\t\t||\t2. CREATE ACCOUNT\t||\n");
        printf("\t\t\t\t||\t3. EXIT\t\t\t||\n");
        printf("\nENTER CHOICE: ");

        loginchoice = safe_input_int("");

        switch (loginchoice)
        {
        case 1:
        {
            int p = login();
            if (p > 0)
            {
                display_success("LOGIN SUCCESSFUL");
                sleep(2);
                user_interface(p);
            }
            else
            {
                display_error("Login failed. Please try again.");
                sleep(2);
            }
            break;
        }
        case 2:
            create_account();
            break;
        case 3:
            filingW();
            return 0;
        default:
            display_error("Invalid choice. Please select 1, 2, or 3.");
            sleep(2);
            break;
        }
    }
    return 1;
}

int initialise()
{
    char text[4000];
    numofrecords = 0;

    FILE *filemain = fopen("Main.txt", "r+");
    if (filemain == NULL)
    {
        display_error("Error opening file Main.txt");
        return ERROR_FILE_OPEN;
    }

    // Count the number of records in the Main.txt file
    while (fgets(text, sizeof(text), filemain) != NULL)
    {
        numofrecords++;
    }
    fclose(filemain);

    // Allocate memory for account structures
    info = (struct account *)malloc(numofrecords * sizeof(struct account));
    if (info == NULL)
    {
        display_error("Memory allocation failed");
        return ERROR_MEMORY_ALLOCATION;
    }

    b = numofrecords;
    filemain = fopen("Main.txt", "r");
    if (filemain == NULL)
    {
        display_error("Error opening file Main.txt for reading");
        free(info);
        info = NULL;
        return ERROR_FILE_OPEN;
    }

    int i = 0;
    // Read content of file and populate the info struct array
    while (fscanf(filemain, "%d,%d,%f,%[^,],%[^,],%[^,],%[^,],%[^\n]",
                  &info[i].acc, &info[i].pin, &info[i].bal, info[i].name,
                  info[i].dob, info[i].num, info[i].nic, info[i].address) == 8)
    {
        i++;
        if (i >= numofrecords)
        {
            break;
        }
    }
    fclose(filemain);

    return SUCCESS;
}

void user_interface(int p)
{
    while (1)
    {
        system("cls");
        printf("\t\t\t\t  \tHi, %s\t  \n\t\t\t\t  -------------------------------\n\n", info[p - 1].name);
        printf("\t\t\t\t||\t1. ACCOUNT DETAILS\t||\n");
        printf("\t\t\t\t||\t2. CASH WITHDRAWAL\t||\n");
        printf("\t\t\t\t||\t3. CASH DEPOSIT\t\t||\n");
        printf("\t\t\t\t||\t4. FUNDS TRANSFER\t||\n");
        printf("\t\t\t\t||\t5. BILL PAYMENT\t\t||\n");
        printf("\t\t\t\t||\t6. VIEW HISTORY\t\t||\n");
        printf("\t\t\t\t||\t7. CHANGE PIN\t\t||\n");
        printf("\t\t\t\t||\t8. BACK TO LOGIN PAGE\t||\n");

        int choice = safe_input_int("\nENTER CHOICE: ");

        switch (choice)
        {
        case 1:
            system("cls");
            account_details(p);
            break;
        case 2:
            system("cls");
            cash_withdraw(p);
            break;
        case 3:
            system("cls");
            cash_deposit(p);
            break;
        case 4:
            system("cls");
            fund_transfer(p);
            break;
        case 5:
            system("cls");
            bills(p);
            break;
        case 6:
            system("cls");
            acc_his(p);
            break;
        case 7:
            system("cls");
            change_pin(p);
            break;
        case 8:
            return;
        default:
            display_error("Invalid choice. Please select 1-8.");
            sleep(2);
            break;
        }
    }
}

int login()
{
    system("cls");

    int account_num = safe_input_int("ENTER ACCOUNT NUMBER: ");
    if (!validate_account_number(account_num))
    {
        display_error("Invalid account number");
        return -1;
    }

    int pin = safe_input_int("ENTER PIN: ");
    if (!validate_pin(pin))
    {
        display_error("Invalid PIN format (should be 4 digits)");
        return -1;
    }

    if (pin == info[account_num - 1].pin)
    {
        return account_num;
    }
    else
    {
        display_error("Incorrect PIN entered");
        sleep(1);
        return -1;
    }
}

void endfun(int p)
{
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\t\t\t\t\tTAKING YOU TO MAIN PAGE...\n");
    sleep(2);
    user_interface(p);
}

int create_pin()
{
    int pin1, pin2;

    while (1)
    {
        system("cls");
        pin1 = safe_input_int("ENTER NEW PIN (4 digits): ");

        if (!validate_pin(pin1))
        {
            display_error("PIN must be 4 digits (1000-9999)");
            sleep(2);
            continue;
        }

        pin2 = safe_input_int("RE-ENTER PIN: ");

        if (pin1 == pin2)
        {
            return pin1;
        }
        else
        {
            display_error("PINs do not match. Please try again.");
            sleep(2);
        }
    }
}

void create_account()
{
    system("cls");

    // Reallocate memory for new account
    struct account *temp = (struct account *)realloc(info, (b + 1) * sizeof(struct account));
    if (temp == NULL)
    {
        display_error("Memory allocation failed for new account");
        return;
    }
    info = temp;

    printf("\n=== CREATE NEW ACCOUNT ===\n\n");

    // Get account details with validation
    safe_input_string("ENTER FULL NAME: ", info[b].name, MAX_NAME_LENGTH);

    char nic_input[MAX_NIC_LENGTH];
    do
    {
        safe_input_string("ENTER CNIC NUMBER (xxxxx-xxxxxxx-x): ", nic_input, MAX_NIC_LENGTH);
        if (!validate_nic(nic_input))
        {
            display_error("Invalid CNIC format. Please use format: xxxxx-xxxxxxx-x");
            sleep(2);
        }
    } while (!validate_nic(nic_input));
    strcpy(info[b].nic, nic_input);

    char dob_input[MAX_DOB_LENGTH];
    do
    {
        safe_input_string("ENTER DATE OF BIRTH (DD/MM/YYYY): ", dob_input, MAX_DOB_LENGTH);
        if (!validate_dob(dob_input))
        {
            display_error("Invalid date format. Please use format: DD/MM/YYYY (first 10 characters)");
            sleep(2);
        }
    } while (!validate_dob(dob_input));
    strcpy(info[b].dob, dob_input);

    char phone_input[MAX_PHONE_LENGTH];
    do
    {
        safe_input_string("ENTER PHONE NUMBER: ", phone_input, MAX_PHONE_LENGTH);
        if (!validate_phone(phone_input))
        {
            display_error("Invalid phone number. Must be 11 digits starting with 0");
            sleep(2);
        }
    } while (!validate_phone(phone_input));
    strcpy(info[b].num, phone_input);

    safe_input_string("ENTER HOME ADDRESS: ", info[b].address, MAX_ADDRESS_LENGTH);

    info[b].pin = create_pin();
    info[b].acc = b + 1;

    system("cls");
    printf("\n=== ACCOUNT DETAILS ===\n\n");
    printf("ACCOUNT NUMBER: %d\n", info[b].acc);
    printf("NAME: %s\n", info[b].name);
    printf("CNIC: %s\n", info[b].nic);
    printf("PHONE NUMBER: %s\n", info[b].num);
    printf("DATE OF BIRTH: %s\n", info[b].dob);
    printf("ADDRESS: %s\n", info[b].address);

    info[b].bal = safe_input_float("\nENTER INITIAL DEPOSIT: ");

    // Log the account creation
    char description[100];
    sprintf(description, "ACCOUNT CREATED WITH INITIAL DEPOSIT OF %.2f PKR", info[b].bal);
    log_transaction(info[b].acc, info[b].bal, "ACCOUNT CREATION", description);

    display_success("ACCOUNT SUCCESSFULLY CREATED");

    int p = info[b].acc;
    b = b + 1;

    sleep(2);
    endfun(p);
}

void account_details(int p)
{
    system("cls");
    printf("\n=== PERSONAL DETAILS ===\n");
    printf("CNIC: %s\n", info[p - 1].nic);
    printf("TITLE: %s\n", info[p - 1].name);
    printf("DATE OF BIRTH: %s\n", info[p - 1].dob);
    printf("PHONE NUMBER: %s\n", info[p - 1].num);
    printf("ADDRESS: %s\n", info[p - 1].address);

    printf("\n=== ACCOUNT DETAILS ===\n");
    printf("ACCOUNT NUMBER: %d\n", info[p - 1].acc);
    printf("BALANCE: %.2f PKR\n", info[p - 1].bal);

    wait_for_keypress();
    endfun(p);
}

void change_pin(int p)
{
    system("cls");
    printf("\n=== CHANGE PIN ===\n\n");

    int old_pin = safe_input_int("ENTER CURRENT PIN: ");
    if (old_pin != info[p - 1].pin)
    {
        display_error("Incorrect current PIN");
        sleep(2);
        endfun(p);
        return;
    }

    info[p - 1].pin = create_pin();

    // Log the PIN change
    log_transaction(p, 0.0, "PIN CHANGE", "PIN successfully changed");

    display_success("PIN SUCCESSFULLY CHANGED");
    sleep(2);
    endfun(p);
}

void cash_withdraw(int p)
{
    system("cls");
    printf("\n=== CASH WITHDRAWAL ===\n\n");

    float amount = safe_input_float("ENTER AMOUNT: ");

    if (amount <= 0)
    {
        display_error("Amount must be positive");
        sleep(2);
        endfun(p);
        return;
    }

    if (info[p - 1].bal < amount)
    {
        display_error("Insufficient balance");
        sleep(2);
        endfun(p);
        return;
    }

    int confirm = safe_input_int("ENTER 1 TO CONFIRM WITHDRAWAL: ");
    if (confirm == 1)
    {
        info[p - 1].bal -= amount;

        // Log the transaction
        char description[100];
        sprintf(description, "CASH WITHDRAWAL - REMAINING BALANCE: %.2f PKR", info[p - 1].bal);
        log_transaction(p, amount, "WITHDRAWAL", description);

        display_success("AMOUNT SUCCESSFULLY DEBITED");
        printf("REMAINING BALANCE: %.2f PKR\n", info[p - 1].bal);
    }
    else
    {
        display_error("Withdrawal cancelled");
    }

    sleep(3);
    endfun(p);
}

void cash_deposit(int p)
{
    system("cls");
    printf("\n=== CASH DEPOSIT ===\n\n");

    float amount = safe_input_float("ENTER AMOUNT: ");

    if (amount <= 0)
    {
        display_error("Amount must be positive");
        sleep(2);
        endfun(p);
        return;
    }

    info[p - 1].bal += amount;

    // Log the transaction
    char description[100];
    sprintf(description, "CASH DEPOSIT - NEW BALANCE: %.2f PKR", info[p - 1].bal);
    log_transaction(p, amount, "DEPOSIT", description);

    display_success("AMOUNT SUCCESSFULLY CREDITED");
    printf("NEW BALANCE: %.2f PKR\n", info[p - 1].bal);

    sleep(2);
    endfun(p);
}

void fund_transfer(int p)
{
    system("cls");
    printf("\n=== FUND TRANSFER ===\n\n");

    int recipient_account = safe_input_int("ENTER RECIPIENT'S ACCOUNT NUMBER: ");

    if (!validate_account_number(recipient_account))
    {
        display_error("Invalid recipient account number");
        sleep(2);
        endfun(p);
        return;
    }

    if (recipient_account == p)
    {
        display_error("Cannot transfer to your own account");
        sleep(2);
        endfun(p);
        return;
    }

    system("cls");
    printf("\nRECIPIENT DETAILS:\n");
    printf("NAME: %s\n", info[recipient_account - 1].name);
    printf("ACCOUNT NUMBER: %03d\n", info[recipient_account - 1].acc);

    float amount = safe_input_float("\nENTER AMOUNT: ");

    if (amount <= 0)
    {
        display_error("Amount must be positive");
        sleep(2);
        endfun(p);
        return;
    }

    if (info[p - 1].bal < amount)
    {
        display_error("Insufficient balance");
        sleep(2);
        endfun(p);
        return;
    }

    int confirm = safe_input_int("ENTER 1 TO CONFIRM TRANSFER: ");
    if (confirm == 1)
    {
        // Perform the transfer
        info[p - 1].bal -= amount;
        info[recipient_account - 1].bal += amount;

        // Log transactions for both accounts
        char description_sender[100];
        sprintf(description_sender, "TRANSFER TO ACCOUNT %03d (%s)",
                recipient_account, info[recipient_account - 1].name);
        log_transaction(p, amount, "TRANSFER OUT", description_sender);

        char description_receiver[100];
        sprintf(description_receiver, "TRANSFER FROM ACCOUNT %03d (%s)",
                p, info[p - 1].name);
        log_transaction(recipient_account, amount, "TRANSFER IN", description_receiver);

        display_success("TRANSFER SUCCESSFUL");
        printf("REMAINING BALANCE: %.2f PKR\n", info[p - 1].bal);
    }
    else
    {
        display_error("Transfer cancelled");
    }

    sleep(2);
    endfun(p);
}

void acc_his(int p)
{
    system("cls");
    printf("\n=== TRANSACTION HISTORY ===\n\n");

    char filename[MAX_FILENAME_LENGTH];
    sprintf(filename, "History%03d.txt", p);

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("No transaction history found.\n");
    }
    else
    {
        char line[256];
        while (fgets(line, sizeof(line), file) != NULL)
        {
            printf("%s", line);
        }
        fclose(file);
    }

    wait_for_keypress();
    endfun(p);
}

// Helper functions for bill payment
int find_account_index(int account_num)
{
    for (int i = 0; i < b; i++)
    {
        if (info[i].acc == account_num)
        {
            return i;
        }
    }
    return -1;
}

int find_consumer_index(const char *consumer_id, const struct utility_consumer *utility_array, int array_size)
{
    for (int i = 0; i < array_size; i++)
    {
        if (strcmp(consumer_id, utility_array[i].consumer_id) == 0)
        {
            return i;
        }
    }
    return -1;
}

float calculate_locality_surcharge(const char *locality_name)
{
    for (int i = 0; i < sizeof(localities) / sizeof(localities[0]); i++)
    {
        if (strcmp(locality_name, localities[i].name) == 0)
        {
            return localities[i].percentage_increase / 100.0;
        }
    }
    return 0.0;
}

void handle_electricity_bill(int p)
{
    printf("\n=== ELECTRICITY BILL PAYMENT ===\n\n");

    char consumer_id[MAX_CONSUMER_ID_LENGTH];
    safe_input_string("ENTER CONSUMER NUMBER: ", consumer_id, MAX_CONSUMER_ID_LENGTH);

    int consumer_index = find_consumer_index(consumer_id, electricity, sizeof(electricity) / sizeof(electricity[0]));
    if (consumer_index == -1)
    {
        display_error("Invalid consumer number");
        return;
    }

    // Verify account linkage
    char account_str[4];
    sprintf(account_str, "%03d", p);
    if (strcmp(electricity[consumer_index].account_number, account_str) != 0)
    {
        display_error("Consumer number not linked to this account");
        return;
    }

    int units = safe_input_int("ENTER NUMBER OF UNITS USED THIS MONTH: ");
    if (units <= 0)
    {
        display_error("Units must be positive");
        return;
    }

    // Calculate bill
    float base_bill = units * ELECTRICITY_RATE;
    float tax = (units > MAX_UNITS_FOR_TAX) ? base_bill * TAX_RATE : 0;
    float locality_surcharge = base_bill * calculate_locality_surcharge(electricity[consumer_index].locality);
    float total_bill = base_bill + tax + locality_surcharge;

    printf("\nELECTRICITY BILL BREAKDOWN:\n");
    printf("Base Amount: %.2f PKR\n", base_bill);
    if (tax > 0)
        printf("Tax (4%%): %.2f PKR\n", tax);
    if (locality_surcharge > 0)
        printf("Locality Surcharge: %.2f PKR\n", locality_surcharge);
    printf("TOTAL BILL: %.2f PKR\n", total_bill);

    int confirm = safe_input_int("\nENTER 1 TO PAY BILL, 0 TO CANCEL: ");
    if (confirm == 1)
    {
        int account_index = find_account_index(p);
        if (info[account_index].bal < total_bill)
        {
            display_error("Insufficient balance");
            return;
        }

        // Process payment
        info[account_index].bal -= total_bill;
        info[ELECTRICITY_ACCOUNT - 1].bal += total_bill;

        // Update last bill paid date
        time_t now = time(NULL);
        strcpy(electricity[consumer_index].last_bill_paid, ctime(&now));

        // Log transaction
        char description[100];
        sprintf(description, "ELECTRICITY BILL - %d units", units);
        log_transaction(p, total_bill, "ELECTRICITY BILL", description);

        display_success("ELECTRICITY BILL PAID SUCCESSFULLY");
    }
    else
    {
        display_error("Bill payment cancelled");
    }
}

void handle_water_bill(int p)
{
    printf("\n=== WATER BILL PAYMENT ===\n\n");

    char consumer_id[MAX_CONSUMER_ID_LENGTH];
    safe_input_string("ENTER CONSUMER NUMBER: ", consumer_id, MAX_CONSUMER_ID_LENGTH);

    int consumer_index = find_consumer_index(consumer_id, water, sizeof(water) / sizeof(water[0]));
    if (consumer_index == -1)
    {
        display_error("Invalid consumer number");
        return;
    }

    // Verify account linkage
    char account_str[4];
    sprintf(account_str, "%03d", p);
    if (strcmp(water[consumer_index].account_number, account_str) != 0)
    {
        display_error("Consumer number not linked to this account");
        return;
    }

    int gallons = safe_input_int("ENTER NUMBER OF GALLONS USED THIS MONTH: ");
    if (gallons <= 0)
    {
        display_error("Gallons must be positive");
        return;
    }

    // Calculate bill
    float base_bill = gallons * WATER_RATE;
    float tax = (gallons > MAX_UNITS_FOR_TAX) ? base_bill * TAX_RATE : 0;
    float locality_surcharge = base_bill * calculate_locality_surcharge(water[consumer_index].locality);
    float total_bill = base_bill + tax + locality_surcharge;

    printf("\nWATER BILL BREAKDOWN:\n");
    printf("Base Amount: %.2f PKR\n", base_bill);
    if (tax > 0)
        printf("Tax (4%%): %.2f PKR\n", tax);
    if (locality_surcharge > 0)
        printf("Locality Surcharge: %.2f PKR\n", locality_surcharge);
    printf("TOTAL BILL: %.2f PKR\n", total_bill);

    int confirm = safe_input_int("\nENTER 1 TO PAY BILL, 0 TO CANCEL: ");
    if (confirm == 1)
    {
        int account_index = find_account_index(p);
        if (info[account_index].bal < total_bill)
        {
            display_error("Insufficient balance");
            return;
        }

        // Process payment
        info[account_index].bal -= total_bill;
        info[WATER_ACCOUNT - 1].bal += total_bill;

        // Update last bill paid date
        time_t now = time(NULL);
        strcpy(water[consumer_index].last_bill_paid, ctime(&now));

        // Log transaction
        char description[100];
        sprintf(description, "WATER BILL - %d gallons", gallons);
        log_transaction(p, total_bill, "WATER BILL", description);

        display_success("WATER BILL PAID SUCCESSFULLY");
    }
    else
    {
        display_error("Bill payment cancelled");
    }
}

void handle_gas_bill(int p)
{
    printf("\n=== GAS BILL PAYMENT ===\n\n");

    char consumer_id[MAX_CONSUMER_ID_LENGTH];
    safe_input_string("ENTER CONSUMER NUMBER: ", consumer_id, MAX_CONSUMER_ID_LENGTH);

    int consumer_index = find_consumer_index(consumer_id, gas, sizeof(gas) / sizeof(gas[0]));
    if (consumer_index == -1)
    {
        display_error("Invalid consumer number");
        return;
    }

    // Verify account linkage
    char account_str[4];
    sprintf(account_str, "%03d", p);
    if (strcmp(gas[consumer_index].account_number, account_str) != 0)
    {
        display_error("Consumer number not linked to this account");
        return;
    }

    int units = safe_input_int("ENTER NUMBER OF UNITS USED THIS MONTH: ");
    if (units <= 0)
    {
        display_error("Units must be positive");
        return;
    }

    // Calculate bill
    float base_bill = units * GAS_RATE;
    float tax = (units > MAX_UNITS_FOR_TAX) ? base_bill * TAX_RATE : 0;
    float locality_surcharge = base_bill * calculate_locality_surcharge(gas[consumer_index].locality);
    float total_bill = base_bill + tax + locality_surcharge;

    printf("\nGAS BILL BREAKDOWN:\n");
    printf("Base Amount: %.2f PKR\n", base_bill);
    if (tax > 0)
        printf("Tax (4%%): %.2f PKR\n", tax);
    if (locality_surcharge > 0)
        printf("Locality Surcharge: %.2f PKR\n", locality_surcharge);
    printf("TOTAL BILL: %.2f PKR\n", total_bill);

    int confirm = safe_input_int("\nENTER 1 TO PAY BILL, 0 TO CANCEL: ");
    if (confirm == 1)
    {
        int account_index = find_account_index(p);
        if (info[account_index].bal < total_bill)
        {
            display_error("Insufficient balance");
            return;
        }

        // Process payment
        info[account_index].bal -= total_bill;
        info[GAS_ACCOUNT - 1].bal += total_bill;

        // Update last bill paid date
        time_t now = time(NULL);
        strcpy(gas[consumer_index].last_bill_paid, ctime(&now));

        // Log transaction
        char description[100];
        sprintf(description, "GAS BILL - %d units", units);
        log_transaction(p, total_bill, "GAS BILL", description);

        display_success("GAS BILL PAID SUCCESSFULLY");
    }
    else
    {
        display_error("Bill payment cancelled");
    }
}

void handle_internet_bill(int p)
{
    printf("\n=== INTERNET/CABLE BILL PAYMENT ===\n\n");

    char consumer_id[MAX_CONSUMER_ID_LENGTH];
    safe_input_string("ENTER CONSUMER NUMBER: ", consumer_id, MAX_CONSUMER_ID_LENGTH);

    int consumer_index = find_consumer_index(consumer_id, internet, sizeof(internet) / sizeof(internet[0]));
    if (consumer_index == -1)
    {
        display_error("Invalid consumer number");
        return;
    }

    // Verify account linkage
    char account_str[4];
    sprintf(account_str, "%03d", p);
    if (strcmp(internet[consumer_index].account_number, account_str) != 0)
    {
        display_error("Consumer number not linked to this account");
        return;
    }

    // Calculate bill based on package
    int package_mbps = atoi(internet[consumer_index].package_type);
    float base_bill = 0;

    if (package_mbps == 35)
        base_bill = INTERNET_35MBPS_RATE;
    else if (package_mbps == 25)
        base_bill = INTERNET_25MBPS_RATE;
    else if (package_mbps == 15)
        base_bill = INTERNET_15MBPS_RATE;
    else
    {
        display_error("Invalid package type");
        return;
    }

    // Add TV cable charge if applicable
    float tv_charge = (strcmp(internet[consumer_index].tv_service, "Yes") == 0) ? TV_CABLE_CHARGE : 0;

    // Calculate customer discount
    float discount = 0;
    // Extract years from dates (simplified calculation)
    int start_year = 2023;   // Simplified - should parse actual date
    int current_year = 2023; // Simplified - should get current year
    int customer_years = current_year - start_year;

    if (customer_years >= 10)
        discount = base_bill * OLD_CUSTOMER_DISCOUNT_10_YEARS;
    else if (customer_years >= 5)
        discount = base_bill * OLD_CUSTOMER_DISCOUNT_5_YEARS;

    float total_bill = base_bill + tv_charge - discount;

    printf("\nINTERNET BILL BREAKDOWN:\n");
    printf("Package (%d Mbps): %.2f PKR\n", package_mbps, base_bill);
    if (tv_charge > 0)
        printf("TV Cable: %.2f PKR\n", tv_charge);
    if (discount > 0)
        printf("Customer Discount: -%.2f PKR\n", discount);
    printf("TOTAL BILL: %.2f PKR\n", total_bill);

    int confirm = safe_input_int("\nENTER 1 TO PAY BILL, 0 TO CANCEL: ");
    if (confirm == 1)
    {
        int account_index = find_account_index(p);
        if (info[account_index].bal < total_bill)
        {
            display_error("Insufficient balance");
            return;
        }

        // Process payment
        info[account_index].bal -= total_bill;
        info[INTERNET_ACCOUNT - 1].bal += total_bill;

        // Update last bill paid date
        time_t now = time(NULL);
        strcpy(internet[consumer_index].last_bill_paid, ctime(&now));

        // Log transaction
        char description[100];
        sprintf(description, "INTERNET BILL - %d Mbps package", package_mbps);
        log_transaction(p, total_bill, "INTERNET BILL", description);

        display_success("INTERNET BILL PAID SUCCESSFULLY");
    }
    else
    {
        display_error("Bill payment cancelled");
    }
}

void bills(int p)
{
    printf("\n=== BILL PAYMENT SYSTEM ===\n\n");
    printf("1. ELECTRICITY\n");
    printf("2. WATER\n");
    printf("3. GAS\n");
    printf("4. INTERNET/CABLE\n");
    printf("5. BACK TO MAIN MENU\n");

    int choice = safe_input_int("\nENTER CHOICE: ");

    switch (choice)
    {
    case 1:
        handle_electricity_bill(p);
        break;
    case 2:
        handle_water_bill(p);
        break;
    case 3:
        handle_gas_bill(p);
        break;
    case 4:
        handle_internet_bill(p);
        break;
    case 5:
        endfun(p);
        return;
    default:
        display_error("Invalid choice");
        break;
    }

    sleep(2);
    endfun(p);
}

void filingW()
{
    FILE *filemain = fopen("Main.txt", "w+");
    if (filemain == NULL)
    {
        display_error("Error: Could not open Main.txt for writing");
        return;
    }

    for (int i = 0; i < b; i++)
    {
        if (fprintf(filemain, "%d,%d,%.2f,%s,%s,%s,%s,%s\n",
                    info[i].acc, info[i].pin, info[i].bal, info[i].name,
                    info[i].dob, info[i].num, info[i].nic, info[i].address) < 0)
        {
            display_error("Error writing to file");
            fclose(filemain);
            return;
        }
    }

    fclose(filemain);
    display_success("Data saved successfully");
}
