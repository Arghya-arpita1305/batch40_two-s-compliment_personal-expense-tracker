#include <stdio.h>
#include <string.h>

#define MAX 100

struct Expense
{
    int id;
    char name[50];
    char category[20];
    float amount;
};

struct Expense expenses[MAX];
int expenseCount = 0;
float monthlyBudget = 0.0f;

void setBudget(void);
void addExpense(void);
void displayExpenses(void);
float calculateTotal(void);
void categorySummary(void);
void remainingBudget(void);
void highestCategory(void);
void budgetWarning(void);

int main(void)
{
    int choice;

    printf("========================================\n");
    printf("       PERSONAL EXPENSE TRACKER\n");
    printf("========================================\n");

    do
    {
        printf("\n-------------- MAIN MENU --------------\n");
        printf("1. Set Monthly Budget\n");
        printf("2. Add New Expense\n");
        printf("3. View All Expenses\n");
        printf("4. View Total Spending\n");
        printf("5. Category-wise Expenses\n");
        printf("6. Check Remaining Budget\n");
        printf("7. Highest Spending Category\n");
        printf("8. Budget Warning\n");
        printf("9. Exit\n");
        printf("---------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("Invalid input. Please enter a number.\n");
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                setBudget();
                break;
            case 2:
                addExpense();
                break;
            case 3:
                displayExpenses();
                break;
            case 4:
                printf("\nTotal Spending: Rs. %.2f\n", calculateTotal());
                break;
            case 5:
                categorySummary();
                break;
            case 6:
                remainingBudget();
                break;
            case 7:
                highestCategory();
                break;
            case 8:
                budgetWarning();
                break;
            case 9:
                printf("\nThank you for using Personal Expense Tracker!\n");
                break;
            default:
                printf("\nInvalid choice. Please select 1 to 9.\n");
        }

    } while (choice != 9);

    return 0;
}

void setBudget(void)
{
    float value;

    printf("\nEnter monthly budget: Rs. ");
    if (scanf("%f", &value) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Invalid input. Budget was not changed.\n");
        return;
    }

    if (value <= 0)
    {
        printf("Budget must be greater than zero.\n");
        return;
    }

    monthlyBudget = value;
    printf("Monthly budget set successfully: Rs. %.2f\n", monthlyBudget);
}

void addExpense(void)
{
    int categoryChoice;
    float amount;

    if (expenseCount >= MAX)
    {
        printf("\nExpense limit reached. Cannot add more records.\n");
        return;
    }

    printf("\nEnter expense name: ");
    scanf(" %49[^\n]", expenses[expenseCount].name);

    printf("\nSelect category:\n");
    printf("1. Food\n");
    printf("2. Travel\n");
    printf("3. Books\n");
    printf("4. Entertainment\n");
    printf("Enter category choice: ");

    if (scanf("%d", &categoryChoice) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Invalid category input. Expense not added.\n");
        return;
    }

    switch (categoryChoice)
    {
        case 1:
            strcpy(expenses[expenseCount].category, "Food");
            break;
        case 2:
            strcpy(expenses[expenseCount].category, "Travel");
            break;
        case 3:
            strcpy(expenses[expenseCount].category, "Books");
            break;
        case 4:
            strcpy(expenses[expenseCount].category, "Entertainment");
            break;
        default:
            printf("Invalid category. Expense not added.\n");
            return;
    }

    printf("Enter expense amount: Rs. ");
    if (scanf("%f", &amount) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Invalid amount input. Expense not added.\n");
        return;
    }

    if (amount <= 0)
    {
        printf("Amount must be greater than zero. Expense not added.\n");
        return;
    }

    expenses[expenseCount].id = expenseCount + 1;
    expenses[expenseCount].amount = amount;
    expenseCount++;

    printf("\nExpense added successfully!\n");
}

void displayExpenses(void)
{
    int i;

    if (expenseCount == 0)
    {
        printf("\nNo expenses have been recorded yet.\n");
        return;
    }

    printf("\n================ ALL EXPENSES ================\n");
    printf("%-5s %-22s %-18s %12s\n",
           "ID", "Expense Name", "Category", "Amount");
    printf("-------------------------------------------------------------\n");

    for (i = 0; i < expenseCount; i++)
    {
        printf("%-5d %-22s %-18s Rs. %8.2f\n",
               expenses[i].id,
               expenses[i].name,
               expenses[i].category,
               expenses[i].amount);
    }
}

float calculateTotal(void)
{
    int i;
    float total = 0.0f;

    for (i = 0; i < expenseCount; i++)
    {
        total += expenses[i].amount;
    }

    return total;
}

void categorySummary(void)
{
    int i;
    float food = 0.0f;
    float travel = 0.0f;
    float books = 0.0f;
    float entertainment = 0.0f;

    for (i = 0; i < expenseCount; i++)
    {
        if (strcmp(expenses[i].category, "Food") == 0)
            food += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Travel") == 0)
            travel += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Books") == 0)
            books += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Entertainment") == 0)
            entertainment += expenses[i].amount;
    }

    printf("\n========== CATEGORY-WISE SUMMARY ==========\n");
    printf("Food          : Rs. %.2f\n", food);
    printf("Travel        : Rs. %.2f\n", travel);
    printf("Books         : Rs. %.2f\n", books);
    printf("Entertainment : Rs. %.2f\n", entertainment);
    printf("============================================\n");
}

void remainingBudget(void)
{
    float total;
    float remaining;

    if (monthlyBudget <= 0)
    {
        printf("\nPlease set your monthly budget first.\n");
        return;
    }

    total = calculateTotal();
    remaining = monthlyBudget - total;

    printf("\nMonthly Budget   : Rs. %.2f\n", monthlyBudget);
    printf("Total Spending   : Rs. %.2f\n", total);

    if (remaining >= 0)
        printf("Remaining Budget : Rs. %.2f\n", remaining);
    else
        printf("Budget Exceeded  : Rs. %.2f\n", -remaining);
}

void highestCategory(void)
{
    int i;
    int maxIndex = 0;
    float categoryTotals[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    const char *categoryNames[4] = {
        "Food", "Travel", "Books", "Entertainment"
    };

    for (i = 0; i < expenseCount; i++)
    {
        if (strcmp(expenses[i].category, "Food") == 0)
            categoryTotals[0] += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Travel") == 0)
            categoryTotals[1] += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Books") == 0)
            categoryTotals[2] += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Entertainment") == 0)
            categoryTotals[3] += expenses[i].amount;
    }

    for (i = 1; i < 4; i++)
    {
        if (categoryTotals[i] > categoryTotals[maxIndex])
            maxIndex = i;
    }

    if (expenseCount == 0)
    {
        printf("\nNo expenses recorded. Highest category is unavailable.\n");
        return;
    }

    printf("\nHighest Spending Category: %s\n", categoryNames[maxIndex]);
    printf("Amount Spent: Rs. %.2f\n", categoryTotals[maxIndex]);
}

void budgetWarning(void)
{
    float total;

    if (monthlyBudget <= 0)
    {
        printf("\nPlease set your monthly budget first.\n");
        return;
    }

    total = calculateTotal();

    if (total > monthlyBudget)
        printf("\nWARNING: Monthly budget has been exceeded!\n");
    else if (total == monthlyBudget)
        printf("\nYou have used your entire monthly budget.\n");
    else
        printf("\nYou are within your monthly budget.\n");
}
