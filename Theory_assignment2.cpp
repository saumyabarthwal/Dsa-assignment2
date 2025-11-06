#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <cmath>
#include <map>
using namespace std;

// Patient Record Node (Linked List)
struct Patient {
    int PatientID;
    string PatientName;
    string AdmissionDate;
    string TreatmentDetails;
    Patient* next;

    Patient(int id, string name, string date, string details) {
        PatientID = id;
        PatientName = name;
        AdmissionDate = date;
        TreatmentDetails = details;
        next = nullptr;
    }
};

// Linked List for Patient Records
class PatientList {
private:
    Patient* head;

public:
    PatientList() {
        head = nullptr;
    }

    void insertPatient(int id, string name, string date, string details) {
        Patient* newNode = new Patient(id, name, date, details);
        if (!head)
            head = newNode;
        else {
            Patient* temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newNode;
        }
        cout << " Patient record added successfully.\n";
    }

    void deletePatient(int id) {
        if (!head) {
            cout << " No records to delete.\n";
            return;
        }

        if (head->PatientID == id) {
            Patient* temp = head;
            head = head->next;
            delete temp;
            cout << " Patient record deleted successfully.\n";
            return;
        }

        Patient* temp = head;
        while (temp->next && temp->next->PatientID != id)
            temp = temp->next;

        if (temp->next) {
            Patient* del = temp->next;
            temp->next = temp->next->next;
            delete del;
            cout << " Patient record deleted successfully.\n";
        } else {
            cout << " Patient ID not found.\n";
        }
    }

    Patient* retrievePatient(int id) {
        Patient* temp = head;
        while (temp) {
            if (temp->PatientID == id)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void displayAll() {
        Patient* temp = head;
        if (!temp) {
            cout << " No patients admitted yet.\n";
            return;
        }
        cout << "  Current Patient Records ---\n";
        while (temp) {
            cout << "ID: " << temp->PatientID
                 << " | Name: " << temp->PatientName
                 << " | Date: " << temp->AdmissionDate
                 << " | Treatment: " << temp->TreatmentDetails << endl;
            temp = temp->next;
        }
        cout << "---------------------------------\n";
    }
};

// Stack for Undo Operations
struct Action {
    string type; 
    Patient data;
};

class UndoStack {
private:
    stack<Action> undoStack;

public:
    void pushAction(string type, Patient data) {
        undoStack.push({type, data});
    }

    void undo(PatientList& plist) {
        if (undoStack.empty()) {
            cout << " Nothing to undo.\n";
            return;
        }

        Action last = undoStack.top();
        undoStack.pop();

        if (last.type == "add") {
            plist.deletePatient(last.data.PatientID);
            cout << " Undo: Added record reverted.\n";
        } else if (last.type == "delete") {
            plist.insertPatient(last.data.PatientID, last.data.PatientName,
                                last.data.AdmissionDate, last.data.TreatmentDetails);
            cout << " Undo: Deleted record restored.\n";
        }
    }
};

// Emergency Queue (Priority Queue Example)
struct EmergencyPatient {
    int priority; 
    string name;

    bool operator<(const EmergencyPatient& other) const {
        return priority > other.priority;
    }
};

class EmergencyQueue {
private:
    priority_queue<EmergencyPatient> pq;

public:
    void enqueue(string name, int priority) {
        pq.push({priority, name});
        cout << " Emergency patient added: " << name << " (Priority " << priority << ")\n";
    }

    void dequeue() {
        if (pq.empty()) {
            cout << " No emergency patients.\n";
            return;
        }
        EmergencyPatient top = pq.top();
        pq.pop();
        cout << " Treating emergency patient: " << top.name << endl;
    }

    void displayQueue() {
        if (pq.empty()) {
            cout << " Emergency queue empty.\n";
            return;
        }
        cout << " Emergency queue processed based on priority.\n";
    }
};

// Polynomial Billing Calculation
class Billing {
public:
    map<int, int> poly;

    void addTerm(int coeff, int exp) {
        poly[exp] += coeff;
    }

    int calculateBill(int duration) {
        int sum = 0;
        for (auto term : poly) {
            sum += term.second * pow(duration, term.first);
        }
        return sum;
    }

    void display() {
        cout << "Billing Polynomial: ";
        for (auto it = poly.rbegin(); it != poly.rend(); ++it) {
            cout << it->second << "x^" << it->first;
            if (next(it) != poly.rend()) cout << " + ";
        }
        cout << endl;
    }
};

// Postfix Expression Evaluation (Inventory Calculation)
int evaluatePostfix(string expr) {
    stack<int> st;
    for (char ch : expr) {
        if (isdigit(ch)) {
            st.push(ch - '0');
        } else {
            int val2 = st.top(); st.pop();
            int val1 = st.top(); st.pop();
            switch (ch) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
            }
        }
    }
    return st.top();
}

// Main System
int main() {
    PatientList plist;
    UndoStack undo;
    EmergencyQueue eq;
    Billing bill;

    int choice;
    while (true) {
        cout << "\n=====  Hospital Patient Record Management System =====\n";
        cout << "1. Add Patient Record\n";
        cout << "2. Delete Patient Record\n";
        cout << "3. Retrieve Patient\n";
        cout << "4. Display All Patients\n";
        cout << "5. Undo Last Change\n";
        cout << "6. Manage Emergency Queue\n";
        cout << "7. Calculate Billing\n";
        cout << "8. Evaluate Inventory (Postfix)\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int id; string name, date, details;
            cout << "Enter ID, Name, Date, Treatment: ";
            cin >> id >> name >> date;
            cin.ignore();
            getline(cin, details);
            plist.insertPatient(id, name, date, details);
            Patient temp(id, name, date, details);
            undo.pushAction("add", temp);
        }

        else if (choice == 2) {
            int id;
            cout << "Enter Patient ID to delete: ";
            cin >> id;
            Patient* p = plist.retrievePatient(id);
            if (p) {
                Patient temp(p->PatientID, p->PatientName, p->AdmissionDate, p->TreatmentDetails);
                undo.pushAction("delete", temp);
            }
            plist.deletePatient(id);
        }

        else if (choice == 3) {
            int id;
            cout << "Enter Patient ID to retrieve: ";
            cin >> id;
            Patient* p = plist.retrievePatient(id);
            if (p)
                cout << "Patient Found: " << p->PatientName << " (" << p->TreatmentDetails << ")\n";
            else
                cout << "Patient not found.\n";
        }

        else if (choice == 4)
            plist.displayAll();

        else if (choice == 5)
            undo.undo(plist);

        else if (choice == 6) {
            int op;
            cout << "1. Enqueue Emergency  2. Dequeue Emergency\n";
            cin >> op;
            if (op == 1) {
                string name; int pr;
                cout << "Enter Name and Priority (1=High, 5=Low): ";
                cin >> name >> pr;
                eq.enqueue(name, pr);
            } else eq.dequeue();
        }

        else if (choice == 7) {
            bill.addTerm(50, 2);
            bill.addTerm(30, 1);
            bill.addTerm(200, 0);
            bill.display();
            int duration;
            cout << "Enter treatment duration (x): ";
            cin >> duration;
            cout << " Total Bill: Rs. " << bill.calculateBill(duration) << endl;
        }

        else if (choice == 8) {
            string expr;
            cout << "Enter postfix expression (e.g. 23*54*+): ";
            cin >> expr;
            cout << " Inventory Result = " << evaluatePostfix(expr) << endl;
        }

        else if (choice == 9) {
            cout << " Exiting system. Thank you!\n";
            break;
        }

        else cout << "Invalid choice. Try again.\n";
    }

    return 0;
}
