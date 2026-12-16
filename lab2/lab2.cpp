#include <iostream>
#include <vector>
#include <random>
#include <chrono>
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

int linearSearchMAX(const vector<int>& arr) {
    int maxVal = arr[0];
    for (int i = 1;i < (int)arr.size();i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
    
}
int linearSearchMIN(const vector<int>& arr) {
    int minVal = arr[0];
    for (int i = 1;i < (int)arr.size();i++) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
    }
    return minVal;
}
int linearSearch(const std::vector<int>& arr, int target) {
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) {
            return i; 
        }
    }
    return -1; 
}
int binarySearch(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] > target) {
            right = mid - 1;
        }
        else {
            left = mid + 1;
        }
    }
    return -1;
}

void printArray(const vector<int>& arr) {
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
}
void printMainMenu() {
	cout << "----------МЕНЮ----------" << endl;
	cout << "1. Создать массив (вручную / случайный) " << endl;
	cout << "2. Вывести массив" << endl;
	cout << "3. Сортировки" << endl;
	cout << "4. Поиск минимума / максимума." << endl;
	cout << "5. Среднее мин / макс." << endl;
	cout << "6. Подсчет элементов меньше а/ меньше б" << endl;
	cout << "7. Бинарный / линейный поиск" << endl;
	cout << "8. Индивидуальное задание" << endl;
	cout << "0. Выход." << endl;
}
void printSortMenu() {
    cout << "----------Выберите тип сортировки----------:  " << endl;
	cout << "Выберите тип сортировки:  " << endl;
	cout << "1. Сортировка пузырьком." << endl;
	cout << "2. Сортировка вставками." << endl;
	cout << "3. Сортировка выбором." << endl;
	cout << "4. Гномья сортировка." << endl;
	cout << "5. Быстрая сортировка." << endl;
	cout << "0. Вернуться в меню." << endl;
}
void printMaxMinMenu() {
	cout << "----------Выберите тип поиска----------:  " << endl;
	cout << "1. Найти минимум в неотсортированном массиве." << endl;
	cout << "2. Найти минимум в отсортированном массиве." << endl;
	cout << "3. Найти максимум в неотсортированном массиве." << endl;
	cout << "4. Найти максимум в отсортированном массиве." << endl;
	cout << "0. Вернуться в меню." << endl;
}

vector<int> createRandomArray(int size, int minValue, int maxValue) {
	vector<int> arr(size);
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dis(minValue, maxValue);
	for (int i = 0; i < size; ++i) {
		arr[i] = dis(gen);
	}
	return arr;
}
vector <int> createUsersArray(int size) {
    vector<int> arr;
    if (size > 0) {
        cout << "Начните ввод элементов массива, после ввода необходимого значения нажмите ENTER, ввод закончится после заполнения массива необходимым количеством элементов" << endl;
        arr.resize(size);
        for (int i = 0;i < size;i++) {
            cin >> arr[i];
        }
    }
    else {
        cout << "Похоже вы ввели неположительное число, попробуйте ввести другое" << endl; // остается нулевой массив
    }
    return arr;
}

int main() {
    vector<int> arr;
    vector<int> original;
    
    bool isCreated = false;
    setlocale(0, "");
    int menuChoose;
    do {
        printMainMenu();
        cin >> menuChoose;
        switch (menuChoose) {
        case 0:
            cout << "Завершение программы.." << endl;  
            break;
        case 1: {
            cout << "1.Создать массив самим." << endl;
            cout << "2 Создать массив из случайных значений." << endl;
            cout << "0.Отменить создание массива." << endl;
            int sel;
            cin >> sel;
            switch (sel) {
			    case 0:
				    break;
                case 1: {
                    int size;
                    cout << "Введите колво эллементов массива." << endl;
                    cin >> size;
                    arr = createUsersArray(size);
                    original = arr;
                    cout << "Массив создан." << endl;
                    break;
                }
                case 2: {
                    arr = createRandomArray(100, -99, 99);
				    original = arr;
                    cout << "Массив создан." << endl;
                    break;
                }
                default:
                    break;
            }
            break;
        }
        case 2:
            printArray(arr);
            break;
        case 3: {
            int sortChoice;
            do {
                printSortMenu();
                cin >> sortChoice;
                switch (sortChoice) {
                    case 0: // выход в меню
                        break; 
                    case 1: {
                        auto t1 = chrono::steady_clock::now();
                        bubbleSort(arr);
                        auto t2 = chrono::steady_clock::now();
                        auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                        cout << "Время сортировки пузырьком: " << us << " мкс" << endl;
                        break;
                    }
                    case 2: {
                        auto t1 = chrono::steady_clock::now();
                        insertionSort(arr);
                        auto t2 = chrono::steady_clock::now();
                        auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                        cout << "Время сортировки вставками: " << us << " мкс" << endl;
                        break;
                    }
                    case 3: {
                        auto t1 = chrono::steady_clock::now();
                        selectionSort(arr);
                        auto t2 = chrono::steady_clock::now();
                        auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                        cout << "Время сортировки выбором: " << us << " мкс" << endl;
                        break;
                    }
                    case 4: {
                        auto t1 = chrono::steady_clock::now();
                        gnomeSort(arr);
                        auto t2 = chrono::steady_clock::now();
                        auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                        cout << "Время гномьей сортировки: " << us << " мкс" << endl;
                        break;
                    }
                    case 5: {
                        auto t1 = chrono::steady_clock::now();
                        quickSort(arr, 0, arr.size() - 1);
                        auto t2 = chrono::steady_clock::now();
                        auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                        cout << "Время быстрой сортировки: " << us << " мкс" << endl;
                        break;
                    }
                    default:
                        cout << "Неверный выбор!" << endl;
                        break;
                }
            } while (sortChoice != 0);
            break;
        }
        case 4: {
            int maxminChoice;
			cout << "" << endl;
            do {
                printMaxMinMenu();
			    cin >> maxminChoice;
                switch (maxminChoice) {
				case 0: 
					break;
                case 1: {
                    auto t1 = chrono::steady_clock::now();
                    linearSearchMIN(original);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время поиска минимального значения: " << us << " мкс" << endl;
                    cout << "Минимальное значение = " << linearSearchMIN(original) << endl;
                    break;
                }
                case 2: {
                    int min;
                    arr = original;
                    bubbleSort(arr);    
                    auto t1 = chrono::steady_clock::now();
					min = arr[0];
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время поиска минимального значения: " << us << " мкс" << endl;
                    cout << "Минимальное значение = " << min << endl;
                    break;
                }
                case 3: {
                    auto t1 = chrono::steady_clock::now();
                    linearSearchMAX(original);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время поиска максимального значения: " << us << " мкс" << endl;
                    cout << "Максимальное значение = " << linearSearchMAX(original) << endl;
                    break;
                }
                case 4: {
                    int max;
                    auto t1 = chrono::steady_clock::now();
                    arr = original;
                    bubbleSort(arr);
                    max = arr[arr.size() - 1];

                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время поиска максимального значения: " << us << " мкс" << endl;
                    cout << "Максимальное значение = " << max << endl;
                    break;
                }
                default:
					cout << "Неверная команда" << endl;
                    break;
                }
            } while (maxminChoice != 0);
            break;
        }   
        default:
            cout << "Неверная команда" << endl;
            break;
        }
    } while (menuChoose != 0);
    return 0;
}