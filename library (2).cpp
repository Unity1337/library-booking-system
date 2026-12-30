// Library Booking System
// Console program for booking and returning library items.
// Course project - team of three.

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int ITEM_COUNT = 6;      // how many items the library has
const int BOOKING_COUNT = 10;  // how many bookings we can keep track of

// Base class for everything in the library
class LibraryItem {
protected:
    int id;
    string title;
    string author;
    int copies;
    int available;

public:
    LibraryItem(int id, string title, string author, int copies)
    {
        this->id = id;
        this->title = title;
        this->author = author;
        this->copies = copies;
        this->available = copies;
    }

    // virtual so the right destructor runs when we delete through a base pointer
    virtual ~LibraryItem() { }

    int getId() { return id; }
    string getTitle() { return title; }
    int getAvailable() { return available; }

    void takeCopy() { available = available - 1; }
    void giveCopyBack() { available = available + 1; }

    virtual string getType() { return "Item"; }
    virtual bool canBeBooked() { return true; }

    virtual void print()
    {
        cout << left << setw(4) << id
             << setw(30) << title
             << setw(12) << getType()
             << setw(16) << author
             << available << "/" << copies << endl;
    }
};

// A normal book that students can take home
class Book : public LibraryItem {
public:
    Book(int id, string title, string author, int copies)
        : LibraryItem(id, title, author, copies) { }

    string getType() { return "Book"; }
};

// Reference books stay in the library, so they can never be booked
class ReferenceBook : public LibraryItem {
public:
    ReferenceBook(int id, string title, string author, int copies)
        : LibraryItem(id, title, author, copies) { }

    string getType() { return "Reference"; }
    bool canBeBooked() { return false; }
};

// One booking is one student taking one item
struct Booking {
    int itemId;
    string student;
    bool active;
};

LibraryItem *items[ITEM_COUNT];
Booking bookings[BOOKING_COUNT];
int totalBookings = 0;

void setupItems()
{
    items[0] = new Book(1, "Clean Code", "Robert Martin", 2);
    items[1] = new Book(2, "The C++ Programming Language", "Stroustrup", 3);
    items[2] = new ReferenceBook(3, "Introduction to Algorithms", "Cormen", 1);
    items[3] = new Book(4, "Operating System Concepts", "Silberschatz", 2);
    items[4] = new Book(5, "Computer Networks", "Tanenbaum", 1);
    items[5] = new ReferenceBook(6, "Linear Algebra Done Right", "Axler", 2);
}

void printMenu()
{
    cout << "\n=== LIBRARY BOOKING SYSTEM ===\n";
    cout << "1. Show all items (sorted by title)\n";
    cout << "2. Search for an item\n";
    cout << "3. Book an item\n";
    cout << "4. Return an item\n";
    cout << "5. Show my bookings\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

// Bubble sort the pointers by title
void sortItems()
{
    int i, j;
    LibraryItem *temp;

    for (i = 0; i < ITEM_COUNT - 1; i++) {
        for (j = 0; j < ITEM_COUNT - 1 - i; j++) {
            if (items[j]->getTitle() > items[j + 1]->getTitle()) {
                temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void showItems()
{
    int i;

    cout << "\n" << left << setw(4) << "ID" << setw(30) << "Title"
         << setw(12) << "Type" << setw(16) << "Author" << "Available\n";
    cout << "--------------------------------------------------------------\n";
    for (i = 0; i < ITEM_COUNT; i++) {
        items[i]->print();
    }
}

int findItem(int id)
{
    int i;

    for (i = 0; i < ITEM_COUNT; i++) {
        if (items[i]->getId() == id) {
            return i;
        }
    }
    return -1;
}

// Substring search on the title
void searchItem()
{
    string word;
    int i, found = 0;

    cout << "Enter a word from the title: ";
    cin >> word;

    for (i = 0; i < ITEM_COUNT; i++) {
        if (items[i]->getTitle().find(word) != string::npos) {
            items[i]->print();
            found = 1;
        }
    }
    if (found == 0) {
        cout << "No item with that word in the title.\n";
    }
}

void bookItem()
{
    int id, index;
    string name;

    cout << "Enter the item ID: ";
    cin >> id;

    index = findItem(id);
    if (index == -1) {
        cout << "There is no item with ID " << id << ".\n";
        return;
    }
    // the reference book says no here
    if (items[index]->canBeBooked() == false) {
        cout << "That item is for reference only, it can't be booked.\n";
        return;
    }
    if (items[index]->getAvailable() == 0) {
        cout << "Sorry, all copies of that item are booked.\n";
        return;
    }

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    bookings[totalBookings].itemId = id;
    bookings[totalBookings].student = name;
    bookings[totalBookings].active = true;
    totalBookings++;

    items[index]->takeCopy();

    cout << "\nBooking confirmed.\n";
    cout << "Title : " << items[index]->getTitle() << "\n";
    cout << "Type  : " << items[index]->getType() << "\n";
    cout << "Name  : " << name << "\n";
    cout << "Please collect it from the desk within 3 days.\n";
}

void returnItem()
{
    int id, index, i;

    cout << "Enter the item ID: ";
    cin >> id;

    index = findItem(id);
    if (index == -1) {
        cout << "There is no item with ID " << id << ".\n";
        return;
    }

    for (i = 0; i < totalBookings; i++) {
        if (bookings[i].itemId == id && bookings[i].active == true) {
            bookings[i].active = false;
            items[index]->giveCopyBack();
            cout << "Returned: " << items[index]->getTitle() << "\n";
            return;
        }
    }
    cout << "There is no active booking for that item.\n";
}

void showBookings()
{
    int i, count = 0;

    cout << "\nActive bookings:\n";
    for (i = 0; i < totalBookings; i++) {
        if (bookings[i].active == true) {
            cout << left << setw(4) << bookings[i].itemId
                 << setw(30) << items[findItem(bookings[i].itemId)]->getTitle()
                 << bookings[i].student << "\n";
            count++;
        }
    }
    if (count == 0) {
        cout << "No active bookings.\n";
    }
}

int main()
{
    int choice;

    setupItems();
    sortItems();

    cout << "Welcome to the university library.\n";
    printMenu();

    do {
        cin >> choice;

        if (choice == 1) {
            showItems();
        } else if (choice == 2) {
            searchItem();
        } else if (choice == 3) {
            bookItem();
        } else if (choice == 4) {
            returnItem();
        } else if (choice == 5) {
            showBookings();
        } else if (choice == 0) {
            cout << "Goodbye.\n";
            return 0;
        } else {
            cout << "Wrong choice, try again.\n";
        }
        cout << "\nEnter your choice: ";
    } while (choice != 0);

    return 0;
}
