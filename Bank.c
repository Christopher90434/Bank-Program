#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 25
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_RECORDS 100

typedef struct {
    char description[MAX_DESCRIPTION_LENGTH];
    int amount;
    time_t timestamp;
} Transaction;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
    int balance;
    int transaction_count;
    Transaction transactions[MAX_TRANSACTIONS];
} Account;

Account records[MAX_RECORDS];
int recordCount = 0;

// Node structure for Binary Search Tree
typedef struct TreeNode {
    Account *account;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *root = NULL;

// Function to create a new node for BST
TreeNode *createNode(Account *acc) {
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->account = acc;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a node into BST
TreeNode *insert(TreeNode *root, Account *acc) {
    if (root == NULL) {
        return createNode(acc);
    }
    if (acc->account_number < root->account->account_number) {
        root->left = insert(root->left, acc);
    } else if (acc->account_number > root->account->account_number) {
        root->right = insert(root->right, acc);
    }
    return root;
}

// Function to search for a node in BST
TreeNode *search(TreeNode *root, int account_number) {
    if (root == NULL || root->account->account_number == account_number) {
        return root;
    }
    if (account_number < root->account->account_number) {
        return search(root->left, account_number);
    }
    return search(root->right, account_number);
}

// Function to find the minimum value node in a subtree
TreeNode *minValueNode(TreeNode *node) {
    TreeNode *current = node;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// Function to delete a node from BST
TreeNode *deleteNode(TreeNode *root, int account_number) {
    if (root == NULL) {
        return root;
    }
    if (account_number < root->account->account_number) {
        root->left = deleteNode(root->left, account_number);
    } else if (account_number > root->account->account_number) {
        root->right = deleteNode(root->right, account_number);
    } else {
        if (root->left == NULL) {
            TreeNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            TreeNode *temp = root->left;
            free(root);
            return temp;
        }
        TreeNode *temp = minValueNode(root->right);
        root->account = temp->account;
        root->right = deleteNode(root->right, temp->account->account_number);
    }
    return root;
}

typedef struct Node {
    Account *account;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

typedef struct {
    Node *front;
    Node *rear;
} Queue;

typedef struct {
    Account *accounts[MAX_RECORDS];
    int size;
} BinaryHeap;

// Function prototypes
void admin_menu();
void add_new_account();
void show_accounts();
void delete_account();
void deposit_money(Account* acc);
void withdraw_money(Account* acc);
void transfer_money(Account* acc);
void view_account(Account* acc);
void transaction_history();
void add_transaction(Account* acc, char description[], int amount);
void save_transaction_records_to_file();
void save_transaction_to_file(Account* acc, Transaction transaction);
void save_records_to_file();
void load_transaction_records_from_file();
void load_records_from_file();
void clear_screen();
void clear_input_buffer();
void user_menu(Account* acc);
void push(Stack* stack, Account* acc);
Account* pop(Stack* stack);
void enqueue(Queue* queue, Account* acc);
Account* dequeue(Queue* queue);
void test_stack_and_queue();
void cleanup_files();
int binary_search(int account_number);
void sort_accounts();
void sort_transactions(Account* acc);
void search_transactions(Account* acc);

void push(Stack* stack, Account* acc) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->account = acc;
    newNode->next = stack->top;
    stack->top = newNode;
}

Account* pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return NULL;
    }
    Node* temp = stack->top;
    Account* poppedAccount = temp->account;
    stack->top = temp->next;
    free(temp);
    return poppedAccount;
}

void enqueue(Queue* queue, Account* acc) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->account = acc;
    newNode->next = NULL;
    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

Account* dequeue(Queue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return NULL;
    }
    Node* temp = queue->front;
    Account* dequeuedAccount = temp->account;
    queue->front = temp->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return dequeuedAccount;
}

