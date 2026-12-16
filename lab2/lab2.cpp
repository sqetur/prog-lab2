#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <cmath>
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
int averageMinMax(const vector<int>& arr) {
    int minVal = linearSearchMIN(arr);
    int maxVal = linearSearchMAX(arr);
    int average = round((double(minVal) + maxVal) / 2);
    return average;
}

vector<int> findAllIndexesLinear(const vector<int>& arr, int target) {
    vector<int> indexes;
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] == target) {
            indexes.push_back(i);
        }
    }
    return indexes;
}
vector<int> findAllIndexesBinary(const vector<int>& arr, int target) {
    vector<int> indexes;
    if (arr.empty()) {
        return indexes;
    }
    int left = 0;
    int right = arr.size() - 1;
    int first = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] >= target) {
            if (arr[mid] == target) {
                first = mid;
            }
            right = mid - 1;
        }
        else {
            left = mid + 1;
        }
    }
    if (first == -1) {
        return indexes;
    }
    for (int i = first; i < arr.size() && arr[i] == target; i++) {
        indexes.push_back(i);
    }
    return indexes;
}

int linearCountLess(const vector<int>& arr, int a) {
    int count = 0;
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] < a) {
            count++;
        }
    }
    return count;
}
int linearCountMore(const vector<int>& arr, int b) {
    int count = 0;
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] > b) {
            count++;
        }
    }
    return count;
}
int binaryCountLess(const vector<int>& arr, int a) {
    if (arr.empty()) {
        return 0;
    }
    int left = 0;
    int right = arr.size();
    while (left < right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] < a) {
            left = mid + 1;
        }
        else {
            right = mid;
        }
    }
    return left;
}
int binaryCountMore(const vector<int>& arr, int b) {
    if (arr.empty()) {
        return 0;
    }
    int left = 0;
    int right = arr.size();

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] <= b) {
            left = mid + 1;
        }
        else {
            right = mid;
        }
    }

    return arr.size() - left;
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
    if (arr.empty()) {
        return -1;
    }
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

void swapElements(vector<int>& arr, int index1, int index2) {
    int temp = arr[index1];
    arr[index1] = arr[index2];
    arr[index2] = temp;
}

