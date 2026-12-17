#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;
const string STUDENT_NAME = "Muhammad Aashan Noor";
const string ROLL_NUMBER  = "F24-0659";
const int RR = 59;              
const int T_DIGIT = RR / 10;    
const int U_DIGIT = RR % 10;    
const int N = 8 + (RR % 5);      
const int MAXN = 20;

string two(int x) { return string(x < 10 ? "0" : "") + to_string(x); }

struct Record {
    string id, patient, incident, location;
    int priority;
    int arrival;
};

Record rec[MAXN]; 
Record vipRec;     
int priorityOf(int k) { return ((k * (U_DIGIT + 2) + T_DIGIT) % 3) + 1; }

void initRecords() {
    string names[12] = {STUDENT_NAME, "Ahmed Raza", "Fatima Noor", "Usman Tariq",
                        "Ayesha Khan", "Bilal Hussain", "Sana Malik", "Hamza Iqbal",
                        "Zainab Shah", "Imran Yousaf", "Maryam Bibi", "Kashif Ali"};
    string inc[12] = {"Road Accident", "Cardiac Arrest", "Severe Burns", "Maternity Emergency",
                      "Fracture", "Stroke", "Breathing Difficulty", "Drowning",
                      "Poisoning", "Head Injury", "Chest Pain", "Fall from Height"};
    string loc[12] = {"Haripur City", "Hattar Road", "Sarai Saleh", "Khanpur",
                      "Ghazi Road", "Kot Najibullah", "Rehana", "Tarbela Road",
                      "Pharhala", "Bakka", "Sikandarpur", "Dingi"};
    for (int k = 1; k <= N; k++) {
        rec[k - 1].id = two(RR) + two(k);
        rec[k - 1].patient = names[k - 1];
        rec[k - 1].incident = inc[k - 1];
        rec[k - 1].location = loc[k - 1];
        rec[k - 1].priority = priorityOf(k);
        rec[k - 1].arrival = k;
    }
    vipRec.id = two(RR) + "99";
    vipRec.patient = "Dr. Nadeem Abbasi (VIP)";
    vipRec.incident = "Cardiac Emergency";
    vipRec.location = "Haripur Cantt";
    vipRec.priority = 1;
    vipRec.arrival = 0;
}

void printRec(const Record& r) {
    cout << "[" << r.id << "] " << left << setw(24) << r.patient << " | "
         << setw(21) << r.incident << " | " << setw(15) << r.location
         << " | Priority " << r.priority << right;
}

