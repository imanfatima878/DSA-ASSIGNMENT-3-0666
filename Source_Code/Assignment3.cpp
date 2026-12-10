
// DSA ASSIGNMENT 3 - Ride-Hailing Dispatch System (U = 6)
// Student : Iman Fatima        Roll No : 0666
// RR = 66, T = 6, U = 6

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// Personalized parameters
const string STUDENT_NAME = "Iman Fatima";
const string ROLL_NO = "0666";
const int RR = 66;
const int T_DIGIT = RR / 10;               // 6
const int U_DIGIT = RR % 10;               // 6
const int N = 8 + (RR % 5);                // 9 records

//  Helpers
string twoDigit(int x) { return (x < 10 ? "0" : "") + to_string(x); }
string makeId(int k) { return to_string(RR) + twoDigit(k); }
int priorityOf(int k) { return ((k * (U_DIGIT + 2) + T_DIGIT) % 3) + 1; }
string priorityLabel(int p) {
    if (p == 1) return "Highest";
    if (p == 2) return "Medium";
    return "Normal";
}

// banner
void banner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%I:%M:%S %p", lt);
    cout << "========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NO << "\n";
    cout << "Date         : " << d << "\n";
    cout << "Time         : " << t << "\n";
    cout << "========================================================\n";
}

// record
struct Record {
    string id;
    string name;
    string pickup;
    string drop;
    int priority;
};

void printRecord(const Record& r) {
    cout << "[" << r.id << " | " << r.name << " | " << r.pickup << " -> " << r.drop
         << " | P" << r.priority << " (" << priorityLabel(r.priority) << ")]";
}

const string NAMES[9] = {"Iman Fatima", "Ayesha Khan", "Bilal Ahmed", "Sara Malik", "Usman Tariq",
                         "Hina Raza", "Ali Hassan", "Zainab Noor", "Hamza Sheikh"};
const string PICKUPS[9] = {"Haripur Bus Stand", "Sarai Saleh", "Khalabat Township", "Haripur University",
                           "Hattar Industrial Estate", "Ghazi Road", "Haripur City Hospital",
                           "Khanpur Market", "Railway Road"};
const string DROPS[9] = {"Haripur University", "Haripur Bus Stand", "Hattar Industrial Estate",
                         "Khanpur Market", "Sarai Saleh", "Haripur City Hospital",
                         "Railway Road", "Ghazi Road", "Khalabat Township"};

Record makeRecord(int k) {  // k = 1..N
    Record r;
    r.id = makeId(k);
    r.name = NAMES[k - 1];
    r.pickup = PICKUPS[k - 1];
    r.drop = DROPS[k - 1];
    r.priority = priorityOf(k);
    return r;
}

Record makeVip() {
    Record r;
    r.id = to_string(RR) + "99";
    r.name = "Dr. Saad Mehmood (VIP)";
    r.pickup = "Haripur Airport Road";
    r.drop = "Islamabad Airport";
    r.priority = 1;
    return r;
}


// PART 1 : Queue using singly linked list

struct QNode {
    Record data;
    QNode* next;
};

class LinkedQueue {
    QNode* frontP;
    QNode* rearP;
    int count;
public:
    LinkedQueue() : frontP(0), rearP(0), count(0) {}
    ~LinkedQueue() {
        while (frontP) { QNode* t = frontP; frontP = frontP->next; delete t; }
    }
    bool isEmpty() const { return frontP == 0; }
    int size() const { return count; }

    void enqueue(const Record& r) {
        QNode* n = new QNode;
        n->data = r;
        n->next = 0;
        if (rearP) rearP->next = n; else frontP = n;
        rearP = n;
        count++;
    }
    bool dequeue(Record& out) {
        if (isEmpty()) return false;
        QNode* t = frontP;
        out = t->data;
        frontP = frontP->next;
        if (!frontP) rearP = 0;
        delete t;
        count--;
        return true;
    }
    bool front(Record& out) const {
        if (isEmpty()) return false;
        out = frontP->data;
        return true;
    }
    bool rear(Record& out) const {
        if (isEmpty()) return false;
        out = rearP->data;
        return true;
    }
    void display() const {
        if (isEmpty()) { cout << "  Queue is EMPTY\n"; return; }
        cout << "  FRONT -> ";
        for (QNode* c = frontP; c; c = c->next) {
            cout << "\n     "; printRecord(c->data);
        }
        cout << "\n  <- REAR   (size = " << count << ")\n";
    }
};

void showFrontRearSize(const LinkedQueue& q) {
    Record r;
    if (q.front(r)) { cout << "  Front : "; printRecord(r); cout << "\n"; }
    else cout << "  Front : (none, queue empty)\n";
    if (q.rear(r)) { cout << "  Rear  : "; printRecord(r); cout << "\n"; }
    else cout << "  Rear  : (none, queue empty)\n";
    cout << "  Size  : " << q.size() << "\n";
}

