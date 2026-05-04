/*
CMPS 400: Analysis of Algorithms
Assignment 1 - Algorithm Workbench

This program lets the user create one integer dataset and perform:
- Linear Search
- Binary Search
- Selection Sort
- Insertion Sort
- Restore original dataset

The program also reports comparisons, swaps/data moves, sorted status,
and theoretical Big-O complexity.
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

const int MAX_SIZE = 100;
const int MAX_IDS = 100;

struct SearchResult {
    int index;          // index of first match, or -1 if not found
    int comparisons;    // number of comparisons made
    bool found;
};

struct SortResult {
    int comparisons;    // number of value comparisons
    int dataMoves;      // swaps for selection sort, shifts/inserts for insertion sort
};

struct Dataset {
    int id;             // auto-generated
    int values[100];    // current working copy
    int original[100];  // original copy for restore
    int size;           // number of elements
    bool isSorted;      // true if values[] is sorted ascending
};

int generatedIDs[MAX_IDS];
int idCount = 0;

// Pauses the program so the user can read the output before returning to the menu.
void pauseMenu() {
    cout << "\nPress Enter to return to Main Menu!";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Generates a unique five-digit dataset ID during the current program run.
int generateUniqueID() {
    int newID;
    bool duplicate;

    do {
        newID = 10000 + rand() % 90000;
        duplicate = false;

        for (int i = 0; i < idCount; i++) {
            if (generatedIDs[i] == newID) {
                duplicate = true;
                break;
            }
        }
    } while (duplicate);

    if (idCount < MAX_IDS) {
        generatedIDs[idCount] = newID;
        idCount++;
    }

    return newID;
}

// Checks whether the array is sorted in ascending order.
bool checkSorted(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

// Copies one array into another.
void copyArray(int dest[], const int src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

// Displays all values in an array.
void displayArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Displays the current dataset information.
void displayDataset(const Dataset& dataset) {
    cout << "Dataset ID: " << dataset.id << endl;
    cout << "Size: " << dataset.size << endl;
    cout << "Sorted: " << (dataset.isSorted ? "Yes" : "No") << endl;
    cout << "Values: ";
    displayArray(dataset.values, dataset.size);
}

// Performs linear search from left to right.
SearchResult linearSearch(const int arr[], int n, int target) {
    SearchResult result;
    result.index = -1;
    result.comparisons = 0;
    result.found = false;

    for (int i = 0; i < n; i++) {
        result.comparisons++;

        if (arr[i] == target) {
            result.index = i;
            result.found = true;
            return result;
        }
    }

    return result;
}

// Performs iterative binary search on a sorted array.
SearchResult binarySearch(const int arr[], int n, int target) {
    SearchResult result;
    result.index = -1;
    result.comparisons = 0;
    result.found = false;

    int left = 0;
    int right = n - 1;

    while (left <= right) {
        result.comparisons++;

        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            result.index = mid;
            result.found = true;
            return result;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return result;
}

// Sorts the array using selection sort and counts comparisons and swaps.
SortResult selectionSort(int arr[], int n) {
    SortResult result;
    result.comparisons = 0;
    result.dataMoves = 0;

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            result.comparisons++;

            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            result.dataMoves++;
        }
    }

    return result;
}

// Sorts the array using insertion sort and counts comparisons and data moves.
SortResult insertionSort(int arr[], int n) {
    SortResult result;
    result.comparisons = 0;
    result.dataMoves = 0;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            result.comparisons++;

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                result.dataMoves++;
                j--;
            } else {
                break;
            }
        }

        arr[j + 1] = key;
        result.dataMoves++;
    }

    return result;
}

// Creates a new dataset using either manual input or random values.
void createDataset(Dataset& dataset, bool& hasDataset) {
    int size;
    int method;

    cout << "Enter dataset size (1-100): ";
    cin >> size;

    while (size < 1 || size > 100) {
        cout << "Invalid size. Enter dataset size (1-100): ";
        cin >> size;
    }

    dataset.size = size;
    dataset.id = generateUniqueID();

    cout << "Choose input method:\n";
    cout << "1- Manual\n";
    cout << "2- Random\n";
    cout << "Choice: ";
    cin >> method;

    while (method != 1 && method != 2) {
        cout << "Invalid choice. Enter 1 for Manual or 2 for Random: ";
        cin >> method;
    }

    if (method == 1) {
        for (int i = 0; i < size; i++) {
            cout << "Enter value " << i + 1 << ": ";
            cin >> dataset.values[i];
        }
    } else {
        int minValue;
        int maxValue;

        cout << "Enter minimum random value: ";
        cin >> minValue;
        cout << "Enter maximum random value: ";
        cin >> maxValue;

        while (minValue > maxValue) {
            cout << "Minimum cannot be greater than maximum.\n";
            cout << "Enter minimum random value: ";
            cin >> minValue;
            cout << "Enter maximum random value: ";
            cin >> maxValue;
        }

        for (int i = 0; i < size; i++) {
            dataset.values[i] = minValue + rand() % (maxValue - minValue + 1);
        }
    }

    copyArray(dataset.original, dataset.values, size);
    dataset.isSorted = checkSorted(dataset.values, size);
    hasDataset = true;

    cout << "\nGreat! A new dataset has been created.\n";
    displayDataset(dataset);
}

// Handles linear search menu option.
void runLinearSearch(const Dataset& dataset, bool hasDataset) {
    if (!hasDataset) {
        cout << "No dataset has been created yet.\n";
        return;
    }

    int target;
    cout << "Enter target value: ";
    cin >> target;

    SearchResult result = linearSearch(dataset.values, dataset.size, target);

    cout << "\n------ Linear Search Report ------\n";
    cout << "Target: " << target << endl;
    cout << "Found: " << (result.found ? "Yes" : "No") << endl;
    cout << "Index: " << result.index << endl;
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Theoretical Complexity:\n";
    cout << "Best Case: O(1)\n";
    cout << "Average Case: O(n)\n";
    cout << "Worst Case: O(n)\n";
    cout << "----------------------------------\n";
}

// Handles binary search menu option.
void runBinarySearch(const Dataset& dataset, bool hasDataset) {
    if (!hasDataset) {
        cout << "No dataset has been created yet.\n";
        return;
    }

    if (!dataset.isSorted) {
        cout << "Binary Search cannot run because the dataset is not sorted.\n";
        return;
    }

    int target;
    cout << "Enter target value: ";
    cin >> target;

    SearchResult result = binarySearch(dataset.values, dataset.size, target);

    cout << "\n------ Binary Search Report ------\n";
    cout << "Target: " << target << endl;
    cout << "Found: " << (result.found ? "Yes" : "No") << endl;
    cout << "Index: " << result.index << endl;
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Theoretical Complexity:\n";
    cout << "Best Case: O(1)\n";
    cout << "Average Case: O(log n)\n";
    cout << "Worst Case: O(log n)\n";
    cout << "----------------------------------\n";
}

// Handles selection sort menu option.
void runSelectionSort(Dataset& dataset, bool hasDataset) {
    if (!hasDataset) {
        cout << "No dataset has been created yet.\n";
        return;
    }

    int before[MAX_SIZE];
    copyArray(before, dataset.values, dataset.size);

    SortResult result = selectionSort(dataset.values, dataset.size);
    dataset.isSorted = true;

    cout << "Before Selection Sort:\n";
    displayArray(before, dataset.size);

    cout << "After Selection Sort:\n";
    displayArray(dataset.values, dataset.size);

    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Swaps: " << result.dataMoves << endl;
    cout << "Theoretical Complexity:\n";
    cout << "Time Complexity: O(n^2)\n";
    cout << "Auxiliary Space: O(1)\n";
}

// Handles insertion sort menu option.
void runInsertionSort(Dataset& dataset, bool hasDataset) {
    if (!hasDataset) {
        cout << "No dataset has been created yet.\n";
        return;
    }

    int before[MAX_SIZE];
    copyArray(before, dataset.values, dataset.size);

    SortResult result = insertionSort(dataset.values, dataset.size);
    dataset.isSorted = true;

    cout << "Before Insertion Sort:\n";
    displayArray(before, dataset.size);

    cout << "After Insertion Sort:\n";
    displayArray(dataset.values, dataset.size);

    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Data Moves: " << result.dataMoves << endl;
    cout << "Theoretical Complexity:\n";
    cout << "Best Case: O(n)\n";
    cout << "Average Case: O(n^2)\n";
    cout << "Worst Case: O(n^2)\n";
    cout << "Auxiliary Space: O(1)\n";
}

// Restores the original dataset.
void restoreOriginal(Dataset& dataset, bool hasDataset) {
    if (!hasDataset) {
        cout << "No dataset has been created yet.\n";
        return;
    }

    copyArray(dataset.values, dataset.original, dataset.size);
    dataset.isSorted = checkSorted(dataset.values, dataset.size);

    cout << "Dataset ID: " << dataset.id << endl;
    cout << "Restored contents: ";
    displayArray(dataset.values, dataset.size);
    cout << "Sorted: " << (dataset.isSorted ? "Yes" : "No") << endl;
    cout << "Original dataset restored successfully!\n";
}

// Displays the main menu.
void showMenu() {
    cout << "\n*************** Algorithm Workbench ***************\n";
    cout << "Type a number to choose an action:\n";
    cout << "1- Create a new dataset\n";
    cout << "2- Display current dataset\n";
    cout << "3- Perform Linear Search\n";
    cout << "4- Perform Binary Search\n";
    cout << "5- Sort using Selection Sort\n";
    cout << "6- Sort using Insertion Sort\n";
    cout << "7- Restore original dataset\n";
    cout << "0- Exit\n";
    cout << "Choice: ";
}

int main() {
    srand(time(0));

    Dataset dataset;
    bool hasDataset = false;
    int choice;

    do {
        showMenu();
        cin >> choice;

        cout << endl;

        switch (choice) {
            case 1:
                createDataset(dataset, hasDataset);
                pauseMenu();
                break;

            case 2:
                if (!hasDataset) {
                    cout << "No dataset has been created yet.\n";
                } else {
                    displayDataset(dataset);
                }
                pauseMenu();
                break;

            case 3:
                runLinearSearch(dataset, hasDataset);
                pauseMenu();
                break;

            case 4:
                runBinarySearch(dataset, hasDataset);
                pauseMenu();
                break;

            case 5:
                runSelectionSort(dataset, hasDataset);
                pauseMenu();
                break;

            case 6:
                runInsertionSort(dataset, hasDataset);
                pauseMenu();
                break;

            case 7:
                restoreOriginal(dataset, hasDataset);
                pauseMenu();
                break;

            case 0:
                cout << "Thank you for using the Algorithm Workbench!\n";
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Please choose a valid menu option.\n";
                pauseMenu();
                break;
        }

    } while (choice != 0);

    return 0;
}
