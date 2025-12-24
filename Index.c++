#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
using namespace std;

struct Book {
    string title;
    string author;
    string category;
};

unordered_map<string, string> keywordCategory = {
    {"c++", "Programming"},
    {"java", "Programming"},
    {"python", "Programming"},
    {"algorithm", "Computer Science"},
    {"data", "Computer Science"},
    {"ai", "Artificial Intelligence"},
    {"machine", "Artificial Intelligence"},
    {"history", "History"},
    {"war", "History"},
    {"science", "Science"},
    {"physics", "Science"},
    {"chemistry", "Science"}
};

vector<Book> books;

// Convert string to lowercase
string toLower(string s) {
    for (char &c : s)
        c = tolower(c);
    return s;
}

// Auto categorize book
string autoCategorize(string title) {
    title = toLower(title);
    for (auto &pair : keywordCategory) {
        if (title.find(pair.first) != string::npos) {
            return pair.second;
        }
    }
    return "General";
}

// Save to file
void saveToFile() {
    ofstream file("books.txt");
    for (auto &b : books) {
        file << b.title << "|" << b.author << "|" << b.category << endl;
    }
    file.close();
}

// Load from file
void loadFromFile() {
    ifstream file("books.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        Book b;
        int p1 = line.find('|');
        int p2 = line.rfind('|');

        b.title = line.substr(0, p1);
        b.author = line.substr(p1 + 1, p2 - p1 - 1);
        b.category = line.substr(p2 + 1);

        books.push_back(b);
    }
    file.close();
}

// Add book
void addBook() {
    Book b;
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, b.title);
    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.category = autoCategorize(b.title);
    books.push_back(b);

    cout << "Book added under category: " << b.category << endl;
}

// Display all books
void displayBooks() {
    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }

    for (auto &b : books) {
        cout << "\nTitle: " << b.title
             << "\nAuthor: " << b.author
             << "\nCategory: " << b.category << endl;
    }
}

// Display by category
void displayByCategory() {
    string cat;
    cin.ignore();
    cout << "Enter category name: ";
    getline(cin, cat);

    bool found = false;
    for (auto &b : books) {
        if (b.category == cat) {
            cout << "\nTitle: " << b.title
                 << "\nAuthor: " << b.author << endl;
            found = true;
        }
    }
    if (!found)
        cout << "No books found in this category.\n";
}

int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n📚 Bookstore Auto-Categorizer 📚\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. View Books by Category\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: displayByCategory(); break;
            case 4:
                saveToFile();
                cout << "Data saved. Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