void test_stack_and_queue() {
    Stack stack;
    stack.top = NULL;

    Queue queue;
    queue.front = NULL;
    queue.rear = NULL;

    for (int i = 0; i < recordCount; i++) {
        push(&stack, &records[i]);
    }

    for (int i = 0; i < recordCount; i++) {
        enqueue(&queue, &records[i]);
    }

    printf("Accounts popped from the stack:\n");
    while (stack.top != NULL) {
        Account* acc = pop(&stack);
        printf("Name: %s, Account Number: %d\n", acc->name, acc->account_number);
    }

    printf("\nAccounts dequeued from the queue:\n");
    while (queue.front != NULL) {
        Account* acc = dequeue(&queue);
        printf("Name: %s, Account Number: %d\n", acc->name, acc->account_number);
    }
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void swap(Account **a, Account **b) {
    Account *temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(BinaryHeap *heap, int index) {
    if (index && heap->accounts[index]->account_number < heap->accounts[(index - 1) / 2]->account_number) {
        swap(&heap->accounts[index], &heap->accounts[(index - 1) / 2]);
        heapifyUp(heap, (index - 1) / 2);
    }
}

void heapifyDown(BinaryHeap *heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->accounts[left]->account_number < heap->accounts[smallest]->account_number) {
        smallest = left;
    }
    if (right < heap->size && heap->accounts[right]->account_number < heap->accounts[smallest]->account_number) {
        smallest = right;
    }
    if (smallest != index) {
        swap(&heap->accounts[index], &heap->accounts[smallest]);
        heapifyDown(heap, smallest);
    }
}

void insertToHeap(BinaryHeap *heap, Account *account) {
    heap->accounts[heap->size] = account;
    heap->size++;
    heapifyUp(heap, heap->size - 1);
}

Account* removeFromHeap(BinaryHeap *heap) {
    if (heap->size == 0) {
        return NULL;
    }
    Account *account = heap->accounts[0];
    heap->accounts[0] = heap->accounts[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return account;
}

void bstToHeap(TreeNode *root, BinaryHeap *heap) {
    if (root != NULL) {
        insertToHeap(heap, root->account);
        bstToHeap(root->left, heap);
        bstToHeap(root->right, heap);
    }
}

void printHeap(BinaryHeap *heap) {
    printf("Binary Heap Elements:\n");
    for (int i = 0; i < heap->size; i++) {
        printf("Name: %s, Account Number: %d\n", heap->accounts[i]->name, heap->accounts[i]->account_number);
    }
}

void bubble_sort(Transaction* transactions, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (transactions[j].amount > transactions[j + 1].amount) {
                Transaction temp = transactions[j];
                transactions[j] = transactions[j + 1];
                transactions[j + 1] = temp;
            }
        }
    }
}

int partition(Transaction* transactions, int low, int high) {
    int pivot = transactions[high].amount;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (transactions[j].amount < pivot) {
            i++;
            Transaction temp = transactions[i];
            transactions[i] = transactions[j];
            transactions[j] = temp;
        }
    }
    Transaction temp = transactions[i + 1];
    transactions[i + 1] = transactions[high];
    transactions[high] = temp;
    return (i + 1);
}

void quick_sort(Transaction* transactions, int low, int high) {
    if (low < high) {
        int pi = partition(transactions, low, high);
        quick_sort(transactions, low, pi - 1);
        quick_sort(transactions, pi + 1, high);
    }
}

