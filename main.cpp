#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;


struct Passenger {
    int id;
    string name;
    string seat;
    string status;
    Passenger* next;
};

Passenger* head = nullptr;

struct Queue {
    Passenger* front;
    Passenger* rear;
} q = {nullptr, nullptr};

struct Stack {
    Passenger* top;
} s = {nullptr};

string getTime() {
    time_t now = time(0);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

void logAction(const string& action) {
    ofstream logFile("data/boarding_log.txt", ios::app);
    logFile << "[" << getTime() << "] " << action << endl;
    logFile.close();
}

void saveToCSV() {
    ofstream file("data/boarding.csv");
    file << "ID,Name,Seat,Status\n";
    Passenger* temp = head;
    while (temp) {
        file << temp->id << "," << temp->name << "," << temp->seat << "," << temp->status << "\n";
        temp = temp->next;
    }
    file.close();
}

void addToList(Passenger* p) {
    if (!head) head = p;
    else {
        Passenger* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = p;
    }
}

Passenger* findPassenger(int id) {
    Passenger* temp = head;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return nullptr;
}

void enqueue(Passenger* p) {
    p->next = nullptr;
    if (q.rear == nullptr) q.front = q.rear = p;
    else {
        q.rear->next = p;
        q.rear = p;
    }
}

Passenger* dequeue() {
    if (q.front == nullptr) return nullptr;
    Passenger* temp = q.front;
    q.front = q.front->next;
    if (q.front == nullptr) q.rear = nullptr;
    return temp;
}

void push(Passenger* p) {
    p->next = s.top;
    s.top = p;
}

Passenger* pop() {
    if (!s.top) return nullptr;
    Passenger* temp = s.top;
    s.top = s.top->next;
    return temp;
}

void addPassenger() {
    Passenger* p = new Passenger();
    cout << "\nEnter Passenger ID: ";
    cin >> p->id;
    cin.ignore();
    cout << "Enter Passenger Name: ";
    getline(cin, p->name);
    cout << "Enter Seat Number: ";
    getline(cin, p->seat);
    p->status = "Waiting";
    p->next = nullptr;

    addToList(p);
    enqueue(new Passenger(*p));

    cout << "\n Passenger added successfully!\n";
    logAction("Added Passenger: " + p->name + " (" + to_string(p->id) + ")");
    saveToCSV();
}

void viewAllPassengers() {
    if (!head) {
        cout << "\nNo passengers available.\n";
        return;
    }
    cout << "\n------ Passenger List ------\n";
    Passenger* temp = head;
    while (temp) {
        cout << "ID: " << temp->id
             << " | Name: " << temp->name
             << " | Seat: " << temp->seat
             << " | Status: " << temp->status << endl;
        temp = temp->next;
    }
}

void boardNextPassenger() {
    Passenger* p = dequeue();
    if (!p) {
        cout << "\nNo passengers in queue.\n";
        return;
    }
    Passenger* real = findPassenger(p->id);
    if (real) real->status = "Boarded";
    push(p);
    cout << "\n🛫 Passenger " << p->name << " boarded successfully.\n";
    logAction("Boarded Passenger: " + p->name + " (" + to_string(p->id) + ")");
    saveToCSV();
}

void undoLastBoarding() {
    Passenger* p = pop();
    if (!p) {
        cout << "\nNo recently boarded passengers.\n";
        return;
    }
    Passenger* real = findPassenger(p->id);
    if (real) real->status = "Waiting";
    enqueue(new Passenger(*p));
    cout << "\n Undo successful for passenger: " << p->name << endl;
    logAction("Undo Boarding: " + p->name + " (" + to_string(p->id) + ")");
    saveToCSV();
}

void viewLogs() {
    ifstream logFile("data/boarding_log.txt");
    if (!logFile) {
        cout << "\nNo logs found.\n";
        return;
    }
    cout << "\n------ Activity Logs ------\n";
    string line;
    while (getline(logFile, line)) cout << line << endl;
    logFile.close();
}

int main() {
    system("mkdir data >nul 2>nul");
    int choice;
    do {
        cout << "\n========== Airline Boarding Simulation ==========\n";
        cout << "1. Add Passenger\n";
        cout << "2. View All Passengers\n";
        cout << "3. Board Next Passenger\n";
        cout << "4. Undo Last Boarding\n";
        cout << "5. View Logs\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addPassenger(); break;
            case 2: viewAllPassengers(); break;
            case 3: boardNextPassenger(); break;
            case 4: undoLastBoarding(); break;
            case 5: viewLogs(); break;
            case 6: cout << "\nThank you for using Airline Boarding Simulation!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 6);
    return 0;
}