void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof d, "%d-%m-%Y", lt);
    strftime(t, sizeof t, "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 3\n"
         << "Student Name : " << STUDENT_NAME << "\n"
         << "Roll Number  : " << ROLL_NUMBER << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

int readInt(const string& p) {
    int x;
    cout << p;
    while (!(cin >> x)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid. " << p; }
    cin.ignore(10000, '\n');
    return x;
}
// PART 1: QUEUE USING SINGLY LINKED LIST
struct QNode { Record d; QNode* next; };

class LinkedQueue {
    QNode *f, *r;
    int sz;
public:
    LinkedQueue() : f(0), r(0), sz(0) {}
    ~LinkedQueue() { while (f) { QNode* t = f; f = f->next; delete t; } }
    bool isEmpty() const { return f == 0; }
    int size() const { return sz; }
    void enqueue(const Record& x) {
        QNode* n = new QNode; n->d = x; n->next = 0;
        if (r) r->next = n; else f = n;
        r = n; sz++;
    }
    bool dequeue(Record& out) {
        if (!f) return false;
        QNode* t = f; out = t->d; f = f->next;
        if (!f) r = 0;
        delete t; sz--;
        return true;
    }
    bool front(Record& out) const { if (!f) return false; out = f->d; return true; }
    bool rear(Record& out) const { if (!r) return false; out = r->d; return true; }
    void display() const {
        if (!f) { cout << "  (queue is empty)\n"; return; }
        cout << "  FRONT -> ";
        for (QNode* c = f; c; c = c->next) cout << "[" << c->d.id << "] -> ";
        cout << "NULL (REAR)\n";
        for (QNode* c = f; c; c = c->next) { cout << "   "; printRec(c->d); cout << "\n"; }
    }
    void status() const {
        Record x;
        cout << "  Size = " << sz << "\n";
        if (front(x)) { cout << "  Front: "; printRec(x); cout << "\n"; } else cout << "  Front: (none)\n";
        if (rear(x))  { cout << "  Rear : "; printRec(x); cout << "\n"; } else cout << "  Rear : (none)\n";
    }
    void dequeueVerbose() {
        Record x;
        if (!dequeue(x)) { cout << "  UNDERFLOW: cannot dequeue, the queue is empty!\n"; return; }
        cout << "  Dequeued: "; printRec(x); cout << "\n";
        status();
    }
};

void part1() {
    LinkedQueue q;
    int ch;
    do {
        cout << "\n--- PART 1: QUEUE (Linked List) ---\n"
             << "1. Enqueue all N records\n2. Display queue\n3. Dequeue one record\n"
             << "4. Dequeue first three (with front/rear/size)\n5. Dequeue until empty, then try dequeue on empty queue\n"
             << "6. Show front()/isEmpty()\n7. Run complete required demo\n0. Back\n";
        ch = readInt("Choice: ");
        Record x;
        if (ch == 1) { for (int i = 0; i < N; i++) { q.enqueue(rec[i]); cout << "  Enqueued "; printRec(rec[i]); cout << "\n"; } }
        else if (ch == 2) q.display();
        else if (ch == 3) q.dequeueVerbose();
        else if (ch == 4) { for (int i = 0; i < 3; i++) { cout << "\nDequeue #" << i + 1 << ":\n"; q.dequeueVerbose(); } }
        else if (ch == 5) { while (!q.isEmpty()) q.dequeueVerbose(); cout << "\nQueue is now empty. Attempting dequeue:\n"; q.dequeueVerbose(); }
        else if (ch == 6) { cout << "  isEmpty() = " << (q.isEmpty() ? "true" : "false") << "\n";
                            if (q.front(x)) { cout << "  front() = "; printRec(x); cout << "\n"; } else cout << "  front(): queue empty\n"; }
        else if (ch == 7) {
            LinkedQueue d;
            cout << "\n[Step 1] Enqueue all " << N << " records in original order\n";
            for (int i = 0; i < N; i++) d.enqueue(rec[i]);
            cout << "[Step 2] Display complete queue\n"; d.display();
            cout << "[Step 3] Dequeue first three records\n";
            for (int i = 0; i < 3; i++) { cout << "\nDequeue #" << i + 1 << ":\n"; d.dequeueVerbose(); }
            cout << "\n[Step 4] Dequeue the remaining records until empty\n";
            while (!d.isEmpty()) d.dequeueVerbose();
            cout << "\n[Step 5] Dequeue attempted on EMPTY queue:\n"; d.dequeueVerbose();
        }
    } while (ch != 0);
}

// PART 2: PRIORITY QUEUE USING SORTED SINGLY LINKED LIST

struct PNode { Record d; PNode* next; };

class PriorityQueueLL {
    PNode* head;
    int sz;
public:
    PriorityQueueLL() : head(0), sz(0) {}
    ~PriorityQueueLL() { while (head) { PNode* t = head; head = head->next; delete t; } }
    bool isEmpty() const { return head == 0; }
    // Stable sorted insert: a new node is placed AFTER every node whose priority
    // is <= its own, so equal-priority records keep their arrival order (FIFO).
    void insert(const Record& r) {
        PNode* n = new PNode; n->d = r; n->next = 0;
        if (!head || r.priority < head->d.priority) { n->next = head; head = n; }
        else {
            PNode* c = head;
            while (c->next && c->next->d.priority <= r.priority) c = c->next;
            n->next = c->next; c->next = n;
        }
        sz++;
    }
    bool serve(Record& out) {
        if (!head) return false;
        PNode* t = head; out = t->d; head = head->next; delete t; sz--;
        return true;
    }
    void display() const {
        if (!head) { cout << "  (priority queue is empty)\n"; return; }
        cout << "  HEAD -> ";
        for (PNode* c = head; c; c = c->next) cout << "[" << c->d.id << " | P" << c->d.priority << "] -> ";
        cout << "NULL\n";
    }
};

void part2() {
    PriorityQueueLL pq;
    int ch;
    do {
        cout << "\n--- PART 2: PRIORITY QUEUE (Sorted Linked List) ---\n"
             << "1. Insert all N records (display after every insertion)\n2. Display priority queue\n"
             << "3. Serve (remove) one record\n4. Serve all records and show serving order\n"
             << "5. Insert VIP record\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) {
            for (int i = 0; i < N; i++) {
                cout << "\nInsert "; printRec(rec[i]); cout << "\n";
                pq.insert(rec[i]); pq.display();
            }
        } else if (ch == 2) pq.display();
        else if (ch == 3) { Record x; if (pq.serve(x)) { cout << "  Served: "; printRec(x); cout << "\n"; } else cout << "  Queue empty!\n"; }
        else if (ch == 4) {
            cout << "\n=== SERVING ORDER ===\n";
            Record x; int n = 1;
            while (pq.serve(x)) { cout << setw(2) << n++ << ". "; printRec(x); cout << "\n"; }
            if (n == 1) cout << "  Queue empty!\n";
        } else if (ch == 5) { pq.insert(vipRec); pq.display(); }
    } while (ch != 0);
}

// PART 3: DEQUE USING DOUBLY LINKED LIST
struct DNode { Record d; DNode *prev, *next; };

class Deque {
    DNode *h, *t;
    int sz;
public:
    Deque() : h(0), t(0), sz(0) {}
    ~Deque() { while (h) { DNode* x = h; h = h->next; delete x; } }
    bool isEmpty() const { return h == 0; }
    void insertFront(const Record& r) {
        DNode* n = new DNode; n->d = r; n->prev = 0; n->next = h;
        if (h) h->prev = n; else t = n;
        h = n; sz++;
    }
    void insertRear(const Record& r) {
        DNode* n = new DNode; n->d = r; n->next = 0; n->prev = t;
        if (t) t->next = n; else h = n;
        t = n; sz++;
    }
    bool deleteFront(Record& out) {
        if (!h) return false;
        DNode* x = h; out = x->d; h = h->next;
        if (h) h->prev = 0; else t = 0;
        delete x; sz--; return true;
    }
    bool deleteRear(Record& out) {
        if (!t) return false;
        DNode* x = t; out = x->d; t = t->prev;
        if (t) t->next = 0; else h = 0;
        delete x; sz--; return true;
    }
    void display() const {
        if (!h) { cout << "  (deque is empty)\n"; return; }
        cout << "  FRONT <-> ";
        for (DNode* c = h; c; c = c->next) cout << "[" << c->d.id << "]" << (c->next ? " <-> " : "");
        cout << " <-> REAR   (size " << sz << ")\n";
    }
};

void part3() {
    Deque dq;
    int ch;
    do {
        cout << "\n--- PART 3: DEQUE (Doubly Linked List) ---\n"
             << "1. Insert all N records at REAR\n2. Insert VIP record at FRONT\n3. Delete from REAR\n"
             << "4. Delete from FRONT\n5. Insert a record at REAR (by number 1..N)\n6. Display\n"
             << "7. Run complete required demo\n0. Back\n";
        ch = readInt("Choice: ");
        Record x;
        if (ch == 1) { for (int i = 0; i < N; i++) { dq.insertRear(rec[i]); cout << "insertRear [" << rec[i].id << "]\n"; dq.display(); } }
        else if (ch == 2) { dq.insertFront(vipRec); cout << "insertFront VIP [" << vipRec.id << "]\n"; dq.display(); }
        else if (ch == 3) { if (dq.deleteRear(x)) { cout << "deleteRear -> removed [" << x.id << "]\n"; dq.display(); } else cout << "Deque empty!\n"; }
        else if (ch == 4) { if (dq.deleteFront(x)) { cout << "deleteFront -> removed [" << x.id << "]\n"; dq.display(); } else cout << "Deque empty!\n"; }
        else if (ch == 5) { int k = readInt("Record number: "); if (k >= 1 && k <= N) { dq.insertRear(rec[k - 1]); dq.display(); } }
        else if (ch == 6) dq.display();
        else if (ch == 7) {
            Deque d;
            cout << "\n[Step 1] Insert all original records at REAR\n";
            for (int i = 0; i < N; i++) { d.insertRear(rec[i]); cout << "insertRear [" << rec[i].id << "]\n"; d.display(); }
            cout << "\n[Step 2] Insert VIP record at FRONT\n"; d.insertFront(vipRec); d.display();
            cout << "\n[Step 3] Delete most recent original record from REAR\n";
            d.deleteRear(x); cout << "deleteRear -> removed [" << x.id << "]\n"; d.display();
            cout << "\n[Step 4] Delete from FRONT (removes VIP)\n";
            d.deleteFront(x); cout << "deleteFront -> removed [" << x.id << "]\n"; d.display();
            cout << "\n[Step 5] Insert VIP at FRONT again\n"; d.insertFront(vipRec); d.display();
        }
    } while (ch != 0);
}
// PART 4: LINEAR SEARCH AND BINARY SEARCH
// IDs have equal length, but compare length first so the order is numerically safe.
int cmpId(const string& a, const string& b) {
    if (a.length() != b.length()) return (int)a.length() - (int)b.length();
    return a.compare(b);
}
Record arrU[MAXN];  
Record arrS[MAXN];  
void linearSearch(const string& target) {
    int comps = 0, pos = -1;
    cout << "\nLINEAR SEARCH for ID " << target << "\n";
    for (int i = 0; i < N; i++) {
        comps++;
        cout << "  comparison " << comps << ": index " << i << " -> " << arrU[i].id << "\n";
        if (arrU[i].id == target) { pos = i; break; }
    }
    if (pos >= 0) { cout << "RESULT: FOUND at index " << pos << " -> "; printRec(arrU[pos]); cout << "\n"; }
    else cout << "RESULT: NOT FOUND\n";
    cout << "Comparisons performed: " << comps << "\n";
}
void binarySearch(const string& target) {
    int low = 0, high = N - 1, comps = 0, pos = -1, iter = 0;
    cout << "\nBINARY SEARCH for ID " << target << " (sorted array)\n";
    while (low <= high) {
        int mid = (low + high) / 2;
        comps++; iter++;
        cout << "  Iteration " << iter << ": low=" << low << "  mid=" << mid << "  high=" << high
             << "   (arr[mid]=" << arrS[mid].id << ")\n";
        int c = cmpId(target, arrS[mid].id);
        if (c == 0) { pos = mid; break; }
        else if (c < 0) high = mid - 1;
        else low = mid + 1;
    }
    if (pos >= 0) { cout << "RESULT: FOUND at index " << pos << " -> "; printRec(arrS[pos]); cout << "\n"; }
    else cout << "RESULT: NOT FOUND (final low=" << low << ", high=" << high << ")\n";
    cout << "Comparisons performed: " << comps << "\n";
}
void part4() {
    for (int i = 0; i < N; i++) { arrU[i] = rec[i]; arrS[i] = rec[i]; }
    // own insertion sort by record ID (ascending)
    for (int i = 1; i < N; i++) {
        Record key = arrS[i]; int j = i - 1;
        while (j >= 0 && cmpId(arrS[j].id, key.id) > 0) { arrS[j + 1] = arrS[j]; j--; }
        arrS[j + 1] = key;
    }
    string existing = two(RR) + two((RR % N) + 1);
    string missing = two(RR) + "00";
    int ch;
    do {
        cout << "\n--- PART 4: SEARCHING ---\nExisting SearchID = " << existing << " | MissingID = " << missing << "\n"
             << "1. Show unsorted array\n2. Show sorted array\n3. Linear search: existing ID\n"
             << "4. Linear search: missing ID\n5. Binary search: existing ID\n6. Binary search: missing ID\n"
             << "7. Linear search: custom ID\n8. Binary search: custom ID\n9. Run all four searches\n0. Back\n";
        ch = readInt("Choice: ");
        if (ch == 1) { for (int i = 0; i < N; i++) { cout << " [" << i << "] "; printRec(arrU[i]); cout << "\n"; } }
        else if (ch == 2) { for (int i = 0; i < N; i++) { cout << " [" << i << "] "; printRec(arrS[i]); cout << "\n"; } }
        else if (ch == 3) linearSearch(existing);
        else if (ch == 4) linearSearch(missing);
        else if (ch == 5) binarySearch(existing);
        else if (ch == 6) binarySearch(missing);
        else if (ch == 7 || ch == 8) {
            cout << "Enter ID: "; string s; getline(cin, s);
            if (ch == 7) linearSearch(s); else binarySearch(s);
        } else if (ch == 9) { linearSearch(existing); linearSearch(missing); binarySearch(existing); binarySearch(missing); }
    } while (ch != 0);
}
void showParameters() {
    cout << "\n--- PERSONALIZED PARAMETERS ---\n"
         << "Roll Number = " << ROLL_NUMBER << "\nRR = " << RR << ", T = " << T_DIGIT << ", U = " << U_DIGIT << "\n"
         << "Assigned system (U=" << U_DIGIT << "): Emergency Ambulance Dispatch System\n"
         << "N = 8 + (RR mod 5) = 8 + " << RR % 5 << " = " << N << "\n"
         << "VIP ID = " << two(RR) << "99\n"
         << "Existing SearchID = " << two(RR) << two((RR % N) + 1) << "  (RR mod N + 1 = " << (RR % N) + 1 << ")\n"
         << "MissingID = " << two(RR) << "00\n"
         << "Priority(k) = ((k x " << U_DIGIT + 2 << " + " << T_DIGIT << ") mod 3) + 1\n";
    for (int i = 0; i < N; i++) { cout << "  k=" << setw(2) << i + 1 << "  "; printRec(rec[i]); cout << "\n"; }
    cout << "  VIP    "; printRec(vipRec); cout << "\n";
}
int main() {
    initRecords();
    printBanner();
    cout << "Emergency Ambulance Dispatch System\n";
    int ch;
    do {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Part 1 - Queue (Linked List)\n2. Part 2 - Priority Queue (Sorted Linked List)\n"
             << "3. Part 3 - Deque\n4. Part 4 - Linear & Binary Search\n5. Show personalized parameters / records\n0. Exit\n";
        ch = readInt("Choice: ");
        if (ch == 1) part1();
        else if (ch == 2) part2();
        else if (ch == 3) part3();
        else if (ch == 4) part4();
        else if (ch == 5) showParameters();
    } while (ch != 0);
    cout << "Goodbye.\n";
    return 0;
}
