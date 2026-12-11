#include <iostream>
#include <vector>
#include <random>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;
    for (int i = 0; i < n - 1; ++i) {
        swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(arr[i], arr[minIndex]);
        }
    }
}

void gnomeSort(vector<int>& arr) {
    int n = arr.size();
    int i = 0;

    while (i < n) {
        if (i == 0 || arr[i] >= arr[i - 1]) {
            i++;
        }
        else {
            std::swap(arr[i], arr[i - 1]);
            i--;
        }
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(const vector<int>& arr) {
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
}

int main() {
    vector<int> arr;
    bool isCreated = false;
    setlocale(0, "");

    cout << "Создать массив самим(введите 1) или создать массив из случайных значений (введите 2)" << endl;
    int sel;
    cin >> sel;
    switch (sel) {
        case 1:
            // Ввели 1 - создание массива из собственных чисел
            if (sel == 1) {
                cout << "Введите колво эллементов массива: " << endl;
                int k;
                cin >> k;
                cout << "Начните ввод элементов массива, после ввода необходимого значения нажмите ENTER, ввод закончится после заполнения массива необходимым количеством элементов" << endl;
                if (k > 0) {
                    arr.resize(k);
                    for (int i = 0;i < k;i++) {
                        cin >> arr[i];
                    }
                    isCreated = true;
                }
                else {
                    cout << "Похоже вы ввели неположительное число, попробуйте ввести другое" << endl;
                }
            }
            break;
        case 2:
            // Ввели 2 - создание массива из случайных значений
            if (sel == 2) {
                mt19937 gen(random_device{}());
                uniform_int_distribution<> d(-99, 99);
                cout << "Введите колво эллементов массива: " << endl;
                int k;
                cin >> k;
                arr.resize(k);
                for (int i = 0;i < k;i++) {
                    arr[i] = d(gen);
                }
                isCreated = true;
            }
        default :
            cout << "Вы выбрали неверную команду!" << endl;
    }
    if (isCreated) {
        int choice;
        cout << "Массив создан! Выберите тип сортировки: " << endl;
        cout << "1. Сортировка пузырьком." << endl;
        cout << "2. Сортировка вставками." << endl;
        cout << "3. Сортировка выбором." << endl;
        cout << "4. Гномья сортировка." << endl;
        cout << "5. Быстрая сортировка." << endl;
        cin >> choice;
        switch (choice) {
        case 1:
            bubbleSort(arr);
            break;
        case 2:
            insertionSort(arr);
            break;
        case 3:
            selectionSort(arr);
            break;
        case 4:
            gnomeSort(arr);
            break;
        case 5:
            quickSort(arr, 0, arr.size() - 1);
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    }
    else {
        cout << "Произошла ошибка, массив не был заполнен числами." << endl;
    }
    printArray(arr);
    return 0;
}