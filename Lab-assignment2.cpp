#include <bits/stdc++.h>
using namespace std;

/*
Customer Support Ticket System
- Singly Linked List for tickets
- Stack for undo operations (insert/delete)
- Priority Queue for urgent ticket processing
- Circular Queue for round-robin ticket processing
- Polynomial Linked List for billing history and comparison

Author: (For lab submission) - adapt comments/format per your class format
*/

// ------------------------ Ticket ADT & Singly Linked List ------------------------
struct Ticket {
    int ticketID;
    string customerName;
    string issueDescription;
    int priority; // 1 = most urgent, larger = less urgent

    Ticket() : ticketID(0), customerName(""), issueDescription(""), priority(INT_MAX) {}
    Ticket(int id, const string &name, const string &issue, int pr)
        : ticketID(id), customerName(name), issueDescription(issue), priority(pr) {}
};

struct TicketNode {
    Ticket data;
    TicketNode *next;
    TicketNode(const Ticket &t) : data(t), next(nullptr) {}
};

class TicketList {
private:
    TicketNode *head;
public:
    TicketList() : head(nullptr) {}
    ~TicketList() { clear(); }

    void clear() {
        TicketNode *cur = head;
        while (cur) {
            TicketNode *tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head = nullptr;
    }

    // Insert at end
    void insertTicket(const Ticket &t) {
        TicketNode *node = new TicketNode(t);
        if (!head) {
            head = node;
            return;
        }
        TicketNode *cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    // Delete by TicketID and return whether deleted and what was prevID (for undo)
    // prevID = -1 if deleted node was head; otherwise prevID is previous node's TicketID
    bool deleteTicket(int ticketID, Ticket &outTicket, int &prevID) {
        TicketNode *cur = head, *prev = nullptr;
        while (cur && cur->data.ticketID != ticketID) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return false; // not found
        outTicket = cur->data;
        if (!prev) { // deleting head
            head = cur->next;
            prevID = -1;
        } else {
            prev->next = cur->next;
            prevID = prev->data.ticketID;
        }
        delete cur;
        return true;
    }

    // Retrieve ticket by ID
    bool retrieveTicket(int ticketID, Ticket &outTicket) {
        TicketNode *cur = head;
        while (cur) {
            if (cur->data.ticketID == ticketID) {
                outTicket = cur->data;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    // Re-insert a ticket after prevID. If prevID == -1, insert at head.
    void insertAfterPrev(const Ticket &t, int prevID) {
        TicketNode *node = new TicketNode(t);
        if (prevID == -1) {
            node->next = head;
            head = node;
            return;
        }
        TicketNode *cur = head;
        while (cur && cur->data.ticketID != prevID) cur = cur->next;
        if (!cur) {
            // prev not found -> append at end
            if (!head) head = node;
            else {
                TicketNode *tmp = head;
                while (tmp->next) tmp = tmp->next;
                tmp->next = node;
            }
        } else {
            node->next = cur->next;
            cur->next = node;
        }
    }

    // Print list
    void printList() {
        if (!head) {
            cout << "Ticket list is empty.\n";
            return;
        }
        cout << "Tickets in List:\n";
        TicketNode *cur = head;
        while (cur) {
            cout << "ID: " << cur->data.ticketID
                 << " | Name: " << cur->data.customerName
                 << " | Priority: " << cur->data.priority
                 << " | Issue: " << cur->data.issueDescription << '\n';
            cur = cur->next;
        }
    }

    // Helper: collect all tickets (copy) for other structures (priority processing)
    vector<Ticket> getAllTickets() {
        vector<Ticket> v;
        TicketNode *cur = head;
        while (cur) {
            v.push_back(cur->data);
            cur = cur->next;
        }
        return v;
    }
};

// ------------------------ Undo Stack ------------------------
// We need to store operations so that they can be undone.
// For simplicity, we store two operation types:
// - INSERT: undo by deleting the ticket with given ID
// - DELETE: undo by re-inserting the deleted ticket at previous position (prevID)
enum class OpType { INSERT_OP, DELETE_OP };

struct UndoOp {
    OpType type;
    Ticket ticketData; // the ticket affected
    int prevID; // used for DELETE undo to restore position (-1=head)
    UndoOp() {}
    UndoOp(OpType t, const Ticket &td, int p) : type(t), ticketData(td), prevID(p) {}
};

class UndoStack {
private:
    vector<UndoOp> st;
public:
    void push(const UndoOp &op) { st.push_back(op); }
    bool empty() const { return st.empty(); }
    UndoOp pop() {
        if (st.empty()) throw runtime_error("Undo stack empty");
        UndoOp op = st.back();
        st.pop_back();
        return op;
    }
    void clear() { st.clear(); }
};

// ------------------------ Priority Queue (urgent tickets first) ------------------------
struct PQItem {
    Ticket t;
    PQItem(const Ticket &ticket) : t(ticket) {}
};

struct PQComp {
    // lower priority value => higher urgency, so we want smallest priority first
    bool operator()(const PQItem &a, const PQItem &b) const {
        if (a.t.priority != b.t.priority) return a.t.priority > b.t.priority;
        return a.t.ticketID > b.t.ticketID; // tie-break by ID
    }
};

class PriorityTicketQueue {
private:
    priority_queue<PQItem, vector<PQItem>, PQComp> pq;
public:
    void enqueue(const Ticket &t) { pq.emplace(t); }
    bool empty() const { return pq.empty(); }
    Ticket dequeue() {
        if (pq.empty()) throw runtime_error("Priority queue empty");
        Ticket t = pq.top().t;
        pq.pop();
        return t;
    }
    void clear() { while (!pq.empty()) pq.pop(); }
};

// ------------------------ Circular Queue ------------------------
template<typename T>
class CircularQueue {
private:
    vector<T> arr;
    int capacity;
    int frontIdx;
    int rearIdx;
    int count;
public:
    CircularQueue(int size = 10) {
        capacity = max(size, 1);
        arr.resize(capacity);
        frontIdx = 0; rearIdx = -1; count = 0;
    }
    bool isFull() const { return count == capacity; }
    bool isEmpty() const { return count == 0; }

    bool enqueue(const T &item) {
        if (isFull()) return false;
        rearIdx = (rearIdx + 1) % capacity;
        arr[rearIdx] = item;
        count++;
        return true;
    }
    bool dequeue(T &out) {
        if (isEmpty()) return false;
        out = arr[frontIdx];
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        if (count == 0) { // reset indices for cleanliness
            frontIdx = 0; rearIdx = -1;
        }
        return true;
    }
    void clear() {
        frontIdx = 0; rearIdx = -1; count = 0;
    }
    int size() const { return count; }
};

// ------------------------ Polynomial Linked List (Billing History) ------------------------
struct PolyNode {
    int coeff;
    int power;
    PolyNode *next;
    PolyNode(int c, int p) : coeff(c), power(p), next(nullptr) {}
};

class Polynomial {
private:
    PolyNode *head;
public:
    Polynomial() : head(nullptr) {}
    ~Polynomial() { clear(); }

    void clear() {
        PolyNode *cur = head;
        while (cur) {
            PolyNode *tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head = nullptr;
    }

    // Insert term in descending power order (combine like terms)
    void insertTerm(int coeff, int power) {
        if (coeff == 0) return;
        PolyNode *newNode = new PolyNode(coeff, power);
        if (!head || power > head->power) {
            newNode->next = head;
            head = newNode;
            return;
        }
        PolyNode *cur = head, *prev = nullptr;
        while (cur && cur->power >= power) {
            if (cur->power == power) {
                cur->coeff += coeff;
                delete newNode;
                if (cur->coeff == 0) { // remove node
                    if (prev) prev->next = cur->next;
                    else head = cur->next;
                    delete cur;
                }
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        // insert between prev and cur
        prev->next = newNode;
        newNode->next = cur;
    }

    // Add two polynomials and return result
    static Polynomial add(const Polynomial &a, const Polynomial &b) {
        Polynomial res;
        PolyNode *pa = a.head, *pb = b.head;
        while (pa && pb) {
            if (pa->power == pb->power) {
                res.insertTerm(pa->coeff + pb->coeff, pa->power);
                pa = pa->next; pb = pb->next;
            } else if (pa->power > pb->power) {
                res.insertTerm(pa->coeff, pa->power);
                pa = pa->next;
            } else {
                res.insertTerm(pb->coeff, pb->power);
                pb = pb->next;
            }
        }
        while (pa) { res.insertTerm(pa->coeff, pa->power); pa = pa->next; }
        while (pb) { res.insertTerm(pb->coeff, pb->power); pb = pb->next; }
        return res;
    }

    // Compare two polynomials for equality
    static bool equal(const Polynomial &a, const Polynomial &b) {
        PolyNode *pa = a.head, *pb = b.head;
        while (pa && pb) {
            if (pa->power != pb->power || pa->coeff != pb->coeff) return false;
            pa = pa->next; pb = pb->next;
        }
        return pa == nullptr && pb == nullptr;
    }

    // Display
    void print() const {
        if (!head) { cout << "0\n"; return; }
        PolyNode *cur = head;
        bool first = true;
        while (cur) {
            if (!first && cur->coeff > 0) cout << " + ";
            if (cur->power == 0) cout << cur->coeff;
            else if (cur->power == 1) cout << cur->coeff << "x";
            else cout << cur->coeff << "x^" << cur->power;
            first = false;
            cur = cur->next;
        }
        cout << '\n';
    }

    // Convenience: construct polynomial from vector of (coeff,power) pairs
    static Polynomial fromVector(const vector<pair<int,int>> &terms) {
        Polynomial p;
        for (auto &t : terms) p.insertTerm(t.first, t.second);
        return p;
    }
};

// ------------------------ Customer Support System (wraps everything) ------------------------
class CustomerSupportSystem {
private:
    TicketList tickets;
    UndoStack undoStack;
    PriorityTicketQueue priorityQueue;
    CircularQueue<Ticket> circularQueue;
    int nextTicketID;
    // Billing histories keyed by customer or account id use polynomial representation
    unordered_map<string, Polynomial> billingHistories;

public:
    CustomerSupportSystem(int rrQueueSize = 10) : circularQueue(rrQueueSize), nextTicketID(1) {}

    // Add ticket: creates Ticket with auto-ID, inserts into TicketList and record in undo stack
    int addTicketRecord(const string &name, const string &issue, int priority) {
        int id = nextTicketID++;
        Ticket t(id, name, issue, priority);
        tickets.insertTicket(t);
        // push undo op - INSERT (to undo, we should delete this ticket)
        undoStack.push(UndoOp(OpType::INSERT_OP, t, -2)); // prevID unused for insert
        cout << "Ticket added with ID " << id << "\n";
        return id;
    }

    // Delete ticket by ID (user-initiated). Save deleted ticket in undo stack as DELETE op with prevID.
    bool deleteTicketByID(int ticketID) {
        Ticket deleted;
        int prevID;
        bool ok = tickets.deleteTicket(ticketID, deleted, prevID);
        if (!ok) {
            cout << "Ticket ID " << ticketID << " not found.\n";
            return false;
        }
        undoStack.push(UndoOp(OpType::DELETE_OP, deleted, prevID));
        cout << "Deleted ticket ID " << ticketID << " (undo available).\n";
        return true;
    }

    // Undo the most recent operation
    void undoTicketOperation() {
        if (undoStack.empty()) {
            cout << "No operations to undo.\n";
            return;
        }
        UndoOp op = undoStack.pop();
        if (op.type == OpType::INSERT_OP) {
            // The original operation was an insert; undo by deleting that ticket ID
            Ticket dummy;
            int prevID;
            bool res = tickets.deleteTicket(op.ticketData.ticketID, dummy, prevID);
            if (res) cout << "Undo: insertion of ticket " << op.ticketData.ticketID << " reverted.\n";
            else cout << "Undo failed: inserted ticket not found.\n";
        } else if (op.type == OpType::DELETE_OP) {
            // The original operation was a delete; undo by re-inserting the deleted ticket at prevID
            tickets.insertAfterPrev(op.ticketData, op.prevID);
            cout << "Undo: deletion of ticket " << op.ticketData.ticketID << " reverted (restored).\n";
        } else {
            cout << "Unknown undo operation type.\n";
        }
    }

    // Find and print ticket details
    void retrieveTicket(int ticketID) {
        Ticket t;
        if (tickets.retrieveTicket(ticketID, t)) {
            cout << "Ticket Found:\n";
            cout << "ID: " << t.ticketID << "\nName: " << t.customerName
                 << "\nPriority: " << t.priority << "\nIssue: " << t.issueDescription << "\n";
        } else {
            cout << "Ticket ID " << ticketID << " not found.\n";
        }
    }

    // Show current ticket list
    void showTickets() { tickets.printList(); }

    // Prepare priority queue from current tickets and process them (dequeue order)
    void processPriorityTickets() {
        priorityQueue.clear();
        vector<Ticket> all = tickets.getAllTickets();
        if (all.empty()) {
            cout << "No tickets to process.\n";
            return;
        }
        for (const Ticket &t : all) priorityQueue.enqueue(t);
        cout << "Processing priority tickets (most urgent first):\n";
        while (!priorityQueue.empty()) {
            Ticket t = priorityQueue.dequeue();
            cout << "Processing Ticket ID " << t.ticketID
                 << " | Customer: " << t.customerName
                 << " | Priority: " << t.priority
                 << " | Issue: " << t.issueDescription << "\n";
        }
    }

    // Add tickets to circular queue for round-robin processing, then simulate cycles
    void processRoundRobinTickets(int quantum=1) {
        // quantum is illustrative: number of "work units" per ticket before rotating
        circularQueue.clear();
        vector<Ticket> all = tickets.getAllTickets();
        if (all.empty()) {
            cout << "No tickets to process in round-robin.\n";
            return;
        }
        // ensure circular queue capacity is enough
        if ((int)all.size() > circularQueue.size() && circularQueue.size() < (int)all.size()) {
            // we won't resize internal array here; user provided initial capacity; we'll still enqueue until full.
        }
        for (const Ticket &t : all) {
            if (!circularQueue.enqueue(t)) {
                // if full, we stop enqueuing. In practical scenario, resize or use dynamic queue.
                cout << "Circular queue is full; some tickets may not be added.\n";
                break;
            }
        }
        cout << "Round-Robin processing (quantum = " << quantum << "):\n";
        // Simulate processing: we will loop and for example "process" a ticket once and then re-enqueue it until
        // we simulate each ticket being fully processed exactly once here. For realism we'd have states.
        int cycles = circularQueue.size();
        for (int i = 0; i < cycles; ++i) {
            Ticket cur;
            bool ok = circularQueue.dequeue(cur);
            if (!ok) break;
            cout << "Processing Ticket ID " << cur.ticketID
                 << " | Name: " << cur.customerName
                 << " | Priority: " << cur.priority
                 << " | Issue: " << cur.issueDescription << "\n";
            // In a real RR, if ticket is not finished, re-enqueue. Here we simulate finishing after one quantum.
            // If you want keep it rotating, uncomment re-enqueue:
            // circularQueue.enqueue(cur);
        }
        cout << "Round-Robin cycle complete.\n";
    }

    // Billing history: store polynomial per customer (string key)
    void addBillingRecord(const string &customerKey, int coeff, int power) {
        billingHistories[customerKey].insertTerm(coeff, power);
    }

    void showBillingHistory(const string &customerKey) {
        cout << "Billing history for " << customerKey << ": ";
        if (billingHistories.find(customerKey) == billingHistories.end()) {
            cout << "No records.\n";
            return;
        }
        billingHistories[customerKey].print();
    }

    // Compare two customers' billing histories
    void compareBillingHistory(const string &c1, const string &c2) {
        cout << "Comparing billing history for \"" << c1 << "\" and \"" << c2 << "\":\n";
        bool has1 = billingHistories.find(c1) != billingHistories.end();
        bool has2 = billingHistories.find(c2) != billingHistories.end();
        if (!has1 && !has2) {
            cout << "Both have no billing history.\n"; return;
        }
        if (!has1) { cout << c1 << " has no billing history.\n"; return; }
        if (!has2) { cout << c2 << " has no billing history.\n"; return; }

        bool eq = Polynomial::equal(billingHistories[c1], billingHistories[c2]);
        cout << (eq ? "Billing histories are EQUAL.\n" : "Billing histories are DIFFERENT.\n");
        if (!eq) {
            cout << "Combined (sum) polynomial for inspection: ";
            Polynomial sum = Polynomial::add(billingHistories[c1], billingHistories[c2]);
            sum.print();
        }
    }
};

// ------------------------ Demo / Menu ------------------------
void printMenu() {
    cout << "\n=== Customer Support Ticket System Menu ===\n";
    cout << "1. Add Ticket\n";
    cout << "2. Delete Ticket (by ID)\n";
    cout << "3. Retrieve Ticket (by ID)\n";
    cout << "4. Show all Tickets\n";
    cout << "5. Undo last operation\n";
    cout << "6. Process priority tickets (urgent first)\n";
    cout << "7. Process round-robin tickets\n";
    cout << "8. Add billing record (customerKey coeff power)\n";
    cout << "9. Show billing history (customerKey)\n";
    cout << "10. Compare billing histories (key1 key2)\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    CustomerSupportSystem system(20); // circular queue size 20

    bool running = true;
    while (running) {
        printMenu();
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            return 0;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                string name, issue;
                int pr;
                cout << "Enter customer name: ";
                getline(cin, name);
                cout << "Enter issue description: ";
                getline(cin, issue);
                cout << "Enter priority (1 = urgent, larger = lower priority): ";
                cin >> pr;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                system.addTicketRecord(name, issue, pr);
                break;
            }
            case 2: {
                int id;
                cout << "Enter ticket ID to delete: ";
                cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');
                system.deleteTicketByID(id);
                break;
            }
            case 3: {
                int id;
                cout << "Enter ticket ID to retrieve: ";
                cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');
                system.retrieveTicket(id);
                break;
            }
            case 4:
                system.showTickets();
                break;
            case 5:
                system.undoTicketOperation();
                break;
            case 6:
                system.processPriorityTickets();
                break;
            case 7: {
                int q=1;
                cout << "Enter quantum (processing unit - illustrative): ";
                cin >> q; cin.ignore(numeric_limits<streamsize>::max(), '\n');
                system.processRoundRobinTickets(q);
                break;
            }
            case 8: {
                string key;
                int c, p;
                cout << "Enter customer key (string), coeff, power (space separated): ";
                cin >> ws;
                getline(cin, key, ' ');
                // Above method may read until first space; safer to parse differently:
                // We'll just read using >> for simplicity:
                // Rewind reading:
                {
                    // We re-parse properly
                    string re;
                    if (key.empty()) {
                        cin >> key;
                    } else {
                        // key already read up to space; fine
                    }
                }
                cin >> c >> p;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                system.addBillingRecord(key, c, p);
                cout << "Billing record added for " << key << ".\n";
                break;
            }
            case 9: {
                string key;
                cout << "Enter customer key: ";
                getline(cin, key);
                system.showBillingHistory(key);
                break;
            }
            case 10: {
                string k1, k2;
                cout << "Enter first customer key: ";
                getline(cin, k1);
                cout << "Enter second customer key: ";
                getline(cin, k2);
                system.compareBillingHistory(k1, k2);
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Invalid option.\n";
        }
    }

    cout << "Exiting Customer Support Ticket System. Goodbye.\n";
    return 0;
}
