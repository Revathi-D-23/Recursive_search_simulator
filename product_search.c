#include <stdio.h>
#include <string.h>

/**
 * Project: E-Commerce Product Price Search
 * Algorithm: Recursive Binary Search
 * 
 * This program simulates searching for a product by its price in a sorted e-commerce catalog.
 * It demonstrates how binary search divides the search space in half with each recursive call.
 */

// Function Prototypes
int binarySearch(int prices[], int low, int high, int target);
void displayCatalog(int prices[], char *products[], int size);

int main() {
    // 1. Data Setup - The prices MUST be sorted for Binary Search
    int prices[] = {100, 200, 300, 450, 600, 850, 1200, 1500, 2000};
    char *products[] = {
        "Budget Earbuds", "Basic Mouse", "Keyboard", "Gaming Pad", 
        "Desk Lamp", "Webcam", "Monitor", "Office Chair", "Gaming Desk"
    };
    int size = sizeof(prices) / sizeof(prices[0]);
    
    int target, result;
    char choice;

    printf("=== E-Commerce Price Search System ===\n");
    
    do {
        // Display available products
        displayCatalog(prices, products, size);

        // 2. User Input
        printf("\nEnter the price to search for: ");
        if (scanf("%d", &target) != 1) {
            printf("Invalid input. Please enter a number.\n");
            // Clear input buffer
            while(getchar() != '\n'); 
            continue;
        }

        printf("\n--- Starting Recursive Binary Search for %d ---\n", target);
        
        // 3. Execution - Recursive Call
        result = binarySearch(prices, 0, size - 1, target);

        // 4. Output Results
        if (result != -1) {
            printf("\n>> SUCCESS: Product found!\n");
            printf(">> Item: %s\n", products[result]);
            printf(">> Index: %d\n", result);
            printf(">> Price: %d\n", prices[result]);
        } else {
            printf("\n>> Product with price %d not found in our catalog.\n", target);
        }

        // 5. Repeat Option
        printf("\nWould you like to search again? (y/n): ");
        scanf(" %c", &choice);
        printf("\n--------------------------------------\n");

    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the E-Commerce Price Search System.\n");
    return 0;
}

/**
 * Recursive Binary Search Implementation
 * Returns index of target if found, else returns -1
 */
int binarySearch(int arr[], int low, int high, int target) {
    if (low > high) {
        return -1; // Base case: Target not found
    }

    // Calculate mid point
    int mid = low + (high - low) / 2;

    // Show mid value during recursion for understanding
    printf("DEBUG: low=%d, high=%d, mid=%d [Value at mid: %d]\n", low, high, mid, arr[mid]);

    // Check if target is at mid
    if (arr[mid] == target) {
        return mid;
    }

    // If target is smaller, search in left half
    if (target < arr[mid]) {
        return binarySearch(arr, low, mid - 1, target);
    }

    // If target is larger, search in right half
    return binarySearch(arr, mid + 1, high, target);
}

/**
 * Helper function to display the catalog
 */
void displayCatalog(int prices[], char *products[], int size) {
    printf("\nAvailable Products Catalog:\n");
    printf("%-5s | %-15s | %-10s\n", "Idx", "Product Name", "Price");
    printf("--------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-5d | %-15s | $%d\n", i, products[i], prices[i]);
    }
}
