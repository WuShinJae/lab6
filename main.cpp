#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int N = 50;                                        // максимальний розмір масиву

// ---------- Оголошення функцій (до main) ----------
int input_int(const string &prompt);                      // введення цілого числа з перевіркою
int input_size(const string &prompt);                      // введення розміру масиву (2..N)
void input_array_int(int arr[N], int &n);                  // введення цілочисельного масиву
void output_array(const int arr[N], const int n);          // виведення цілочисельного масиву
int count_monotone_segments(const int arr[N], const int n); // Array39: кількість проміжків монотонності
void shift_left_one(int arr[N], const int n);               // Array80: зсув елементів вліво на 1
void task_array39();                                        // завдання 1: Array39
void task_array80();                                        // завдання 2: Array80

int main() {
    int menu;
    do {                                                   // багаторазовий вибір завдання
        cout << endl << "Task number (1 - Array39, 2 - Array80, -1 - exit): ";
        cin >> menu;
        if (cin.fail()) {                                  // введено не число
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menu = 0;
        }
        switch (menu) {
            case 1: task_array39(); break;
            case 2: task_array80(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);
    return 0;
}

// ---------- Визначення функцій (після main) ----------

// Введення коректного цілого числа (повторює запит при помилці)
int input_int(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Enter an integer!" << endl;
        } else {
            return value;
        }
    }
}

// Введення розміру масиву в межах 2..N
int input_size(const string &prompt) {
    int value;
    while (true) {
        value = input_int(prompt);
        if (value < 2 || value > N)
            cout << "Error! Size must be from 2 to " << N << "!" << endl;
        else
            return value;
    }
}

// Введення цілочисельного масиву розміром n
void input_array_int(int arr[N], int &n) {
    n = input_size("Count of elements (2..50): ");
    for (int i = 0; i < n; i++)
        arr[i] = input_int("Element " + to_string(i + 1) + ": ");
}

// Виведення цілочисельного масиву в рядок
void output_array(const int arr[N], const int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Array39: кількість проміжків монотонності (ділянок зростання або спадання).
// Напрямок визначається знаком різниці сусідніх елементів; рівні елементи
// не починають новий проміжок, а продовжують поточний.
int count_monotone_segments(const int arr[N], const int n) {
    int segments = 1;                                     // перша ділянка починається одразу
    int prev_sign = 0;                                    // напрямок попередньої різниці (0 - ще невідомий)
    for (int i = 1; i < n; i++) {
        int diff = arr[i] - arr[i - 1];
        int cur_sign = (diff > 0) ? 1 : (diff < 0 ? -1 : 0); // знак поточної різниці
        if (cur_sign != 0) {                               // якщо елементи різні
            if (prev_sign != 0 && cur_sign != prev_sign)    // напрямок змінився - нова ділянка
                segments++;
            prev_sign = cur_sign;                           // запам'ятовуємо новий напрямок
        }
    }
    return segments;
}

// Array80: зсув елементів масиву вліво на одну позицію.
// AN переходить в AN-1, ..., A2 - в A1; останній елемент стає 0.
void shift_left_one(int arr[N], const int n) {
    for (int i = 0; i < n - 1; i++)                        // зсуваємо елементи вліво
        arr[i] = arr[i + 1];
    arr[n - 1] = 0;                                        // останній елемент обнулюємо
}

// Array39: Дан масив розміру N. Знайти кількість його проміжків монотонності
// (тобто ділянок, на яких його елементи зростають або зменшуються).
void task_array39() {
    int arr[N];                                            // масив
    int n;                                                 // кількість елементів
    cout << "************* Array39 *****************" << endl;
    input_array_int(arr, n);                               // введення
    cout << "Array elements:" << endl;
    output_array(arr, n);                                  // виведення вихідного масиву
    cout << "Monotone segments count: " << count_monotone_segments(arr, n) << endl; // підрахунок і виведення
}

// Array80: Дан масив розміру N. Здійснити зрушення елементів масиву вліво на одну
// позицію; останній елемент отриманого масиву покласти рівним 0.
void task_array80() {
    int arr[N];                                            // масив
    int n;                                                 // кількість елементів
    cout << "************* Array80 *****************" << endl;
    input_array_int(arr, n);                               // введення
    cout << "Original array:" << endl;
    output_array(arr, n);                                  // виведення вихідного масиву
    shift_left_one(arr, n);                                 // перетворення
    cout << "Shifted array:" << endl;
    output_array(arr, n);                                  // виведення зміненого масиву
}