int isSorted(const vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return i ;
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
	cout << "6. Подсчет элементов меньше a / больше b" << endl;
	cout << "7. Бинарный / линейный поиск" << endl;
	cout << "8. Обмен элементов" << endl;
	cout << "9. Индивидуальное задание: отсортирован ли массив (26 пункт)" << endl;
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
    const int N = 100;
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
                arr = createRandomArray(N, -99, 99);
                original = arr;
                cout << "Массив создан." << endl;
                break;
            }
            default:
                break;
            }
            break;
        }
        case 2: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            printArray(original);
            break;
        }
        case 3: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            int sortChoice;
            do {
                printSortMenu();
                cin >> sortChoice;
                switch (sortChoice) {
                case 0:
                    break;
                case 1: {
                    arr = original;
                    auto t1 = chrono::steady_clock::now();
                    bubbleSort(arr);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время сортировки пузырьком: " << us << " мкс" << endl;
                    break;
                }
                case 2: {
                    arr = original;
                    auto t1 = chrono::steady_clock::now();
                    insertionSort(arr);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время сортировки вставками: " << us << " мкс" << endl;
                    break;
                }
                case 3: {
                    arr = original;
                    auto t1 = chrono::steady_clock::now();
                    selectionSort(arr);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время сортировки выбором: " << us << " мкс" << endl;
                    break;
                }
                case 4: {
                    arr = original;
                    auto t1 = chrono::steady_clock::now();
                    gnomeSort(arr);
                    auto t2 = chrono::steady_clock::now();
                    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    cout << "Время гномьей сортировки: " << us << " мкс" << endl;
                    break;
                }
                case 5: {
                    arr = original;
                    auto t1 = chrono::steady_clock::now();
                    quickSort(arr, 0, (int)arr.size() - 1);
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
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }

            int maxminChoice;
            cout << "" << endl;
            do {
                const int iterations = 1000;
                printMaxMinMenu();
                cin >> maxminChoice;
                switch (maxminChoice) {
                case 0:
                    break;
                case 1: {
                    int min;
                    auto t1 = chrono::steady_clock::now();
                    for (int i = 0; i < iterations; i++) {
                        min = linearSearchMIN(original);
                    }
                    auto t2 = chrono::steady_clock::now();
                    auto totalTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    double averageTime = (double)totalTime / iterations;
                    cout << "Время поиска минимального значения: " << averageTime << " мкс" << endl;
                    cout << "Минимальное значение = " << min << endl;
                    break;
                }
                case 2: {
                    int min;
                    arr = original;
                    bubbleSort(arr);
                    auto t1 = chrono::steady_clock::now();
                    for (int i = 0; i < iterations; i++) {
                        min = arr[0];
                    }
                    auto t2 = chrono::steady_clock::now();
                    auto totalTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    double averageTime = (double)totalTime / iterations;
                    cout << "Время поиска минимального значения: " << averageTime << " мкс" << endl;
                    cout << "Минимальное значение = " << min << endl;
                    break;
                }
                case 3: {
                    int max;
                    auto t1 = chrono::steady_clock::now();
                    for (int i = 0; i < iterations; i++) {
                        max = linearSearchMAX(original);
                    }
                    auto t2 = chrono::steady_clock::now();
                    auto totalTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    double averageTime = (double)totalTime / iterations;
                    cout << "Время поиска максимального значения: " << averageTime << " мкс" << endl;
                    cout << "Максимальное значение = " << max << endl;
                    break;
                }
                case 4: {
                    int max;
                    arr = original;
                    bubbleSort(arr);
                    auto t1 = chrono::steady_clock::now();
                    for (int i = 0; i < iterations;i++) {
                        max = arr[arr.size() - 1];
                    }
                    auto t2 = chrono::steady_clock::now();
                    auto totalTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                    double averageTime = (double)totalTime / iterations;
                    cout << "Время поиска максимального значения: " << averageTime << " мкс" << endl;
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
        case 5: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            int iterations = 1000;
            int average = averageMinMax(original);
            cout << "Среднее арифметическое минимума и максимума = " << average << endl;
            vector<int> indexes;
            auto t1 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                indexes = findAllIndexesLinear(original, average);
            }
            auto t2 = chrono::steady_clock::now();
            auto totalTime1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            double averageTime1 = (double)totalTime1 / iterations;
            cout << "Поиск в неотсортированном массиве:" << endl;
            if (indexes.empty()) {
                cout << "Совпадений не найдено." << endl;
            }
            else {
                cout << "Индексы: ";
                for (int i : indexes) {
                    cout << i << " ";
                }
                cout << endl;
                cout << "Количество совпадений: " << indexes.size() << endl;
            }
            cout << "Время поиска: " << averageTime1 << " мкс" << endl;

            vector<int> sorted = original;
            quickSort(sorted, 0, (int)sorted.size() - 1);
            vector<int> sortedIndexes;
            auto t3 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                sortedIndexes = findAllIndexesBinary(sorted, average);
            }
            auto t4 = chrono::steady_clock::now();
            auto totalTime2 = chrono::duration_cast<chrono::microseconds>(t4 - t3).count();
            double averageTime2 = (double)totalTime2 / iterations;
            cout << "Поиск в отсортированном массиве:" << endl;
            if (sortedIndexes.empty()) {
                cout << "Совпадений не найдено." << endl;
            }
            else {
                cout << "Индексы: ";
                for (int i : sortedIndexes) {
                    cout << i << " ";
                }
                cout << endl;
                cout << "Количество совпадений: " << sortedIndexes.size() << endl;
            }
            cout << "Время поиска: " << averageTime2 << " мкс" << endl;
            break;
        }
        case 6: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }

            int a, b;
            const int iterations = 1000;

            cout << "Введите число a, меньше которого будут искаться элементы в массиве: ";
            cin >> a;
            cout << "Введите число b, больше которого будут искаться элементы в массиве: ";
            cin >> b;

            int lessLinear;
            int moreLinear;
            auto t1 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                lessLinear = linearCountLess(original, a);
                moreLinear = linearCountMore(original, b);
            }
            auto t2 = chrono::steady_clock::now();
            auto totalTime1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            double averageTime1 = (double)totalTime1 / iterations;

            cout << "Линейный подсчет в неотсортированном массиве:" << endl;
            cout << "Количество элементов меньше a: " << lessLinear << endl;
            cout << "Количество элементов больше b: " << moreLinear << endl;
            cout << "Среднее время подсчета: " << averageTime1 << " мкс" << endl;
            cout << endl;

            vector<int> arr = original;
            quickSort(arr, 0, (int)arr.size() - 1);
            int lessBinary;
            int moreBinary;
            auto t3 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                lessBinary = binaryCountLess(arr, a);
                moreBinary = binaryCountMore(arr, b);
            }
            auto t4 = chrono::steady_clock::now();
            auto totalTime2 = chrono::duration_cast<chrono::microseconds>(t4 - t3).count();
            double averageTime2 = (double)totalTime2 / iterations;

            cout << "Бинарный подсчет в отсортированном массиве:" << endl;
            cout << "Количество элементов меньше a: " << lessBinary << endl;
            cout << "Количество элементов больше b: " << moreBinary << endl;
            cout << "Среднее время подсчета: " << averageTime2 << " мкс" << endl;
            cout << endl;
            break;
        }
        case 7: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            int target;
            int iterations = 1000;
            cout << "Введите элемент, который необходимо найти: ";
            cin >> target;
            int linearIndex;
            auto t1 = chrono::steady_clock::now();
            for (int i = 0;i < iterations; i++) {
                linearIndex = linearSearch(original, target);
            }
            auto t2 = chrono::steady_clock::now();
            auto totalTime1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            double averageTime1 = (double)totalTime1 / iterations;
            cout << "Результат линейного поиска:" << endl;

            if (linearIndex == -1) {
                cout << "Элемент не найден." << endl;
            }
            else {
                cout << "Элемент найден. Индекс: " << linearIndex << endl;
            }
            cout << "Время поиска: " << averageTime1 << " мкс" << endl;

            vector<int> sorted = original;
            quickSort(sorted, 0, (int)sorted.size() - 1);
            int binaryIndex;
            auto t3 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                binaryIndex = binarySearch(sorted, target);
            }
            auto t4 = chrono::steady_clock::now();
            auto totalTime2 = chrono::duration_cast<chrono::microseconds>(t4 - t3).count();
            double averageTime2 = (double)totalTime2 / iterations;
            cout << "Результат бинарного поиска в отсортированном массиве:" << endl;
            if (binaryIndex == -1) {
                cout << "Элемент не найден." << endl;
            }
            else {
                cout << "Элемент найден. Индекс: " << binaryIndex << endl;
            }
            cout << "Время поиска: " << averageTime2 << " мкс" << endl;
            break;
        }
        case 8: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            int index1, index2;
            cout << "Введите индексы элементов для обмена (от 0 до " << original.size() - 1 << "):" << endl;
            cout << "Первый индекс: ";
            cin >> index1;
            cout << "Второй индекс: ";
            cin >> index2;

            if (index1 < 0 || index2 < 0 || index1 >= original.size() || index2 >= original.size()) {
                cout << "Ошибка! Введены некорректные индексы." << endl;
                break;
            }
            arr = original;
            const int iterations = 100001;
            auto t1 = chrono::steady_clock::now();
            for (int i = 0; i < iterations; i++) {
                swapElements(arr, index1, index2);
            }
            auto t2 = chrono::steady_clock::now();
            auto totalTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            double averageTime = (double)totalTime / iterations;
            cout << "Время одного обмена: " << averageTime << " мкс" << endl;
            original = arr;
            break;
        }
        case 9: {
            if (original.empty()) {
                cout << "Сначала создайте массив!" << endl;
                break;
            }
            cout << "Исходный массив:" << endl;
            printArray(original);

            auto t1 = chrono::steady_clock::now();
            int violationIndex = isSorted(original);
            auto t2 = chrono::steady_clock::now();
            auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            if (violationIndex == -1) {
                cout << "Массив отсортирован по возрастанию." << endl;
            }
            else {
                cout << "Массив не отсортирован." << endl;
                cout << "Порядок нарушается на индексе: " << violationIndex << endl;
                cout << "Предыдущий элемент: " << original[violationIndex - 1] << endl;
                cout << "Текущий элемент: " << original[violationIndex] << endl;
            }
            cout << "Время выполнения алгоритма: " << us << " мкс" << endl;
            break;
        }
        default:
            cout << "Неверная команда" << endl;
            break;
        }
    } while (menuChoose != 0);
    return 0;
}