void part1() {
    cout << "\n===== PART 1: QUEUE USING LINKED LIST (FIFO) =====\n";
    LinkedQueue q;
    cout << "\n-- Enqueue all " << N << " records in original order --\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        q.enqueue(r);
        cout << "  enqueue(" << r.id << ")\n";
    }
    cout << "\n-- Complete queue --\n";
    q.display();

    cout << "\n-- Dequeue first three records --\n";
    for (int i = 1; i <= 3; i++) {
        Record out;
        q.dequeue(out);
        cout << "\nDequeue #" << i << " removed: "; printRecord(out); cout << "\n";
        showFrontRearSize(q);
    }

    cout << "\n-- Queue after three dequeues --\n";
    q.display();

    cout << "\n-- Emptying the queue --\n";
    while (!q.isEmpty()) {
        Record out;
        q.dequeue(out);
        cout << "  served: "; printRecord(out); cout << "\n";
    }
    cout << "isEmpty() = " << (q.isEmpty() ? "true" : "false") << "\n";
    cout << "\n-- Dequeue attempted on EMPTY queue --\n";
    Record out;
    if (!q.dequeue(out)) cout << "  UNDERFLOW: queue is empty, nothing to dequeue.\n";
    showFrontRearSize(q);
}


// PART 2 : Priority queue using sorted singly linked list
struct PNode {
    Record data;
    PNode* next;
};

class PriorityQueueList {
    PNode* head;
    int count;
public:
    PriorityQueueList() : head(0), count(0) {}
    ~PriorityQueueList() {
        while (head) { PNode* t = head; head = head->next; delete t; }
    }
    bool isEmpty() const { return head == 0; }

    // Stable insert: new node goes AFTER every node whose priority <= its own,
    // so equal-priority records keep their arrival order (FIFO).
    void insert(const Record& r) {
        PNode* n = new PNode;
        n->data = r;
        n->next = 0;
        if (!head || r.priority < head->data.priority) {
            n->next = head;
            head = n;
        } else {
            PNode* cur = head;
            while (cur->next && cur->next->data.priority <= r.priority)
                cur = cur->next;
            n->next = cur->next;
            cur->next = n;
        }
        count++;
    }
    bool removeFront(Record& out) {
        if (!head) return false;
        PNode* t = head;
        out = t->data;
        head = head->next;
        delete t;
        count--;
        return true;
    }
    void display() const {
        if (!head) { cout << "  (empty)\n"; return; }
        cout << "  HEAD -> ";
        for (PNode* c = head; c; c = c->next)
            cout << "[" << c->data.id << ", P" << c->data.priority << "] -> ";
        cout << "NULL\n";
    }
};

void part2() {
    cout << "\n===== PART 2: PRIORITY QUEUE (SORTED LINKED LIST) =====\n";
    PriorityQueueList pq;
    cout << "\n-- Inserting records one by one --\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        pq.insert(r);
        cout << "\nInserted " << r.id << " (" << r.name << ") with priority " << r.priority << "\n";
        pq.display();
    }
    cout << "\n-- Serving all records one at a time --\n";
    int order = 1;
    while (!pq.isEmpty()) {
        Record out;
        pq.removeFront(out);
        cout << "  Served #" << order++ << ": "; printRecord(out); cout << "\n";
    }
    cout << "\nPriority queue is now empty.\n";
    cout << "Note: equal priorities are served in arrival order because a new node is\n"
            "placed after all existing nodes with priority <= its own.\n";
}


// PART 3 : Deque using doubly linked list

struct DNode {
    Record data;
    DNode* prev;
    DNode* next;
};

class Deque {
    DNode* head;
    DNode* tail;
    int count;
public:
    Deque() : head(0), tail(0), count(0) {}
    ~Deque() {
        while (head) { DNode* t = head; head = head->next; delete t; }
    }
    bool isEmpty() const { return head == 0; }

    void insertFront(const Record& r) {
        DNode* n = new DNode;
        n->data = r; n->prev = 0; n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n;
        count++;
    }
    void insertRear(const Record& r) {
        DNode* n = new DNode;
        n->data = r; n->next = 0; n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
        count++;
    }
    bool deleteFront(Record& out) {
        if (!head) return false;
        DNode* t = head;
        out = t->data;
        head = head->next;
        if (head) head->prev = 0; else tail = 0;
        delete t;
        count--;
        return true;
    }
    bool deleteRear(Record& out) {
        if (!tail) return false;
        DNode* t = tail;
        out = t->data;
        tail = tail->prev;
        if (tail) tail->next = 0; else head = 0;
        delete t;
        count--;
        return true;
    }
    void display() const {
        if (!head) { cout << "  (deque empty)\n"; return; }
        cout << "  FRONT <-> ";
        for (DNode* c = head; c; c = c->next) {
            cout << c->data.id;
            if (c->next) cout << " <-> ";
        }
        cout << " <-> REAR   (size = " << count << ")\n";
    }
};

