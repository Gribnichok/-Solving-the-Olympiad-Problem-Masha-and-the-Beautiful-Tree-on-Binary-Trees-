#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <windows.h>
#include <functional>
using namespace std;


struct Node {
    int value;
    Node* left;
    Node* right;
    bool isLeaf;

    Node() : value(0), left(nullptr), right(nullptr), isLeaf(false) {}

    friend ostream& operator<<(ostream& os, const Node* root);
};

ostream& operator<<(ostream& os, const Node* root) {
    function<void(const Node*, string, bool)> dfs =
        [&](const Node* node, string prefix, bool isLeft)
        {
            if (!node) return;

            os << prefix;
            os << (isLeft ? "|-- " : "-- ");
            os << node->value << "\n";

            string newPrefix = prefix + (isLeft ? "|   " : "    ");

            if (node->left || node->right) {
                dfs(node->left, newPrefix, true);
                dfs(node->right, newPrefix, false);
            }
        };

    dfs(root, "", true);
    return os;
}


Node* buildTree(int depth) {
    if (depth == 0) {
        Node* leaf = new Node();
        leaf->isLeaf = true;
        return leaf;
    }
    Node* node = new Node();
    node->left = buildTree(depth - 1);
    node->right = buildTree(depth - 1);
    return node;
}

//   Заполнение листьев значениями перестановки

void fillLeaves(Node* node, const vector<int>& arr, int& idx) {
    if (node->isLeaf) {
        node->value = arr[idx++];
        return;
    }
    fillLeaves(node->left, arr, idx);
    fillLeaves(node->right, arr, idx);
}


int findMax(Node* node) {
    if (node->isLeaf) return node->value;
    return max(findMax(node->left), findMax(node->right));
}

//   Сбор листьев слева направо

void collectLeaves(Node* node, vector<int>& out) {
    if (node->isLeaf) {
        out.push_back(node->value);
        return;
    }
    collectLeaves(node->left, out);
    collectLeaves(node->right, out);
}

//   Решение задачи Маши
int solveTree(Node* node) {
    if (node->isLeaf) return 0;

    int ans = 0;
    int maxL = findMax(node->left);
    int maxR = findMax(node->right);

    // Если порядок листьев нарушен — меняем поддеревья
    if (maxL > maxR) {
        swap(node->left, node->right);
        ans++;
    }

    return ans + solveTree(node->left) + solveTree(node->right);
}

//   Проверка: число m — степень двойки
bool isPowerOfTwo(int m) {
    return (m > 0 && (m & (m - 1)) == 0);
}

//   Проверка корректности перестановки
bool validPermutation(const vector<int>& arr) {
    int m = arr.size();
    vector<int> cnt(m + 1, 0);

    for (int x : arr) {
        if (x < 1 || x > m) return false;
        cnt[x]++;
        if (cnt[x] > 1) return false;
    }
    return true;
}

int main() {
    setlocale(LC_ALL, "RU");

    //выбор ввода
    cout << "Выберите способ ввода данных:\n";
    cout << "1 — ввод с консоли\n";
    cout << "2 — ввод из файла\n";
    cout << "Ваш выбор: ";

    int mode;
    cin >> mode;

    istream* input = &cin;
    ifstream fin;

    if (mode == 2) {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;
        fin.open(filename);
        if (!fin) {
            cout << "Ошибка: файл не найден\n";
            return 0;
        }
        input = &fin;
    }
    if (mode != 1 && mode != 2) {
        cout << "Выбранный режим отсутствует";
        return 0;
    }

    // выбор вывода 
    cout << "\nКуда выводить результаты?\n";
    cout << "1 — консоль\n";
    cout << "2 — файл cout.txt\n";
    cout << "Ваш выбор: ";

    int outMode;
    cin >> outMode;

    ostream* out = &cout;
    ofstream fout;

    if (outMode == 2) {
        fout.open("cout.txt");
        if (!fout) {
            cout << "Ошибка создания файла cout.txt\n";
            return 0;
        }
        out = &fout;
    }

    // количество тестов
    int t;
    cout << "Введите количество тестов: ";
    (*input) >> t;

    //ОБРАБОТКА ТЕСТОВ
    while (t--) {
        int m;

        //ввод m
        while (true) {
            cout << "Введите m: ";
            (*input) >> m;

            if (input->fail()) {
                input->clear();
                input->ignore(10000, '\n');
                cout << "Ошибка: введите число.\n";
                continue;
            }

            if (!isPowerOfTwo(m)) {
                cout << "Ошибка: m должно быть степенью двойки.\n";
                continue;
            }
            break;
        }

        vector<int> arr(m);

        // ввод перестановки
        while (true) {
            cout << "Введите листья дерева: ";
            for (int i = 0; i < m; i++) (*input) >> arr[i];

            if (input->fail()) {
                input->clear();
                input->ignore(10000, '\n');
                cout << "Ошибка ввода! Требуются числа.\n\n";
                continue;
            }

            if (!validPermutation(arr)) {
                cout << "Ошибка: требуется перестановка 1.." << m << " без повторов.\n";
                continue;
            }
            break;
        }



        // глубина дерева
        int depth = 0;
        int tmp = m;
        while (tmp > 1) { tmp /= 2; depth++; }

        Node* root = buildTree(depth);
        int idx = 0;
        fillLeaves(root, arr, idx);

        // исходное дерево
        (*out) << "\nИсходное дерево:\n";
        (*out) << root;

        int ops = solveTree(root);

        vector<int> outLeaves;
        collectLeaves(root, outLeaves);

        if (!is_sorted(outLeaves.begin(), outLeaves.end())) {
            (*out) << "\nПосле операций отсортировать невозможно.\n";
            (*out) << "-1\n";
        }
        else {
            (*out) << "\nДерево после всех swap-ов (" << ops << " операций):\n";
            (*out) << root;
            (*out) << "\nМинимальное количество операций: " << ops << "\n";
        }
    }

    return 0;
}
