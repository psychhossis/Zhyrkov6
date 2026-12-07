#include <iostream>
#include <string>
#include <limits>  // бібліотека для очищення буфера введення
using namespace std;

const int N = 50;  // максимальний розмір масиву

int inputInt(const string& prompt, int minVal, int maxVal);
double inputDouble(const string& prompt);

void inputArray(double arr[N], int& n);
void outputArray(const double arr[N], int n);
double sumOutsideRange(const double arr[N], int n, int k, int l);
void removeElementAt(double arr[N], int& n, int k);

void task_array22();
void task_array90();

int main()
{
    setlocale(LC_ALL, "Ukrainian");

    int menu;

    while (true)
	{
		cout << "Оберіть завдання - 1 або 2 (щоб завершити введіть 0): ";
		cin >> menu;

		if (menu == 0)
		{
			cout << "Роботу завершено" << endl;
			break;
		}

		switch (menu)
		{
		case 1:
			task_array22();
			break;
		case 2:
			task_array90();
			break;
		}
		cout << endl;
	}

    return 0;
}

// функція введення цілого числа у діапазоні [minVal; maxVal]
int inputInt(const string& prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < minVal || value > maxVal)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Вказано невірне число. Введіть ціле число у межах [" << minVal << "; " << maxVal << "]" << endl;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// функція введення дійсного числа
double inputDouble(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Вказано невірне число. Введіть коректне дійсне число" << endl;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// функція введення кількості елементів n та елементів дійсного масиву
void inputArray(double arr[N], int& n)
{
    n = inputInt("Введіть кількість елементів масиву n (від 2 до 50): ", 2, N);
    cout << "=====================================================" << endl;
    for (int i = 0; i < n; i++)
    {
        arr[i] = inputDouble("Елемент [" + to_string(i + 1) + "]: ");
    }
}

// функція виведення елементів масиву в рядок у порядку зростання індексів
void outputArray(const double arr[N], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Для завдання 1:
// функція обчислює суму всіх елементів масиву, крім елементів з порядковими номерами від K до L включно
double sumOutsideRange(const double arr[N], int n, int k, int l)
{
    double sum = 0.0;
    // перебираємо індекси масиву від 0 до n - 1
    // порядковий номер елемента дорівнює (i + 1)
    for (int i = 0; i < n; i++)
    {
        int orderNum = i + 1;
        // додаємо до суми лише ті елементи, номер яких не входить у [K; L]
        if (orderNum < k || orderNum > l)
        {
            sum += arr[i];
        }
    }
    return sum;
}

// Завдання 1
void task_array22()
{
    cout << "\n Завдання 1" << endl;
    cout << "=====================================================" << endl;
    double array[N];
    int n;

    inputArray(array, n);

    cout << "=====================================" << endl;
    // введення K і L з урахуванням умови 1 < K <= L <= n
    int k = inputInt("Введіть ціле число K (2 <= K <= " + to_string(n) + "): ", 2, n);
    int l = inputInt("Введіть ціле число L (" + to_string(k) + " <= L <= " + to_string(n) + "): ", k, n);
    cout << "=====================================" << endl;

    cout << "Початковий масив: ";
    outputArray(array, n);

    double result = sumOutsideRange(array, n, k, l);
    cout << "Сума елементів масиву, крім номерів від " << k << " до " << l << " включно: " << result << endl;
}

// Для завдання 2:
// функція видаляє з масиву елемент з порядковим номером K (1 <= K <= n) без допоміжних масивів
void removeElementAt(double arr[N], int& n, int k)
{
    // переносимо всі елементи, що стоять праворуч від K на одну позицію вліво
    for (int i = k - 1; i < n - 1; i++)
    {
        arr[i] = arr[i + 1];
    }
    n--;  // зменшуємо фактичний розмір масиву на 1
}

// Завдання 2
void task_array90()
{
    cout << "\nЗавдання 2" << endl;
    cout << "=====================================================" << endl;
    double array[N];
    int n;

    inputArray(array, n);
    
    cout << "==================================================================" << endl;
    // введення номера елемента K (1 <= K <= n)
    int k = inputInt("Введіть порядковий номер елемента K для видалення (1 <= K <= " + to_string(n) + "): ", 1, n);
    cout << "==================================================================" << endl;

    cout << "Початковий масив: ";
    outputArray(array, n);

    // видаляємо K елемент та виводимо змінений масив
    removeElementAt(array, n, k);
    cout << "Змінений масив після видалення елемента №" << k << ": ";
    outputArray(array, n);
}