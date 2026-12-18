#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Book {
    string title;
    string author;
    string publisher;
    string genre;
    int year;
    double price;
};

void ShowBook(const Book& b, int index) {
    cout << index + 1 << ". \"" << b.title << "\" | "
        << b.author << " | "
        << b.publisher << " | "
        << b.genre << " | "
        << b.year << " | "
        << b.price << " грн\n";
}

void Show(const Book books[], int size) {
    cout << "\n--- Список усіх книг ---\n";
    for (int i = 0; i < size; i++) {
        ShowBook(books[i], i);
    }
    cout << "\n";
}

void ChangeData(Book books[], int size) {
    int num;
    cout << "Введіть номер книги для редагування (1-" << size << "): ";
    cin >> num;
    if (num < 1 || num > size) {
        cout << "Некоректний номер.\n\n";
        return;
    }

    int idx = num - 1;
    cin.ignore();
    cout << "Нова назва: ";
    getline(cin, books[idx].title);
    cout << "Новий автор: ";
    getline(cin, books[idx].author);
    cout << "Нове видавництво: ";
    getline(cin, books[idx].publisher);
    cout << "Новий жанр: ";
    getline(cin, books[idx].genre);
    cout << "Новий рік видання: ";
    cin >> books[idx].year;
    cout << "Нова ціна: ";
    cin >> books[idx].price;
    cout << "Дані оновлено.\n\n";
}

void SearchByAuthor(const Book books[], int size) {
    string query;
    cin.ignore();
    cout << "Введіть автора: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < size; i++) {
        if (books[i].author == query) {
            ShowBook(books[i], i);
            found = true;
        }
    }
    if (!found) cout << "Книг цього автора не знайдено.\n";
    cout << "\n";
}

void SearchByTitle(const Book books[], int size) {
    string query;
    cin.ignore();
    cout << "Введіть назву книги: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < size; i++) {
        if (books[i].title == query) {
            ShowBook(books[i], i);
            found = true;
        }
    }
    if (!found) cout << "Книгу з такою назвою не знайдено.\n";
    cout << "\n";
}

void SearchByPublisher(const Book books[], int size) {
    string query;
    cin.ignore();
    cout << "Введіть видавництво: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < size; i++) {
        if (books[i].publisher == query) {
            ShowBook(books[i], i);
            found = true;
        }
    }
    if (!found) cout << "Книг цього видавництва не знайдено.\n";
    cout << "\n";
}

void SearchByGenre(const Book books[], int size) {
    string query;
    cin.ignore();
    cout << "Введіть жанр: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < size; i++) {
        if (books[i].genre == query) {
            ShowBook(books[i], i);
            found = true;
        }
    }
    if (!found) cout << "Книг цього жанру не знайдено.\n";
    cout << "\n";
}

bool SaveToFile(const Book books[], int size, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Помилка: не вдалося відкрити файл для запису.\n\n";
        return false;
    }

    out << size << "\n";
    for (int i = 0; i < size; i++) {
        out << books[i].title << "\n";
        out << books[i].author << "\n";
        out << books[i].publisher << "\n";
        out << books[i].genre << "\n";
        out << books[i].year << "\n";
        out << books[i].price << "\n";
    }

    out.close();
    cout << "Колекцію збережено у файл " << filename << "\n\n";
    return true;
}

bool LoadFromFile(Book books[], int size, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Помилка: файл " << filename << " не знайдено.\n\n";
        return false;
    }

    int count;
    if (!(in >> count) || count < 0 || count > size) {
        cout << "Помилка: некоректний формат файлу.\n\n";
        return false;
    }
    in.ignore();

    Book* temp = new Book[count];
    for (int i = 0; i < count; i++) {
        getline(in, temp[i].title);
        getline(in, temp[i].author);
        getline(in, temp[i].publisher);
        getline(in, temp[i].genre);
        in >> temp[i].year;
        in >> temp[i].price;
        in.ignore();
        if (!in) {
            cout << "Помилка: файл пошкоджено.\n\n";
            delete[] temp;
            return false;
        }
    }

    for (int i = 0; i < count; i++) {
        books[i] = temp[i];
    }

    delete[] temp;
    in.close();
    cout << "Завантажено книг: " << count << "\n\n";
    return true;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    const int SIZE = 10;
    Book library[SIZE] = {
        { "Кобзар", "Тарас Шевченко", "А-БА-БА-ГА-ЛА-МА-ГА", "Поезія", 1840, 350 },
        { "Тіні забутих предків", "Михайло Коцюбинський", "Книголав", "Повість", 1911, 220 },
        { "1984", "Джордж Орвелл", "Видавництво Жупанського", "Антиутопія", 1949, 310 },
        { "Дюна", "Френк Герберт", "КСД", "Фантастика", 1965, 580 },
        { "Відьмак: Останнє бажання", "Анджей Сапковський", "КСД", "Фентезі", 1993, 390 },
        { "Захар Беркут", "Іван Франко", "Фоліо", "Історичний роман", 1883, 210 },
        { "Майстер і Маргарита", "Михайло Булгаков", "А-БА-БА-ГА-ЛА-МА-ГА", "Роман", 1967, 340 },
        { "Гобіт", "Дж. Р. Р. Толкін", "Астролябія", "Фентезі", 1937, 420 },
        { "Квіти для Елджернона", "Деніел Кіз", "КСД", "Фантастика", 1966, 290 },
        { "Місто", "Валер'ян Підмогильний", "Основи", "Роман", 1928, 260 }
    };

    int choice;
    do {
        cout << "1. Друк усіх книг\n";
        cout << "2. Редагувати книгу\n";
        cout << "3. Пошук за автором\n";
        cout << "4. Пошук за назвою\n";
        cout << "5. Пошук за видавництвом\n";
        cout << "6. Пошук за жанром\n";
        cout << "7. Зберегти колекцію у файл\n";
        cout << "8. Завантажити колекцію з файлу\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: Show(library, SIZE); break;
        case 2: ChangeData(library, SIZE); break;
        case 3: SearchByAuthor(library, SIZE); break;
        case 4: SearchByTitle(library, SIZE); break;
        case 5: SearchByPublisher(library, SIZE); break;
        case 6: SearchByGenre(library, SIZE); break;
        case 7: SaveToFile(library, SIZE, "books.txt"); break;
        case 8: LoadFromFile(library, SIZE, "books.txt"); break;
        case 0: break;
        default: cout << "Невірний вибір.\n\n";
        }
    } while (choice != 0);

    return 0;
}