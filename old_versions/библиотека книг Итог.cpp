#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <clocale>
#include <fstream>
#include <windows.h>

using namespace std;

// ===== Структура книги =====
struct Book {
    string title;
    string author;
    int year;
    string isbn;
    bool available;
    string holder;
};

// ===== Хранилище =====
vector<Book> library;
const string FILE_NAME = "library.txt";

// ===== Вспомогательные функции =====
vector<string> splitBySemicolon(const string& line) {
    vector<string> parts;
    string cur;
    for (char c : line) {
        if (c == ';') { parts.push_back(cur); cur.clear(); }
        else cur += c;
    }
    parts.push_back(cur);
    return parts;
}

int findIndexByIsbn(const string& isbn) {
    for (size_t i = 0; i < library.size(); ++i)
        if (library[i].isbn == isbn) return (int)i;
    return -1;
}

// ===== Операции =====
void issueBook() {
    cout << "ISBN книги: "; string isbn; getline(cin, isbn);
    int idx = findIndexByIsbn(isbn);
    if (idx == -1) { cout << "Книга не найдена.\n"; return; }
    if (!library[idx].available) {
        cout << "Книга уже выдана: " << library[idx].holder << "\n"; return;
    }
    cout << "Кому выдаём (ФИО): "; string holder; getline(cin, holder);
    library[idx].available = false; library[idx].holder = holder;
    cout << "Книга выдана.\n";
}

void returnBook() {
    cout << "ISBN книги: "; string isbn; getline(cin, isbn);
    int idx = findIndexByIsbn(isbn);
    if (idx == -1) { cout << "Книга не найдена.\n"; return; }
    if (library[idx].available) { cout << "Эта книга и так на полке.\n"; return; }
    library[idx].available = true; library[idx].holder = "";
    cout << "Книга возвращена.\n";
}

void removeBook() {
    cout << "ISBN книги для удаления: "; string isbn; getline(cin, isbn);
    int idx = findIndexByIsbn(isbn);
    if (idx == -1) { cout << "Книга не найдена.\n"; return; }
    library.erase(library.begin() + idx);
    cout << "Книга удалена.\n";
}

void findBook() {
    cout << "1 - по названию\n2 - по автору\n3 - по ISBN\n";
    cout << "Ваш выбор: ";
    int choice;
    cin >> choice;
    cin.ignore((numeric_limits<streamsize>::max)(), '\n'); // ТУТ СКОБКИ
    cout << "Введите запрос: ";
    string query;
    getline(cin, query);

    bool found = false;
    for (size_t i = 0; i < library.size(); ++i) {
        bool match = false;
        if (choice == 1)      match = library[i].title.find(query) != string::npos;
        else if (choice == 2) match = library[i].author.find(query) != string::npos;
        else if (choice == 3) match = library[i].isbn == query;
        if (match) {
            cout << " #" << i + 1 << ": " << library[i].title
                << " — " << library[i].author << "\n";
            found = true;
        }
    }
    if (!found) cout << "Ничего не найдено.\n";
}

void addBook() {
    Book b;
    cout << "Название: "; getline(cin, b.title);
    cout << "Автор: ";    getline(cin, b.author);
    cout << "Год: ";      cin >> b.year;
    cin.ignore((numeric_limits<streamsize>::max)(), '\n'); // ТУТ СКОБКИ
    cout << "ISBN: ";     getline(cin, b.isbn);
    if (findIndexByIsbn(b.isbn) != -1) {
        cout << "Ошибка: книга с таким ISBN уже есть.\n"; return;
    }
    b.available = true; b.holder = "";
    library.push_back(b);
    cout << "Книга добавлена.\n";
}

void showAllBooks() {
    if (library.empty()) { cout << "Библиотека пуста.\n"; return; }
    for (size_t i = 0; i < library.size(); ++i) {
        cout << "------------------------------\n";
        cout << " #" << i + 1 << "\n";
        cout << " Название: " << library[i].title << "\n";
        cout << " Автор:    " << library[i].author << "\n";
        cout << " Год:      " << library[i].year << "\n";
        cout << " ISBN:     " << library[i].isbn << "\n";
        cout << " Статус:   ";
        if (library[i].available) cout << "на полке\n";
        else cout << "выдана (" << library[i].holder << ")\n";
    }
    cout << "Всего книг: " << library.size() << "\n";
}

// ===== Файлы =====
void saveToFile() {
    ofstream fout(FILE_NAME);
    if (!fout.is_open()) { cout << "Не удалось открыть файл.\n"; return; }
    for (const Book& b : library) {
        fout << b.title << ';' << b.author << ';' << b.year << ';'
            << b.isbn << ';' << (b.available ? 1 : 0) << ';' << b.holder << '\n';
    }
    fout.close();
}

void loadFromFile() {
    ifstream fin(FILE_NAME);
    if (!fin.is_open()) {
        cout << "Файл " << FILE_NAME << " не найден. Пустая библиотека.\n";
        return;
    }
    library.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        vector<string> p = splitBySemicolon(line);
        if (p.size() < 6) continue;
        Book b;
        b.title = p[0]; b.author = p[1]; b.year = stoi(p[2]);
        b.isbn = p[3]; b.available = (p[4] == "1"); b.holder = p[5];
        library.push_back(b);
    }
    fin.close();
}

// ===== Меню и main =====
void printMenu() {
    cout << "\n===== БИБЛИОТЕКА =====\n";
    cout << "1. Добавить книгу\n2. Показать все книги\n";
    cout << "3. Найти книгу\n4. Выдать книгу\n5. Вернуть книгу\n";
    cout << "6. Удалить книгу\n0. Выход\nВаш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    loadFromFile();
    int choice;
    do {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n'); // ТУТ СКОБКИ
            cout << "Ошибка ввода.\n";
            continue;
        }
        cin.ignore((numeric_limits<streamsize>::max)(), '\n'); // ТУТ СКОБКИ
        switch (choice) {
        case 1: addBook();      break;
        case 2: showAllBooks(); break;
        case 3: findBook();     break;
        case 4: issueBook();    break;
        case 5: returnBook();   break;
        case 6: removeBook();   break;
        case 0: saveToFile(); cout << "До свидания!\n"; break;
        default: cout << "Нет такого пункта.\n";
        }
    } while (choice != 0);
    return 0;
}
