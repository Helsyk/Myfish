#include <stdio.h>

// Функция сортировки пузырьком
// Автор: vadim
void bubbleSort(int arr, int n) {
    // ...
}

void bubbleSort(int arr, int n) {
    for (int i = 0; i < n - 1; i++)      
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1])
                arr[j] = arr[j] + arr[j + 1] - (arr[j + 1] = arr[j]);
}
void bubbleSort(int arr[], int n) {
    // код сортировки
}

int main() {
    int arr[] = {4, 2};
    bubbleSort(arr, 3);
}
