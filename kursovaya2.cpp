#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;


vector<int> graph;
int n = 0;
bool debugMode = false;
const string HISTORY_FILE = "history.txt";


void saveHistory(int start, bool found, int entry, int length) {
    ofstream fout(HISTORY_FILE, ios::app); // ios::app - дописывать в конец файла
    if (!fout) return;

    fout << "--------------------------------------\n";
    fout << "Размер графа (N): " << n << endl;
    fout << "Граф: ";
    for (int x : graph) fout << x << " ";
    fout << "\nСтартовая вершина: " << start << endl;

    if (found) {
        fout << "Результат: Цикл найден!\n";
        fout << "Вход в цикл: " << entry << ", Длина: " << length << endl;
        fout << "Путь цикла: ";
        int current = entry;
        for (int i = 0; i < length; i++) {
            fout << current << (i == length - 1 ? "" : " -> ");
            current = graph[current];
        }
        fout << " (возврат в " << entry << ")\n";
    }
    else {
        fout << "Результат: Цикл не обнаружен.\n";
    }
    fout << "--------------------------------------\n\n";
    fout.close();
}

void showHistory() {
    ifstream fin(HISTORY_FILE);
    if (!fin) {
        cout << "История пуста или файл не найден.\n";
        return;
    }
    cout << "\n========== ИСТОРИЯ ЗАПУСКОВ ==========\n";
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    cout << "======================================\n";
    fin.close();
}

void inputManual() {
    cout << "Введите " << n << " значений (целевая вершина для каждого i от 0 до " << n - 1 << "):\n";
    cout << "(Введите -1, если из вершины нет выхода)\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        cin >> graph[i];
    }
}

void inputRandom() {
    srand(time(nullptr));
    for (int i = 0; i < n; i++) {
        graph[i] = rand() % n;
    }
    cout << "Граф сгенерирован случайно (функциональный: 1 выход у каждой вершины).\n";
}


void inputRandomChaotic() {
    srand(time(nullptr));
    cout << "Генерирую 'неправильный' граф (тупики и некорректные переходы)...\n";
    for (int i = 0; i < n; i++) {
        int chance = rand() % 10;
        if (chance <3) {
            graph[i] = -1; // Тупик
        }
       
        else {
            graph[i] = rand() % n; // Обычный переход
        }
    }
    cout << "Готово. Такой граф может привести к ошибкам или отсутствию циклов.\n";
}

void inputFromFile() {
    string filename;
    cout << "Имя файла: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cout << "Ошибка открытия файла.\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!(fin >> graph[i])) break;
    }

    fin.close();
    cout << "Граф считан из файла.\n";
}



bool floydAlgorithm(int start, int& entry, int& length) {
    
    if (start < 0 || start >= n || graph[start] == -1 || graph[start] >= n) {
        return false;
    }

    
    int tortoise = graph[start];
    
    if (tortoise == -1 || tortoise >= n) return false;
    int hare = graph[tortoise];

    int step = 1;

    // ЭТАП 1
    while (tortoise != hare) {
        // Проверка на тупик или выход за границы для Зайца
        // Заяц делает два шага, проверяем оба
        if (hare == -1 || hare >= n || graph[hare] == -1 || graph[hare] >= n) {
            if (debugMode) cout << "[СТОП] Заяц покинул пределы графа.\n";
            return false;
        }

        if (debugMode)
            cout << "[Шаг " << step++ << "] Черепаха в " << tortoise << ", Заяц в " << hare << endl;

        tortoise = graph[tortoise];          
        hare = graph[graph[hare]];          
    }

    if (debugMode)
        cout << "[ВСТРЕЧА] Оба в вершине " << tortoise << "\n";

    // ЭТАП 2
    tortoise = start;
    while (tortoise != hare) {
        tortoise = graph[tortoise];
        hare = graph[hare];
    }
    entry = tortoise;

    // ЭТАП 3
    length = 1;
    hare = graph[entry];
    while (hare != entry) {
        hare = graph[hare];
        length++;
    }
    return true;
}



void printCyclePath(int entry, int length) {
    cout << "Визуализация цикла: ";
    int current = entry;
    for (int i = 0; i < length; i++) {
        cout << current << (i == length - 1 ? "" : " -> ");
        current = graph[current];
    }
    cout << " (возврат в " << entry << ")\n";
}

void printAdjacencyMatrix() {
    cout << "\nМатрица смежности (1 - есть переход):\n   ";
    for (int j = 0; j < n; j++) cout << j << " ";
    cout << "| Тупик";
    cout << "\n  " << string(n * 2 + 8, '-') << "\n";

    for (int i = 0; i < n; i++) {
        cout << i << " |";
        for (int j = 0; j < n; j++) {
            if (graph[i] == j) cout << "1 ";
            else cout << "0 ";
        }
        // Вывод признака тупика
        if (graph[i] == -1) cout << "|  [X]";
        
        else cout << "|";
        cout << endl;
    }
}



int main() {
    setlocale(LC_ALL, "");
    int choice;
    int entry = -1, length = 0;

    do {
        cout << "\n--- МЕНЮ ---\n";
        cout << "1. Задать размер графа (N)\n";
        cout << "2. Ввод вручную\n";
        cout << "3. Случайный граф (стандартный)\n";
        cout << "4. Случайный граф (ХАОТИЧНЫЙ/НЕПРАВИЛЬНЫЙ)\n";
        cout << "5. Загрузить из файла\n";
        cout << "6. Показать матрицу\n";
        cout << "7. ЗАПУСК АЛГОРИТМА\n";
        cout << "8. ПОКАЗАТЬ ИСТОРИЮ(из файла)\n";
        cout << "9. Очистка файла истории \n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        if (!(cin >> choice)) break;

        switch (choice) {
        case 1:
            cout << "Размер: "; cin >> n;
            graph.assign(n, -1);
            break;
        case 2: if (n > 0) inputManual(); break;
        case 3: if (n > 0) inputRandom(); break;
        case 4: if (n > 0) inputRandomChaotic(); break;
        case 5: if (n > 0) inputFromFile(); break;
        case 6: if (n > 0) printAdjacencyMatrix(); break;
        case 7:
            if (n > 0) {
                int start;
                cout << "Стартовая вершина: "; cin >> start;
                bool found = floydAlgorithm(start, entry, length);
                if (found) {
                    cout << "\nРЕЗУЛЬТАТ:\n";
                    cout << "Точка входа: " << entry << "\n";
                    cout << "Длина цикла: " << length << "\n";
                    printCyclePath(entry, length);
                }
                else {
                    cout << "\nЦикл не обнаружен или граф некорректен для алгоритма.\n";
                }
                saveHistory(start, found, entry, length);
            }
            break;
        case 8:
            showHistory();
            break;
        case 9:
        {
            ofstream f(HISTORY_FILE, ios::trunc); 
            cout << "История очищена.\n";
            break;
        }
        }
    } while (choice != 0);

    return 0;
}