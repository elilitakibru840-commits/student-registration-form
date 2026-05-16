#include <iostream>
#include <string>
using namespace std;

/* ================= SAFE INPUT ================= */

int getInt(const string& msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number. Try again: ";
    }
    cin.ignore();
    return x;
}

string getString(const string& msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

/* ================= STUDENT (DOUBLY LINKED LIST) ================= */

struct Student {
    int id;
    string name;
    string book;
    Student* prev;
    Student* next;
};

/* ---- Student Add ---- */
void addStudentFront(Student*& head, int id, string name, string book) {
    Student* n = new Student{id, name, book, nullptr, head};
    if (head) head->prev = n;
    head = n;
}

void addStudentEnd(Student*& head, int id, string name, string book) {
    Student* n = new Student{id, name, book, nullptr, nullptr};
    if (!head) {
        head = n;
        return;
    }
    Student* t = head;
    while (t->next) t = t->next;
    t->next = n;
    n->prev = t;
}

void addStudentMiddle(Student*& head, int id, string name, string book) {
    if (!head || !head->next) {
        addStudentEnd(head, id, name, book);
        return;
    }
    Student* slow = head;
    Student* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Student* n = new Student{id, name, book, slow, slow->next};
    if (slow->next) slow->next->prev = n;
    slow->next = n;
}

/* ---- Student Display ---- */
void displayStudents(Student* head) {
    system("clear");
    if (!head) {
        cout << "No students recorded.\n";
        return;
    }
    cout << "\n--- STUDENT LIST ---\n";
    while (head) {
        cout << "ID: " << head->id
             << " | Name: " << head->name
             << " | Borrowed: " << head->book << endl;
        head = head->next;
    }
}

void displayStudentById(Student* head, int id) {
    system("clear");
    while (head) {
        if (head->id == id) {
            cout << "\nID: " << head->id
                 << " | Name: " << head->name
                 << " | Borrowed: " << head->book << endl;
            return;
        }
        head = head->next;
    }
    cout << "Student not found!\n";
}

/* ---- Student Delete ---- */
void deleteStudentFront(Student*& head) {
    if (!head) return;
    Student* temp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    delete temp;
}

void deleteStudentEnd(Student*& head) {
    if (!head) return;
    if (!head->next) {
        delete head;
        head = nullptr;
        return;
    }
    Student* t = head;
    while (t->next) t = t->next;
    t->prev->next = nullptr;
    delete t;
}

void deleteStudentMiddle(Student*& head) {
    if (!head || !head->next) return;
    Student* slow = head;
    Student* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Student* temp = slow->next;
    if (!temp) return;
    slow->next = temp->next;
    if (temp->next) temp->next->prev = slow;
    delete temp;
}

void deleteStudentById(Student*& head, int id) {
    Student* t = head;
    while (t) {
        if (t->id == id) {
            if (t->prev) t->prev->next = t->next;
            else head = t->next;
            if (t->next) t->next->prev = t->prev;
            delete t;
            cout << "Student deleted successfully.\n";
            return;
        }
        t = t->next;
    }
    cout << "Student not found!\n";
}

/* ================= BOOK (CIRCULAR LINKED LIST) ================= */

struct Book {
    int id;
    string name;
    string author;
    string subject;
    Book* next;
};

/* ---- Book Add ---- */
void addBookEnd(Book*& head, int id, string name, string author, string subject) {
    Book* n = new Book{id, name, author, subject, nullptr};
    if (!head) {
        head = n;
        n->next = head;
        return;
    }
    Book* t = head;
    while (t->next != head) t = t->next;
    t->next = n;
    n->next = head;
}

void addBookFront(Book*& head, int id, string name, string author, string subject) {
    addBookEnd(head, id, name, author, subject);
    head = head->next;
}

void addBookMiddle(Book*& head, int id, string name, string author, string subject) {
    if (!head || head->next == head) {
        addBookEnd(head, id, name, author, subject);
        return;
    }
    Book* slow = head;
    Book* fast = head;
    while (fast->next != head && fast->next->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Book* n = new Book{id, name, author, subject, slow->next};
    slow->next = n;
}

/* ---- Book Display ---- */
void displayBooks(Book* head) {
    system("clear");
    if (!head) {
        cout << "No books available.\n";
        return;
    }
    cout << "\n--- BOOK LIST ---\n";
    Book* t = head;
    do {
        cout << "ID: " << t->id
             << " | Name: " << t->name
             << " | Author: " << t->author
             << " | Subject: " << t->subject << endl;
        t = t->next;
    } while (t != head);
}

/* ---- Book Delete ---- */
void deleteBookById(Book*& head, int id) {
    if (!head) return;
    Book* curr = head;
    Book* prev = nullptr;
    do {
        if (curr->id == id) {
            if (prev) prev->next = curr->next;
            else {
                Book* last = head;
                while (last->next != head) last = last->next;
                head = curr->next;
                last->next = head;
            }
            delete curr;
            cout << "Book deleted successfully.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != head);
    cout << "Book not found!\n";
}

/* ---- Helper: Display Books by Subject ---- */
void displayBooksBySubject(Book* head, const string& subject) {
    system("clear");
    if (!head) {
        cout << "No books available.\n";
        return;
    }
    cout << "\n--- BOOKS IN SUBJECT: " << subject << " ---\n";
    Book* t = head;
    bool found = false;
    do {
        if (t->subject == subject) {
            cout << "ID: " << t->id
                 << " | Name: " << t->name
                 << " | Author: " << t->author << endl;
            found = true;
        }
        t = t->next;
    } while (t != head);
    if (!found) cout << "No books in this subject.\n";
}

/* ---- Get Book Name by ID ---- */
string getBookNameById(Book* head, int id) {
    if (!head) return "";
    Book* t = head;
    do {
        if (t->id == id) return t->name;
        t = t->next;
    } while (t != head);
    return "";
}

/* ================= MENUS ================= */

void studentMenu(Student*& students, Book* books) {
    int ch;
    do {
        system("clear");
        cout << "\n--- STUDENT MENU ---\n";
        cout << "1. Add Front\n2. Add Middle\n3. Add End\n";
        cout << "4. Display All\n5. Display by ID\n";
        cout << "6. Delete Front\n7. Delete Middle\n8. Delete End\n9. Delete by ID\n";
        cout << "0. Back\nChoice: ";
        cin >> ch;
        cin.ignore();

        if (ch >= 1 && ch <= 3) {
            int id = getInt("ID: ");
            string name = getString("Name: ");

            // Select Subject
            system("clear");
            cout << "\n--- AVAILABLE SUBJECTS ---\n";
            string subjects[50];
            int count = 0;
            Book* t = books;
            if (t) {
                do {
                    bool exists = false;
                    for (int i = 0; i < count; i++)
                        if (subjects[i] == t->subject) exists = true;
                    if (!exists) subjects[count++] = t->subject;
                    t = t->next;
                } while (t != books);
            }

            for (int i = 0; i < count; i++)
                cout << i + 1 << ". " << subjects[i] << endl;

            int subChoice = getInt("Select Subject (number): ");
            string chosenSubject = (subChoice >= 1 && subChoice <= count) ? subjects[subChoice - 1] : "";

            displayBooksBySubject(books, chosenSubject);
            int bookId = getInt("Enter Book ID to Borrow: ");
            string bookName = getBookNameById(books, bookId);
            if (bookName == "") bookName = "None";

            if (ch == 1) addStudentFront(students, id, name, bookName);
            if (ch == 2) addStudentMiddle(students, id, name, bookName);
            if (ch == 3) addStudentEnd(students, id, name, bookName);
            cout << "Student added successfully!\n";
            cin.get();
        }
        else if (ch == 4) {
            displayStudents(students);
            cin.get();
        }
        else if (ch == 5) {
            displayStudentById(students, getInt("Enter ID: "));
            cin.get();
        }
        else if (ch == 6) deleteStudentFront(students);
        else if (ch == 7) deleteStudentMiddle(students);
        else if (ch == 8) deleteStudentEnd(students);
        else if (ch == 9) deleteStudentById(students, getInt("Enter ID: "));
    } while (ch != 0);
}

void bookMenu(Book*& books) {
    int ch;
    do {
        system("clear");
        cout << "\n--- BOOK MENU ---\n";
        cout << "1. Add Front\n2. Add Middle\n3. Add End\n";
        cout << "4. Display All\n5. Delete by ID\n";
        cout << "0. Back\nChoice: ";
        cin >> ch;
        cin.ignore();

        if (ch >= 1 && ch <= 3) {
            int id = getInt("ID: ");
            string name = getString("Book Name: ");
            string author = getString("Author: ");
            string subject = getString("Subject/Shelf: ");
            if (ch == 1) addBookFront(books, id, name, author, subject);
            if (ch == 2) addBookMiddle(books, id, name, author, subject);
            if (ch == 3) addBookEnd(books, id, name, author, subject);
            cout << "Book added successfully!\n";
            cin.get();
        }
        else if (ch == 4) {
            displayBooks(books);
            cin.get();
        }
        else if (ch == 5) deleteBookById(books, getInt("Enter ID: "));
    } while (ch != 0);
}

/* ================= MAIN ================= */

int main() {
    Student* students = nullptr;
    Book* books = nullptr;

    // ====== Add some predefined books ======
    addBookEnd(books, 101, "Advanced Engineering Mathematics", "Erwin Kreyszig", "Mathematics");
    addBookEnd(books, 102, "Mathematical Methods in the Physical Sciences", "Mary Boas", "Mathematics");
    addBookEnd(books, 103, "Engineering Mechanics", "R.C. Hibbeler", "Engineering Core");
    addBookEnd(books, 104, "Thermodynamics: An Engineering Approach", "Cengel & Boles", "Engineering Core");
    addBookEnd(books, 105, "Fluid Mechanics", "Fox & McDonald", "Engineering Core");
    addBookEnd(books, 106, "Heat and Mass Transfer", "Incropera & DeWitt", "Engineering Core");
    addBookEnd(books, 107, "Strength of Materials", "Beer & Johnston", "Mechanical");
    addBookEnd(books, 108, "Control Systems Engineering", "Ogata", "Electrical");
    addBookEnd(books, 109, "Signals and Systems", "Oppenheim & Willsky", "Electrical");
    addBookEnd(books, 110, "Data Structures and Algorithms in C++", "Mark Allen Weiss", "Computer Science");
    addBookEnd(books, 111, "Operating Systems Concepts", "Silberschatz", "Computer Science");
    addBookEnd(books, 112, "Computer Networks", "Tanenbaum", "Computer Science");
    addBookEnd(books, 113, "Database Systems", "Korth", "Computer Science");
    addBookEnd(books, 114, "Software Engineering", "Ian Sommerville", "Computer Science");
    addBookEnd(books, 115, "Digital Design", "Morris Mano", "Electrical");

    int ch;
    do {
        system("clear");
        cout << "\n--- ASTU BOOK STORE SYSTEM ---\n";
        cout << "1. Student Menu\n2. Book Menu\n0. Exit\nChoice: ";
        cin >> ch;
        cin.ignore();

        if (ch == 1) studentMenu(students, books);
        else if (ch == 2) bookMenu(books);

    } while (ch != 0);

    cout << "System Closed Successfully.\n";
    return 0;
}