int binary_search_transaction(Transaction* transactions, int left, int right, char* description) {
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(transactions[mid].description, description);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int interpolation_search_transaction(Transaction* transactions, int count, char* description) {
    int low = 0;
    int high = count - 1;
    while (low <= high && strcmp(description, transactions[low].description) >= 0 && strcmp(description, transactions[high].description) <= 0) {
        if (low == high) {
            if (strcmp(transactions[low].description, description) == 0) {
                return low;
            }
            return -1;
        }
        int pos = low + ((double)(high - low) / (strcmp(transactions[high].description, transactions[low].description) + 1)) * (strcmp(description, transactions[low].description));
        if (strcmp(transactions[pos].description, description) == 0) {
            return pos;
        }
        if (strcmp(transactions[pos].description, description) < 0) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    return -1;
}

int compare_transactions(const void* a, const void* b) {
    return strcmp(((Transaction*)a)->description, ((Transaction*)b)->description);
}


int main() {
    load_records_from_file();
    load_transaction_records_from_file();

    // Construct the BST from the loaded records
    for (int i = 0; i < recordCount; i++) {
        root = insert(root, &records[i]);
    }

    BinaryHeap heap;
    heap.size = 0;

    int user_choice;
    do {
        clear_screen();
        printf("> Welcome to Manja Banking <\n");
        printf("============================\n");
        printf("Select Mode:\n");
        printf("1. Administrator Mode\n");
        printf("2. User Mode\n");
        printf("3. Demonstrate Binary Heap\n");
        printf("4. Exit\n");
        printf("============================\n");
        printf("Mode: ");
        scanf("%d", &user_choice);
        clear_input_buffer(); // Clear buffer after reading integer input

        switch (user_choice) {
            case 1:
                admin_menu();
                break;
            case 2: {
                int acc_num;
                printf("Enter your account number: ");
                scanf("%d", &acc_num);
                clear_input_buffer(); // Clear buffer after reading integer input

                TreeNode *searchResult = search(root, acc_num);
                if (searchResult != NULL) {
                    user_menu(searchResult->account);
                    save_records_to_file();
                    save_transaction_records_to_file();
                } else {
                    printf("Account not found! Press Enter to continue...");
                    getchar(); // Wait for user to press Enter
                }
                break;
            }
            case 3:
                clear_screen();
                bstToHeap(root, &heap);
                printHeap(&heap);
                printf("\nRemoving elements from the Binary Heap:\n");
                Account *account;
                while ((account = removeFromHeap(&heap)) != NULL) {
                    printf("Removed Account - Name: %s, Account Number: %d\n", account->name, account->account_number);
                }
                printf("Press Enter to continue...");
                getchar(); // Wait for user to press Enter
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again. Press Enter to continue...");
                getchar(); // Wait for user to press Enter
                break;
        }
    } while (user_choice != 4);

    cleanup_files();
    return 0;
}

// Remaining code for other functions...
void admin_menu() {
    int admin_choice;
    do {
        clear_screen();
        printf("      Admin Menu\n");
        printf("======================\n");
        printf("1. Add New Account\n");
        printf("2. Show Accounts\n");
        printf("3. Delete Account\n");
        printf("4. Show Binary Heap\n");
        printf("5. Exit Admin Mode\n");
        printf("======================\n");
        printf("Enter your choice: ");
        scanf("%d", &admin_choice);
        clear_input_buffer(); // Clear buffer after reading integer input

        switch (admin_choice) {
            case 1:
                add_new_account();
                break;
            case 2:
                clear_screen();
                show_accounts();
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 3:
                delete_account();
                break;
            case 4:
                clear_screen();
                BinaryHeap heap;
                heap.size = 0;
                bstToHeap(root, &heap);
                printHeap(&heap);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 5:
                printf("Exiting Admin Mode...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                printf("Press Enter to continue...");
                getchar();
        }
    } while (admin_choice != 5);
}

void add_new_account() {
    clear_screen();
    printf("Adding New Account\n");
    if (recordCount < MAX_RECORDS) {
        Account new_account;

        printf("Enter Name: ");
        fgets(new_account.name, MAX_NAME_LENGTH, stdin);
        new_account.name[strcspn(new_account.name, "\n")] = '\0'; // Remove newline character

        printf("Enter Account Number(7-9 Number): ");
        scanf("%d", &new_account.account_number);
        clear_input_buffer(); // Clear buffer after reading integer input

        printf("Enter Initial Balance: ");
        scanf("%d", &new_account.balance);
        clear_input_buffer(); // Clear buffer after reading integer input

        new_account.transaction_count = 0;
        records[recordCount++] = new_account;
        root = insert(root, &new_account); // Insert into the BST

        printf("Account added successfully.\n");
        save_records_to_file();
    } else {
        printf("Maximum number of accounts reached!\n");
    }
}


void show_accounts() {
    printf("Account Details:\n");
    printf("------------------------------------------------------------------------------\n");
    printf("| %-4s | %-25s | %-10s | %-8s | %-15s |\n", "No.", "Name", "Account #", "Balance", "Transactions");
    printf("------------------------------------------------------------------------------\n");
    for (int i = 0; i < recordCount; i++) {
        printf("| %-4d | %-25s | %-10d | %-8d | %-15d |\n", i+1, records[i].name, records[i].account_number, records[i].balance, records[i].transaction_count);
    }
    printf("------------------------------------------------------------------------------\n");
}


void delete_account() {
    int acc_num;
    printf("Enter the account number to delete: ");
    scanf("%d", &acc_num);
    clear_input_buffer(); // Clear buffer after reading integer input

    int index = binary_search(acc_num);

    if (index != -1) {
        root = deleteNode(root, acc_num); // Delete from the BST
        for (int i = index; i < recordCount - 1; i++) {
            records[i] = records[i + 1];
        }
        recordCount--;
        printf("Account deleted successfully.\n");
        save_records_to_file();
    } else {
        printf("Account not found!\n");
    }
}

void user_menu(Account* acc) {
    int user_choice;
    do {
        clear_screen();
        printf("      User Menu\n");
        printf("======================\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Transfer Money\n");
        printf("4. View Account\n");
        printf("5. Transaction History\n");
        printf("6. Sort Transactions\n");
        printf("7. Search Transactions\n");
        printf("8. Exit User Mode\n");
        printf("======================\n");
        printf("Enter your choice: ");
        scanf("%d", &user_choice);
        clear_input_buffer(); // Clear buffer after reading integer input

        switch (user_choice) {
            case 1:
                deposit_money(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 2:
                withdraw_money(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 3:
                transfer_money(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 4:
                clear_screen();
                view_account(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 5:
                clear_screen();
                transaction_history(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 6:
                clear_screen();
                sort_transactions(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 7:
                clear_screen();
                search_transactions(acc);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case 8:
                printf("Exiting User Mode...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (user_choice != 8);
}

void deposit_money(Account* acc) {
    int amount;
    printf("Enter amount to deposit: ");
    scanf("%d", &amount);
    clear_input_buffer(); // Clear buffer after reading integer input

    if (amount > 0) {
        acc->balance += amount;
        add_transaction(acc, "Deposit", amount);
        printf("Deposited %d to account %d.\n", amount, acc->account_number);
        save_transaction_to_file(acc, acc->transactions[acc->transaction_count - 1]);
    } else {
        printf("Invalid amount!\n");
    }
}

void withdraw_money(Account* acc) {
    int amount;
    printf("Enter amount to withdraw: ");
    scanf("%d", &amount);
    clear_input_buffer(); // Clear buffer after reading integer input

    if (amount > 0 && acc->balance >= amount) {
        acc->balance -= amount;
        add_transaction(acc, "Withdraw", -amount);
        printf("Withdraw %d from account %d.\n", amount, acc->account_number);
        save_transaction_to_file(acc, acc->transactions[acc->transaction_count - 1]);
    } else {
        printf("Invalid amount or insufficient balance!\n");
    }
}

void transfer_money(Account* acc) {
    int recipient_account_number;
    int amount;
    printf("Enter recipient account number: ");
    scanf("%d", &recipient_account_number);
    clear_input_buffer(); // Clear buffer after reading integer input

    int index = binary_search(recipient_account_number);
    if (index != -1) {
        Account* recipient_account = &records[index];

        printf("Enter amount to transfer: ");
        scanf("%d", &amount);
        clear_input_buffer(); // Clear buffer after reading integer input

        if (amount > 0 && acc->balance >= amount) {
            acc->balance -= amount;
            recipient_account->balance += amount;
            add_transaction(acc, "Transfer", -amount);
            add_transaction(recipient_account, "Transfer Received", amount);
            printf("Transferred %d from account %d to account %d.\n", amount, acc->account_number, recipient_account_number);
            save_transaction_to_file(acc, acc->transactions[acc->transaction_count - 1]);
            save_transaction_to_file(recipient_account, recipient_account->transactions[recipient_account->transaction_count - 1]);
        } else {
            printf("Invalid amount or insufficient balance!\n");
        }
    } else {
        printf("Recipient account not found!\n");
    }
}

void view_account(Account* acc) {
    printf("Account Details:\n");
    printf("Name: %s\n", acc->name);
    printf("Account Number: %d\n", acc->account_number);
    printf("Balance: %d\n", acc->balance);
    printf("Transaction Count: %d\n", acc->transaction_count);
}

void transaction_history(Account* acc) {
    printf("Transaction History for Account %d:\n", acc->account_number);
    printf("----------------------------------------------------------------\n");
    printf("| %-20s | %-20s     | %-10s |\n", "Date & Time", "Description", "Amount");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < acc->transaction_count; i++) {
        char buffer[26];
        struct tm* tm_info;
        tm_info = localtime(&acc->transactions[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("| %-20s | %-20s     | %-10d |\n", buffer, acc->transactions[i].description, acc->transactions[i].amount);
    }
    printf("----------------------------------------------------------------\n");
}

void add_transaction(Account* acc, char description[], int amount) {
    if (acc->transaction_count < MAX_TRANSACTIONS) {
        Transaction new_transaction;
        strncpy(new_transaction.description, description, MAX_DESCRIPTION_LENGTH);
        new_transaction.amount = amount;
        time(&new_transaction.timestamp);
        acc->transactions[acc->transaction_count++] = new_transaction;
    } else {
        printf("Maximum number of transactions reached!\n");
    }
}

void save_transaction_to_file(Account* acc, Transaction transaction) {
    FILE* file = fopen("transaction_records.txt", "a");
    if (file == NULL) {
        printf("Error opening transaction records file!\n");
        return;
    }
    fprintf(file, "%d,%s,%d,%ld\n", acc->account_number, transaction.description, transaction.amount, transaction.timestamp);
    fclose(file);
}

void save_transaction_records_to_file() {
    FILE* file = fopen("transaction_records.txt", "w");
    if (file == NULL) {
        printf("Error opening transaction records file!\n");
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        for (int j = 0; j < records[i].transaction_count; j++) {
            Transaction transaction = records[i].transactions[j];
            fprintf(file, "%d,%s,%d,%ld\n", records[i].account_number, transaction.description, transaction.amount, transaction.timestamp);
        }
    }
    fclose(file);
}

void load_transaction_records_from_file() {
    FILE* file = fopen("transaction_records.txt", "r");
    if (file == NULL) {
        printf("No transaction records found.\n");
        return;
    }
    int account_number;
    char description[MAX_DESCRIPTION_LENGTH];
    int amount;
    time_t timestamp;

    while (fscanf(file, "%d,%[^,],%d,%ld\n", &account_number, description, &amount, &timestamp) != EOF) {
        int index = binary_search(account_number);
        if (index != -1) {
            Account* acc = &records[index];
            Transaction new_transaction;
            strncpy(new_transaction.description, description, MAX_DESCRIPTION_LENGTH);
            new_transaction.amount = amount;
            new_transaction.timestamp = timestamp;
            acc->transactions[acc->transaction_count++] = new_transaction;
        }
    }
    fclose(file);
}

void save_records_to_file() {
    FILE* file = fopen("records.txt", "w");
    if (file == NULL) {
        printf("Error opening records file!\n");
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        fprintf(file, "%s,%d,%d,%d\n", records[i].name, records[i].account_number, records[i].balance, records[i].transaction_count);
    }
    fclose(file);
}

void load_records_from_file() {
    FILE* file = fopen("records.txt", "r");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }
    while (fscanf(file, "%[^,],%d,%d,%d\n", records[recordCount].name, &records[recordCount].account_number, &records[recordCount].balance, &records[recordCount].transaction_count) != EOF) {
        recordCount++;
    }
    fclose(file);
}

void cleanup_files() {
    remove("records.txt");
    remove("transaction_records.txt");
}

void sort_transactions(Account* acc) {
    int sort_choice;
    printf("Choose Sorting Algorithm:\n");
    printf("1. Bubble Sort\n");
    printf("2. Quick Sort\n");
    printf("Enter your choice: ");
    scanf("%d", &sort_choice);
    clear_input_buffer(); // Clear buffer after reading integer input

    switch (sort_choice) {
        case 1:
            bubble_sort(acc->transactions, acc->transaction_count);
            printf("Transactions sorted using Bubble Sort.\n");
            break;
        case 2:
            quick_sort(acc->transactions, 0, acc->transaction_count - 1);
            printf("Transactions sorted using Quick Sort.\n");
            break;
        default:
            printf("Invalid choice! Sorting aborted.\n");
            return;
    }

    // Display sorted transactions
    transaction_history(acc);
}

void search_transactions(Account* acc) {
    char description[MAX_DESCRIPTION_LENGTH];
    printf("Enter transaction description to search (Deposit, Withdraw, Transfer): ");
    fgets(description, MAX_DESCRIPTION_LENGTH, stdin);
    description[strcspn(description, "\n")] = '\0'; // Remove newline character

    int search_choice;
    printf("Choose Searching Algorithm:\n");
    printf("1. Binary Search\n");
    printf("2. Interpolation Search\n");
    printf("Enter your choice: ");
    scanf("%d", &search_choice);
    clear_input_buffer(); // Clear buffer after reading integer input

    printf("Transactions with description '%s':\n", description);
    printf("----------------------------------------------------------------\n");
    printf("| %-20s | %-20s     | %-10s |\n", "Date & Time", "Description", "Amount");
    printf("----------------------------------------------------------------\n");

    int found = 0; // Flag to check if any transaction is found
    switch (search_choice) {
        case 1:
            for (int i = 0; i < acc->transaction_count; i++) {
                if (strcmp(acc->transactions[i].description, description) == 0) {
                    char buffer[26];
                    struct tm* tm_info;
                    tm_info = localtime(&acc->transactions[i].timestamp);
                    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
                    printf("| %-20s | %-20s     | %-10d |\n", buffer, acc->transactions[i].description, acc->transactions[i].amount);
                    found = 1;
                }
            }
            break;
        case 2:
            // Perform interpolation search
            // Interpolation search requires sorted data
            qsort(acc->transactions, acc->transaction_count, sizeof(Transaction), compare_transactions); // Sort transactions by description
            for (int i = 0; i < acc->transaction_count; i++) {
                if (strcmp(acc->transactions[i].description, description) == 0) {
                    char buffer[26];
                    struct tm* tm_info;
                    tm_info = localtime(&acc->transactions[i].timestamp);
                    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
                    printf("| %-20s | %-20s     | %-10d |\n", buffer, acc->transactions[i].description, acc->transactions[i].amount);
                    found = 1;
                }
            }
            break;
        default:
            printf("Invalid choice! Searching aborted.\n");
            return;
    }
    if (!found) {
        printf("No transactions with description '%s' found.\n", description);
    }
    printf("----------------------------------------------------------------\n");
}

int binary_search(int account_number) {
    int left = 0;
    int right = recordCount - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (records[mid].account_number == account_number) {
            return mid;
        }
        if (records[mid].account_number < account_number) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void sort_accounts() {
    for (int i = 0; i < recordCount - 1; i++) {
        for (int j = 0; j < recordCount - i - 1; j++) {
            if (records[j].account_number > records[j + 1].account_number) {
                Account temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}