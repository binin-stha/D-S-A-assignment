#include <iostream>  // For input and output operations
#include <vector>    // For dynamic arrays (vectors)
#include <algorithm> // Provides sorting and searching functions
#include <cstdlib>   // For rand() function
#include <ctime>     // For seeding rand() with time(0)
#include <chrono>    // For measuring execution time

using namespace std;
using namespace std::chrono;

// Function to generate N random numbers
vector<int> generateRandomNumbers(int N, int minVal = 1, int maxVal = 10000) {
    vector<int> numbers(N); // Create a vector of size N
    for (int &num : numbers) // Loop through each element in the vector
        num = rand() % (maxVal - minVal + 1) + minVal; // Generate a random number in the range [minVal, maxVal]
    return numbers; // Return the generated numbers
}

// Selection Sort Algorithm
void selectionSort(vector<int>& arr) {
    int n = arr.size(); // Get the size of the array
    for (int i = 0; i < n - 1; i++) { // Outer loop for each element
        int minIndex = i; // Assume the current element is the smallest
        for (int j = i + 1; j < n; j++) // Loop through the rest of the array
            if (arr[j] < arr[minIndex]) // If a smaller element is found
                minIndex = j; // Update the minIndex
        swap(arr[i], arr[minIndex]); // Swap the smallest element with the current position
    }
}

// Merge Sort Helper Function
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1; // Size of left subarray
    int n2 = right - mid; // Size of right subarray

    vector<int> L(n1), R(n2); // Temporary arrays for left and right halves
    for (int i = 0; i < n1; i++) L[i] = arr[left + i]; // Copy data to left subarray
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j]; // Copy data to right subarray

    int i = 0, j = 0, k = left; // Initial indexes for subarrays and merged array
    while (i < n1 && j < n2) // Merge the two subarrays
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++]; // Pick smaller element

    while (i < n1) arr[k++] = L[i++]; // Copy remaining elements of L[]
    while (j < n2) arr[k++] = R[j++]; // Copy remaining elements of R[]
}

// Merge Sort Algorithm
void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) { // Base case: if left index is smaller than right index
        int mid = left + (right - left) / 2; // Find the middle point
        mergeSort(arr, left, mid); // Sort first half
        mergeSort(arr, mid + 1, right); // Sort second half
        merge(arr, left, mid, right); // Merge sorted halves
    }
}

// Binary Search Algorithm
int binarySearch(const vector<int>& arr, int key) {
    int low = 0, high = arr.size() - 1; // Set search boundaries
    while (low <= high) { // Continue until low crosses high
        int mid = low + (high - low) / 2; // Find middle index
        if (arr[mid] == key) return mid; // If key is found, return index
        else if (arr[mid] < key) low = mid + 1; // If key is greater, search right half
        else high = mid - 1; // If key is smaller, search left half
    }
    return -1; // Element not found
}

// Interpolation Search Algorithm
int interpolationSearch(const vector<int>& arr, int key) {
    int low = 0, high = arr.size() - 1; // Set search boundaries
    while (low <= high && key >= arr[low] && key <= arr[high]) { // Condition to ensure key is within the range
        if (low == high) // If there's only one element left
            return (arr[low] == key) ? low : -1; // Return index if found

        int pos = low + ((key - arr[low]) * (high - low) / (arr[high] - arr[low])); // Estimate position
        if (arr[pos] == key) return pos; // If key is found, return index
        if (arr[pos] < key) low = pos + 1; // If key is greater, search right half
        else high = pos - 1; // If key is smaller, search left half
    }
    return -1; // Element not found
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator for different outputs each run

    int N;
    cout << "Enter the number of random integers (N): ";
    cin >> N; // User input for the number of elements

    vector<int> numbers = generateRandomNumbers(N); // Generate random numbers
    vector<int> numbersCopy = numbers; // Backup for sorting analysis

    cout << "Unsorted Numbers:\n";
    for (int num : numbers) cout << num << " "; // Print unsorted numbers
    cout << "\n";

    // Sorting using Selection Sort
    auto start = high_resolution_clock::now(); // Start timing
    selectionSort(numbers); // Sort the array
    auto stop = high_resolution_clock::now(); // Stop timing
    auto duration_selection = duration_cast<milliseconds>(stop - start); // Calculate duration

    cout << "Sorted Numbers (Selection Sort):\n";
    for (int num : numbers) cout << num << " "; // Print sorted numbers
    cout << "\nTime taken: " << duration_selection.count() << " ms\n\n"; // Print time taken

    // Restore unsorted array
    numbers = numbersCopy;

    // Sorting using Merge Sort
    start = high_resolution_clock::now(); // Start timing
    mergeSort(numbers, 0, N - 1); // Sort the array
    stop = high_resolution_clock::now(); // Stop timing
    auto duration_merge = duration_cast<milliseconds>(stop - start); // Calculate duration

    cout << "Sorted Numbers (Merge Sort):\n";
    for (int num : numbers) cout << num << " "; // Print sorted numbers
    cout << "\nTime taken: " << duration_merge.count() << " ms\n\n"; // Print time taken

    // Searching
    int key;
    cout << "Enter a number to search: ";
    cin >> key; // User input for the search key

    // Binary Search
    start = high_resolution_clock::now(); // Start timing
    int binaryIndex = binarySearch(numbers, key); // Perform binary search
    stop = high_resolution_clock::now(); // Stop timing
    auto duration_binary = duration_cast<microseconds>(stop - start); // Calculate duration

    if (binaryIndex != -1) cout << "Binary Search: Element found at index " << binaryIndex << "\n";
    else cout << "Binary Search: Element not found\n";
    cout << "Time taken: " << duration_binary.count() << " microseconds\n\n";

    // Interpolation Search
    start = high_resolution_clock::now(); // Start timing
    int interpolationIndex = interpolationSearch(numbers, key); // Perform interpolation search
    stop = high_resolution_clock::now(); // Stop timing
    auto duration_interpolation = duration_cast<microseconds>(stop - start); // Calculate duration

    if (interpolationIndex != -1) cout << "Interpolation Search: Element found at index " << interpolationIndex << "\n";
    else cout << "Interpolation Search: Element not found\n";
    cout << "Time taken: " << duration_interpolation.count() << " microseconds\n";

    return 0; // End program
}