void part3() {
    cout << "\n===== PART 3: DEQUE (DOUBLY LINKED LIST) =====\n";
    Deque d;
    cout << "\n-- Insert all " << N << " original records at REAR --\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        d.insertRear(r);
        cout << "insertRear(" << r.id << ")\n";
        d.display();
    }
    Record vip = makeVip();
    cout << "\n-- Insert VIP record at FRONT --\n";
    d.insertFront(vip);
    cout << "insertFront(" << vip.id << ")  "; printRecord(vip); cout << "\n";
    d.display();

    cout << "\n-- Delete most recently arrived original record from REAR --\n";
    Record out;
    d.deleteRear(out);
    cout << "deleteRear() removed: "; printRecord(out); cout << "\n";
    d.display();

    cout << "\n-- Extra demo: deletion from FRONT and insertion at REAR --\n";
    d.deleteFront(out);
    cout << "deleteFront() removed: "; printRecord(out); cout << "\n";
    d.display();
    d.insertRear(out);
    cout << "insertRear(" << out.id << ") (same record added back at rear)\n";
    d.display();
    d.deleteRear(out);
    cout << "deleteRear() removed: " << out.id << "\n";
    d.display();
}


int linearSearch(const Record a[], int n, const string& key, int& comps) {
    comps = 0;
    for (int i = 0; i < n; i++) {
        comps++;
        if (a[i].id == key) return i;
    }
    return -1;
}

void insertionSortById(Record a[], int n) {
    for (int i = 1; i < n; i++) {
        Record key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > key.id) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int binarySearch(const Record a[], int n, const string& key, int& comps) {
    int low = 0, high = n - 1, iter = 0;
    comps = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        iter++;
        comps++;
        cout << "  Iteration " << iter << ": low=" << low << ", mid=" << mid << ", high=" << high
             << "  -> compare " << key << " with " << a[mid].id;
        if (a[mid].id == key) { cout << "  : FOUND\n"; return mid; }
        else if (a[mid].id < key) { cout << "  : key is larger, go RIGHT\n"; low = mid + 1; }
        else { cout << "  : key is smaller, go LEFT\n"; high = mid - 1; }
    }
    cout << "  low (" << low << ") > high (" << high << ") -> search ends\n";
    return -1;
}

void loadArray(Record a[]) {
    for (int k = 1; k <= N; k++) a[k - 1] = makeRecord(k);
}

string existingSearchId() { return to_string(RR) + twoDigit((RR % N) + 1); }
string missingSearchId() { return to_string(RR) + "00"; }

void doLinear(const Record a[], const string& key) {
    int comps;
    int pos = linearSearch(a, N, key, comps);
    cout << "Linear search for " << key << ": ";
    if (pos >= 0) { cout << "FOUND at index " << pos << " -> "; printRecord(a[pos]); cout << "\n"; }
    else cout << "NOT FOUND\n";
    cout << "  Comparisons performed: " << comps << "\n";
}

void doBinary(const Record a[], const string& key) {
    int comps;
    cout << "Binary search for " << key << ":\n";
    int pos = binarySearch(a, N, key, comps);
    if (pos >= 0) { cout << "Result: FOUND at index " << pos << " -> "; printRecord(a[pos]); cout << "\n"; }
    else cout << "Result: NOT FOUND\n";
    cout << "  Comparisons performed: " << comps << "\n";
}

void part4() {
    cout << "\n===== PART 4: SEARCHING =====\n";
    Record arr[12];
    loadArray(arr);
    string ex = existingSearchId(), mi = missingSearchId();
    cout << "Existing SearchID = " << ex << " (66 followed by (66 mod " << N << ") + 1)\n";
    cout << "MissingID         = " << mi << "\n";

    cout << "\n--- A. LINEAR SEARCH (unsorted array) ---\n";
    cout << "Array order: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n";
    doLinear(arr, ex);
    doLinear(arr, mi);

    cout << "\n--- B. BINARY SEARCH (sorted array) ---\n";
    insertionSortById(arr, N);
    cout << "Sorted array (ascending ID): ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n(One comparison is counted per iteration: equal / smaller / larger.)\n\n";
    doBinary(arr, ex);
    cout << "\n";
    doBinary(arr, mi);
}

void part4Custom() {
    cout << "\nEnter a record ID to search: ";
    string key;
    cin >> key;
    Record arr[12];
    loadArray(arr);
    cout << "\n--- Linear search ---\n";
    doLinear(arr, key);
    insertionSortById(arr, N);
    cout << "\n--- Binary search (sorted) ---\n";
    doBinary(arr, key);
}


// MAIN MENU

int main() {
    banner();
    cout << "System: Ride-Hailing Dispatch System  |  RR=" << RR << ", T=" << T_DIGIT
         << ", U=" << U_DIGIT << ", N=" << N << "\n";

    int choice;
    do {
        cout << "\n-------------------- MAIN MENU --------------------\n";
        cout << " 1. Part 1 - Queue (linked list)\n";
        cout << " 2. Part 2 - Priority Queue (sorted linked list)\n";
        cout << " 3. Part 3 - Deque (doubly linked list)\n";
        cout << " 4. Part 4 - Linear & Binary Search (default targets)\n";
        cout << " 5. Part 4 - Search a custom record ID\n";
        cout << " 6. Run ALL parts\n";
        cout << " 0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
            case 1: part1(); break;
            case 2: part2(); break;
            case 3: part3(); break;
            case 4: part4(); break;
            case 5: part4Custom(); break;
            case 6: part1(); part2(); part3(); part4(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 0);
    return 0;
}
