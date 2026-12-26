/*
 * Name       : Muhammad Usman Zafar
 * Reg No     : L1F25BSCS0217
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

const int SEATS = 20;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int  countFree(const int* row, int n);

bool validBlock(int start, int count);

int main() {
    int row[SEATS];
    loadSeats(row, SEATS);

    int choice;
    do {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice))
            break;

        if (choice == 1) {
            cout << "Seats: ";
            for (int i = 0; i < SEATS; i++) {
                if (row[i] == 1) cout << 'X';
                else cout << '.';
            }
            cout << endl;
        }
        else if (choice == 2 || choice == 3) {
            int start, count;
            cout << "Enter first seat and how many: ";
            if (!(cin >> start >> count))
                break;

            if (!validBlock(start, count)) {
                cout << "Invalid seats!" << endl;
            }
            else if (choice == 2) {
                if (!allSame(row + start - 1, count, 0)) {
                    cout << "Seats not available!" << endl;
                } else {
                    markSeats(row + start - 1, count, 1);
                    saveSeats(row, SEATS);
                    cout << "Booked seats " << start << " to " << start + count - 1 << "." << endl;
                }
            }
            else {
                if (!allSame(row + start - 1, count, 1)) {
                    cout << "Those seats are not all booked!" << endl;
                } else {
                    markSeats(row + start - 1, count, 0);
                    saveSeats(row, SEATS);
                    cout << "Cancelled seats " << start << " to " << start + count - 1 << "." << endl;
                }
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, SEATS) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}

bool validBlock(int start, int count) {
    if (count < 1 || start < 1 || start + count - 1 > SEATS)
        return false;
    return true;
}

void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++)
        row[i] = 0;

    ifstream inFile("seats.txt");
    if (!inFile)
        return;

    for (int i = 0; i < n; i++) {
        int v;
        if (inFile >> v)
            row[i] = (v == 1) ? 1 : 0;
    }
    inFile.close();
}

void saveSeats(const int* row, int n) {
    ofstream outFile("seats.txt");
    for (const int* p = row; p < row + n; p++)
        outFile << *p << " ";
    outFile << endl;
    outFile.close();
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value)
            return false;
    }
    return true;
}

void markSeats(int* first, int count, int value) {
    for (int* p = first; p < first + count; p++)
        *p = value;
}

int countFree(const int* row, int n) {
    int free = 0;
    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0)
            free++;
    }
    return free;
}
