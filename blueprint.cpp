#include<stdio.h>
#include<stdlib.h>
#define Max_size 100

int main(){
	int choice;
	int arr[Max_size];
	int n = 0; // Current number of elements in the array
	
	do{
	printf("\n-------------- Integer List Management --------------\n");
	printf("1. Insert element at any position\n");
	printf("2. Delete element at any position\n");
	printf("3. Update value at any position\n");
	printf("4. Search element in array (Linear/Binary Search)\n");
	printf("5. Display array\n");
	printf("6. Sort array (Bubble/Selection/Insertion Sort)\n");
	printf("7. Exit program\n");
	printf("-----------------------------------------------------------\n");
	printf("Enter your choice: ");
	
	// Read user choice and handle non-numeric input error
	if (scanf("%d", &choice) != 1) { 
        while(getchar() != '\n'); 
        choice = -1;
    }
    
	switch(choice){
		
		// Case 1: Insert element
		case 1:{
			if (n >= Max_size) {
				printf("Error: Array is full, cannot insert!\n");
				break;
			}
			int position;
			printf("Position (index from 0 to %d) you want to insert: ", n);
			scanf("%d", &position);
            
            if (position < 0 || position > n) {
                printf("Error: Invalid position!\n");
                break;
            }
		
			int value;
			printf("Enter the value you want to insert: ");
			scanf("%d", &value); 
            
			for(int i = n; i > position; i--){
				arr[i] = arr[i-1];
			}
			
			arr[position] = value;
			n++;
            printf("Insertion successful! Current number of elements: %d\n", n);
			break;
		}
		
		// Case 2: Delete element
		case 2:{
            if (n == 0) {
                printf("Error: Array is empty, cannot delete!\n");
                break;
            }
		
			int position;
			printf("Position (index from 0 to %d) you want to delete: ", n - 1);
			scanf("%d", &position);
            
            if (position < 0 || position >= n) {
                printf("Error: Invalid position!\n");
                break;
            }
            
			for(int i = position; i < n - 1; i++){
				arr[i] = arr[i + 1];
			}
            
            printf("Deletion of element at position %d successful.\n", position);
		    n--;
		    break;
	    }
        
		// Case 3: Update element
		case 3:{
            if (n == 0) {
                printf("Error: Array is empty, cannot update!\n");
                break;
            }
            
			int position;
			printf("Position (index from 0 to %d) you want to replace: ", n - 1);
			scanf("%d", &position);
            
            if (position < 0 || position >= n) {
                printf("Error: Invalid position!\n");
                break;
            }
		
			int value;
			printf("Enter new value: ");
			scanf("%d", &value);
            
			arr[position] = value;
            printf("Update value %d at position %d successful.\n", value, position);
			break;
		}
			
        // Case 4: Search (Linear/Binary Search)
		case 4:{
			int key, search_choice, i;
			
			if (n == 0) {
				printf("List is empty. Cannot search!\n");
				break;
			}
			
			printf("--- Choose search method ---\n");
			printf("1. Linear Search\n");
			printf("2. Binary Search (REQUIRES ARRAY TO BE SORTED!)\n");
			printf("Enter choice: ");
			scanf("%d", &search_choice);
			
			printf("Enter the value you want to search: ");
			scanf("%d", &key);
			
			if (search_choice == 1) { // LINEAR SEARCH
				int found = 0;
				printf("Linear Search Result:\n");
				for (i = 0; i < n; i++) {
					if (arr[i] == key) {
						printf("  -> Found element %d at position (index) %d\n", key, i);
						found = 1;
					}
				}
				if (found == 0) {
					printf("  -> Element %d not found in the list.\n", key);
				}
				
			} else if (search_choice == 2) { // BINARY SEARCH
                printf("Binary Search Result:\n");
				
				// Binary Search Logic
				int left = 0, right = n - 1;
				int mid, found_index = -1;
				
				while (left <= right) {
					mid = left + (right - left) / 2;
					
					if (arr[mid] == key) {
						found_index = mid;
						break;
					} else if (arr[mid] < key) {
						left = mid + 1;
					} else {
						right = mid - 1;
					}
				}
				
				if (found_index != -1) {
					printf("  -> Found element %d at position (index) %d\n", key, found_index);
				} else {
					printf("  -> Element %d not found in the list.\n", key);
				}
				
			} else {
				printf("Invalid search choice.\n");
			}
			
			break;
		}
		
        // Case 5: Display array
		case 5:{
            // Label for displaying array after sorting (Case 6)
            display_array:
            
            if (n == 0) {
                printf("Current array: [EMPTY]\n");
                break;
            }
            
			printf("Current array (n = %d): [ ", n);
			for(int i = 0; i < n ;i++){
				printf("%d", arr[i]);
                if (i < n - 1) {
                    printf(", "); 
                }
			}
			printf(" ]\n");
			break;
		}
			
        // Case 6: Sort (Bubble/Selection/Insertion Sort)
		case 6: {
			int sort_choice;
			
			if (n <= 1) {
				printf("No sorting needed as the list only has %d element(s).\n", n);
				break;
			}
			
			printf("--- Choose sort method ---\n");
			printf("1. Bubble Sort\n");
			printf("2. Selection Sort\n");
			printf("3. Insertion Sort\n");
			printf("Enter choice: ");
			scanf("%d", &sort_choice);
			
			if (sort_choice == 1) { // BUBBLE SORT
				int i, j, temp, swapped;
				for (i = 0; i < n - 1; i++) {
					swapped = 0; 
					for (j = 0; j < n - i - 1; j++) {
						if (arr[j] > arr[j + 1]) {
							temp = arr[j];
							arr[j] = arr[j + 1];
							arr[j + 1] = temp;
							swapped = 1;
						}
					}
					if (swapped == 0) break;
				}
				printf("Bubble Sort successful.\n");
				
			} else if (sort_choice == 2) { // SELECTION SORT
				int i, j, min_idx, temp;
				for (i = 0; i < n - 1; i++) {
					min_idx = i;
					for (j = i + 1; j < n; j++) {
						if (arr[j] < arr[min_idx])
							min_idx = j;
					}
					// Swap
					if (min_idx != i) {
						temp = arr[i];
						arr[i] = arr[min_idx];
						arr[min_idx] = temp;
					}
				}
				printf("Selection Sort successful.\n");
				
			} else if (sort_choice == 3) { // INSERTION SORT
				int i, key, j;
				for (i = 1; i < n; i++) {
					key = arr[i];
					j = i - 1;
					
					// Move elements greater than key to the right
					while (j >= 0 && arr[j] > key) {
						arr[j + 1] = arr[j];
						j = j - 1;
					}
					arr[j + 1] = key;
				}
				printf("Insertion Sort successful.\n");
				
			} else {
				printf("Invalid sort choice.\n");
				break; 
			}

			// Jump to 'display_array' label in case 5 to show the sorted array
            goto display_array;
		}


        // Case 7: Exit program
		case 7:{
			printf("Exiting program. Goodbye!\n");
			break;
        }
        
		default:
			printf("Invalid choice. Please enter a number from 1 to 7.\n");
		}
			
	
			
	}while(choice != 7);
	return 0;
}
