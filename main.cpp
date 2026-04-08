/**************************************************************************************************************************************
* Programmer: Raahina Sheik Syed Ali
* Class: CptS 122, Spring 2026; Lecture 01, Lab Section 7
* Date: April 8, 2026
* Description: Merge Sort write in C++: works by recursively breaking down a list into smaller sub-lists until each contains only one element, 
                then merging those sub-lists to produce a final sorted list.
***************************************************************************************************************************************/


#include <iostream>
#include <vector>

using namespace std;

template <typename T>

// Merge two sorted subarrays into one sorted section
void mergeSubarrays(vector<T>& array, int leftStart, int middleIndex, int rightEnd) {
    int leftSize = middleIndex - leftStart + 1;
    int rightSize = rightEnd - middleIndex;

    // Temporary arrays
    vector<T> leftHalf(leftSize);
    vector<T> rightHalf(rightSize);

    // Copy data into leftHalf
    for (int i = 0; i < leftSize; i++) {
        leftHalf[i] = array[leftStart + i];
    }

    // Copy data into rightHalf
    for (int j = 0; j < rightSize; j++) {
        rightHalf[j] = array[middleIndex + 1 + j];
    }

    // Merge the two section back into original array
    int leftIndex = 0;
    int rightIndex = 0;
    int mergedIndex = leftStart;

    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (leftHalf[leftIndex] <= rightHalf[rightIndex]) {
            array[mergedIndex] = leftHalf[leftIndex];
            leftIndex++;
        }
        else {
            array[mergedIndex] = rightHalf[rightIndex];
            rightIndex++;
        }
        mergedIndex++;
    }

    // Copy remaining elements from leftHalf
    while (leftIndex < leftSize) {
        array[mergedIndex] = leftHalf[leftIndex];
        leftIndex++;
        mergedIndex++;
    }

    // Copy remaining elements from rightHalf
    while (rightIndex < rightSize) {
        array[mergedIndex] = rightHalf[rightIndex];
        rightIndex++;
        mergedIndex++;
    }
}

// Recursive merge sort function
// Precondition: array contains unsorted elements
// Postcondition: array is sorted in ascending order
/*ex: [1,3,4,7,10]
base case: when arr.size()=1*/
template <typename T>
void mergeSort(vector<T>& array, int leftStart, int rightEnd) {
    // calculate size of current subarray
    int subarraySize = rightEnd - leftStart + 1;

    // base case: only one element
    if (subarraySize == 1) {
        return;
    }

    // Find middle index
    int middleIndex = leftStart + (rightEnd - leftStart) / 2;

    // Sort left half
    mergeSort(array, leftStart, middleIndex); 

    // Sort right half
    mergeSort(array, middleIndex + 1, rightEnd);

    // Merge both 
    mergeSubarrays(array, leftStart, middleIndex, rightEnd);
    
}


int main() {
    vector<int> numbers = { 1, 4, 10, 3, 7 };

    mergeSort(numbers, 0, numbers.size() - 1);

    cout << "Sorted array: ";
    for (int value : numbers) {
        cout << value << " ";
    }

    return 0;
}