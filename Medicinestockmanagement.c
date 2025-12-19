#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Structure Definition ---
struct Medicine {
    int id;
    char name[50];
    int quantity;
    float price;
    char expiry[20];
};

// --- Function Prototypes ---
void addMedicine();
void displayStock();
void searchMedicine();
void updateMedicine();
void deleteMedicine();
void sellMedicine();
void menu();

// --- Global Constants ---
const char *FILE_NAME = "inventory.dat";

int main() {
    menu();
    return 0;
}

// --- Main Menu System ---
void menu() {
    int choice;
    while(1) {
        system("cls"); // Use "clear" for Linux/Mac, "cls" for Windows
        printf("\n============================================\n");
        printf("    MEDICINE STOCK MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Add New Medicine\n");
        printf("2. View Current Stock\n");
        printf("3. Search Medicine\n");
        printf("4. Update Stock/Details\n");
        printf("5. Delete Medicine\n");
        printf("6. Sell Medicine (Billing)\n");
        printf("7. Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addMedicine(); break;
            case 2: displayStock(); break;
            case 3: searchMedicine(); break;
            case 4: updateMedicine(); break;
            case 5: deleteMedicine(); break;
            case 6: sellMedicine(); break;
            case 7: 
                printf("Exiting... Data Saved.\n");
                exit(0);
            default: printf("Invalid Choice! Try again.\n");
        }
        printf("\nPress Enter to continue...");
        getchar(); getchar(); // Pause screen
    }
}

// --- 1. Add Medicine ---
void addMedicine() {
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "ab"); // Append Binary mode

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add New Medicine ---\n");
    printf("Enter ID: ");
    scanf("%d", &m.id);
    
    // Clear buffer
    while ((getchar()) != '\n'); 

    printf("Enter Name: ");
    fgets(m.name, 50, stdin);
    m.name[strcspn(m.name, "\n")] = 0; // Remove newline char

    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);

    printf("Enter Price per unit: ");
    scanf("%f", &m.price);
    
    while ((getchar()) != '\n'); 

    printf("Enter Expiry Date (DD/MM/YYYY): ");
    fgets(m.expiry, 20, stdin);
    m.expiry[strcspn(m.expiry, "\n")] = 0;

    fwrite(&m, sizeof(struct Medicine), 1, fp);
    printf("\nMedicine Added Successfully!\n");

    fclose(fp);
}

// --- 2. Display Stock ---
void displayStock() {
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo Inventory Found (File doesn't exist yet).\n");
        return;
    }

    printf("\n==============================================================================\n");
    printf("%-5s %-20s %-10s %-10s %-15s\n", "ID", "Name", "Qty", "Price", "Expiry");
    printf("==============================================================================\n");

    while(fread(&m, sizeof(struct Medicine), 1, fp)) {
        printf("%-5d %-20s %-10d %-10.2f %-15s\n", m.id, m.name, m.quantity, m.price, m.expiry);
    }
    
    fclose(fp);
}

// --- 3. Search Medicine ---
void searchMedicine() {
    int id, found = 0;
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No data found.\n");
        return;
    }

    printf("\nEnter Medicine ID to search: ");
    scanf("%d", &id);

    while(fread(&m, sizeof(struct Medicine), 1, fp)) {
        if(m.id == id) {
            printf("\n--- Medicine Found ---\n");
            printf("Name: %s\n", m.name);
            printf("Quantity: %d\n", m.quantity);
            printf("Price: %.2f\n", m.price);
            printf("Expiry: %s\n", m.expiry);
            found = 1;
            break;
        }
    }

    if(!found) printf("Medicine with ID %d not found.\n", id);
    fclose(fp);
}

// --- 4. Update Medicine ---
void updateMedicine() {
    int id, found = 0;
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File error.\n");
        return;
    }

    printf("\nEnter Medicine ID to update: ");
    scanf("%d", &id);

    while(fread(&m, sizeof(struct Medicine), 1, fp)) {
        if(m.id == id) {
            found = 1;
            printf("Current Name: %s, Qty: %d, Price: %.2f\n", m.name, m.quantity, m.price);
            
            printf("Enter New Quantity: ");
            scanf("%d", &m.quantity);
            printf("Enter New Price: ");
            scanf("%f", &m.price);
            printf("Record updated.\n");
        }
        fwrite(&m, sizeof(struct Medicine), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
    } else {
        remove("temp.dat");
        printf("ID not found.\n");
    }
}

// --- 5. Delete Medicine ---
void deleteMedicine() {
    int id, found = 0;
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("No data found.\n");
        return;
    }

    printf("\nEnter Medicine ID to delete: ");
    scanf("%d", &id);

    while(fread(&m, sizeof(struct Medicine), 1, fp)) {
        if(m.id == id) {
            found = 1;
            printf("Medicine '%s' deleted.\n", m.name);
            // We simply DO NOT write this record to the temp file
        } else {
            fwrite(&m, sizeof(struct Medicine), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if(found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
    } else {
        remove("temp.dat");
        printf("ID not found.\n");
    }
}

// --- 6. Sell Medicine ---
void sellMedicine() {
    int id, reqQty, found = 0;
    struct Medicine m;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL) return;

    printf("\nEnter Medicine ID to sell: ");
    scanf("%d", &id);

    while(fread(&m, sizeof(struct Medicine), 1, fp)) {
        if(m.id == id) {
            found = 1;
            printf("Medicine: %s | Available Stock: %d | Price: %.2f\n", m.name, m.quantity, m.price);
            printf("Enter Quantity to sell: ");
            scanf("%d", &reqQty);

            if(reqQty <= m.quantity) {
                m.quantity -= reqQty;
                printf("\n--- BILL ---\n");
                printf("Item: %s\n", m.name);
                printf("Qty: %d\n", reqQty);
                printf("Total Amount: $%.2f\n", reqQty * m.price);
                printf("------------\n");
            } else {
                printf("Insufficient Stock! Sale Cancelled.\n");
            }
        }
        fwrite(&m, sizeof(struct Medicine), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
    } else {
        remove("temp.dat");
        printf("Medicine ID not found.\n");
    }
}
