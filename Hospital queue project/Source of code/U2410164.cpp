#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// ==================== PATIENT CLASS ====================
class Patient {
public:
    int id;
    string name;
    int age;
    int severity;
    time_t arrivalTime;

    Patient() : id(0), name(""), age(0), severity(0), arrivalTime(0) {}

    Patient(int _id, string _name, int _age, int _severity) {
        id = _id;
        name = _name;
        age = _age;
        severity = _severity;
        arrivalTime = time(0);
    }

    void display() const {
        cout << "ID: " << id << " | Name: " << name
            << " | Age: " << age << " | Severity: " << severity
            << " | Arrival: " << ctime(&arrivalTime);
    }

    bool hasHigherPriority(const Patient& other) const {
        if (severity != other.severity)
            return severity > other.severity;
        return arrivalTime < other.arrivalTime;
    }
};

// ==================== BST NODE ====================
struct BSTNode {
    Patient patient;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Patient p) : patient(p), left(nullptr), right(nullptr) {}
};

// ==================== BINARY SEARCH TREE ====================
class PriorityBST {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, Patient p) {
        if (node == nullptr)
            return new BSTNode(p);

        if (p.hasHigherPriority(node->patient))
            node->right = insertNode(node->right, p);
        else
            node->left = insertNode(node->left, p);

        return node;
    }

    BSTNode* findMax(BSTNode* node) {
        while (node->right != nullptr)
            node = node->right;
        return node;
    }

    BSTNode* deleteMax(BSTNode* node, Patient& maxPatient) {
        if (node == nullptr)
            return nullptr;

        if (node->right == nullptr) {
            maxPatient = node->patient;
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }

        node->right = deleteMax(node->right, maxPatient);
        return node;
    }

    void reverseInorder(BSTNode* node) {
        if (node == nullptr) return;

        reverseInorder(node->right);  // Visit right first (higher priority)
        cout << "  ";
        node->patient.display();
        reverseInorder(node->left);
    }

    void destroyTree(BSTNode* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    int countNodes(BSTNode* node) {
        if (node == nullptr) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

public:
    PriorityBST() : root(nullptr) {}

    ~PriorityBST() {
        destroyTree(root);
    }

    void insert(Patient p) {
        root = insertNode(root, p);
        cout << "Patient " << p.name << " registered with priority Severity: "
            << p.severity << endl;
    }

    bool removeHighestPriority(Patient& p) {
        if (root == nullptr) {
            cout << "No patients waiting!" << endl;
            return false;
        }

        root = deleteMax(root, p);
        return true;
    }

    void displayByPriority() {
        if (root == nullptr) {
            cout << "There are no high level patients in the queue." << endl;
            return;
        }

        cout << "\n=== Patients by Priority (Highest to Lowest) ===" << endl;
        reverseInorder(root);
        cout << endl;
    }

    bool isEmpty() {
        return root == nullptr;
    }

    int count() {
        return countNodes(root);
    }
};

// ==================== CIRCULAR QUEUE ====================
class CircularQueue {
private:
    static const int MAX_SIZE = 50;
    Patient queue[MAX_SIZE];
    int front;
    int rear;
    int count;

public:
    CircularQueue() : front(0), rear(-1), count(0) {}

    bool isFull() {
        return count == MAX_SIZE;
    }

    bool isEmpty() {
        return count == 0;
    }

    void enqueue(Patient p) {
        if (isFull()) {
            cout << "Queue is full! Cannot add more patients." << endl;
            return;
        }

        rear = (rear + 1) % MAX_SIZE;
        queue[rear] = p;
        count++;
        cout << "Patient " << p.name << " added to normal queue." << endl;
    }

    bool dequeue(Patient& p) {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return false;
        }

        p = queue[front];
        front = (front + 1) % MAX_SIZE;
        count--;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "Normal queue is empty." << endl;
            return;
        }

        cout << "\n=== Normal Queue (FIFO Order) ===" << endl;
        int idx = front;
        for (int i = 0; i < count; i++) {
            cout << "  ";
            queue[idx].display();
            idx = (idx + 1) % MAX_SIZE;
        }
        cout << endl;
    }

    int size() {
        return count;
    }

    // Remove patient by ID (for when sent to doctor from priority queue)
    bool removeById(int patientId) {
        if (isEmpty()) {
            return false;
        }

        int idx = front;
        for (int i = 0; i < count; i++) {
            if (queue[idx].id == patientId) {
                // Shift all elements after this position
                int shiftIdx = idx;
                for (int j = i; j < count - 1; j++) {
                    int nextIdx = (shiftIdx + 1) % MAX_SIZE;
                    queue[shiftIdx] = queue[nextIdx];
                    shiftIdx = nextIdx;
                }
                // Update rear and count
                rear = (rear - 1 + MAX_SIZE) % MAX_SIZE;
                count--;
                return true;
            }
            idx = (idx + 1) % MAX_SIZE;
        }
        return false;
    }
};

// ==================== LINKED LIST NODE ====================
struct HistoryNode {
    Patient patient;
    HistoryNode* next;

    HistoryNode(Patient p) : patient(p), next(nullptr) {}
};

// ==================== LINKED LIST FOR HISTORY ====================
class VisitHistory {
private:
    HistoryNode* head;
    HistoryNode* tail;
    int totalPatients;

public:
    VisitHistory() : head(nullptr), tail(nullptr), totalPatients(0) {}

    ~VisitHistory() {
        HistoryNode* current = head;
        while (current != nullptr) {
            HistoryNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void addPatient(Patient p) {
        HistoryNode* newNode = new HistoryNode(p);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }

        totalPatients++;
        cout << "Patient " << p.name << " consultation completed and added to history." << endl;
    }

    void displayHistory() {
        if (head == nullptr) {
            cout << "No patient history available." << endl;
            return;
        }

        cout << "\n=== Patient Visit History (Total: " << totalPatients << ") ===" << endl;
        HistoryNode* current = head;
        int count = 1;

        while (current != nullptr) {
            cout << count++ << ". ";
            current->patient.display();
            current = current->next;
        }
        cout << endl;
    }

    int getTotal() {
        return totalPatients;
    }
};

// ==================== HOSPITAL MANAGEMENT SYSTEM ====================
class HospitalSystem {
private:
    PriorityBST priorityQueue;
    CircularQueue normalQueue;
    VisitHistory history;
    int nextPatientId;

public:
    HospitalSystem() : nextPatientId(1) {}

    void registerPatient() {
        string name;
        int age, severity;

        cout << "\n--- Register New Patient ---" << endl;
        cout << "Enter patient name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter age: ";
        cin >> age;

        cout << "Enter severity level (1-10, where 10 is most critical): ";
        cin >> severity;

        if (severity < 1 || severity > 10) {
            cout << "Invalid severity level! Must be between 1-10." << endl;
            return;
        }

        Patient newPatient(nextPatientId++, name, age, severity);

        // Classify patient: severity 1-5 => normal queue; severity >5 => bad (priority BST)
        if (severity > 5) {
            // high severity -> priority BST
            priorityQueue.insert(newPatient);
            cout << "Patient registered as HIGH PRIORITY.\n" << endl;
        }
        else {
            // normal severity -> normal queue
            normalQueue.enqueue(newPatient);
            cout << "Patient registered as NORMAL.\n" << endl;
        }
    }

    void sendToDoctor() {
        Patient patient;

        cout << "\n--- Sending Patient to Doctor ---" << endl;

        bool sent = false;

        // First, try to send from priority queue (BST)
        if (priorityQueue.removeHighestPriority(patient)) {
            cout << "\nHighest Priority Patient:" << endl;
            cout << "  ";
            patient.display();
            history.addPatient(patient);
            sent = true;
        }
        // If BST is empty, automatically send from normal queue (FIFO)
        else if (normalQueue.dequeue(patient)) {
            cout << "\nNo high-priority patients. Sending from normal queue:" << endl;
            cout << "  ";
            patient.display();
            history.addPatient(patient);
            sent = true;
        }
        else {
            cout << "No patients available in any queue!" << endl;
        }

        if (sent) {
            cout << endl;
        }
    }

    void displayWaitingPatients() {
        cout << "\n========================================" << endl;
        cout << "       WAITING PATIENTS STATUS" << endl;
        cout << "========================================" << endl;

        // Display BST (priority order)
        priorityQueue.displayByPriority();

        // Display normal queue
        normalQueue.display();

        int totalWaiting = priorityQueue.count() + normalQueue.size();
        cout << "\nTotal waiting: " << totalWaiting << " patients" << endl;
        cout << "========================================\n" << endl;
    }

    void displayHistory() {
        cout << "\n========================================" << endl;
        cout << "       PATIENT VISIT HISTORY" << endl;
        cout << "========================================" << endl;
        history.displayHistory();
        cout << "========================================\n" << endl;
    }

    void displayStatistics() {
        cout << "\n========================================" << endl;
        cout << "         HOSPITAL STATISTICS" << endl;
        cout << "========================================" << endl;
        int totalWaiting = priorityQueue.count() + normalQueue.size();
        cout << "Patients currently waiting: " << totalWaiting << endl;
        cout << "Total patients served: " << history.getTotal() << endl;
        cout << "Total patients registered: " << (nextPatientId - 1) << endl;
        cout << "========================================\n" << endl;
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    HospitalSystem hospital;
    int choice;

    cout << "--------------------------------------------" << endl;
    cout << " HOSPITAL PATIENT MANAGEMENT SYSTEM      " << endl;
    cout << "--------------------------------------------\n" << endl;

    do {
        cout << "\n-----------------------------" << endl;
        cout << "         MAIN MENU             " << endl;
        cout << endl;
        cout << " 1. Register Patient          " << endl;
        cout << " 2. Send Next Patient to Dr   " << endl;
        cout << " 3. Display Waiting Patients  " << endl;
        cout << " 4. Display Visit History     " << endl;
        cout << " 5. Display Statistics        " << endl;
        cout << " 6. Exit                     " << endl;
        cout << "-------------------------------" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            hospital.registerPatient();
            break;
        case 2:
            hospital.sendToDoctor();
            break;
        case 3:
            hospital.displayWaitingPatients();
            break;
        case 4:
            hospital.displayHistory();
            break;
        case 5:
            hospital.displayStatistics();
            break;
        case 6:
            cout << "\nThank you for using Hospital Management System!" << endl;
            cout << "Goodbye!\n" << endl;
            break;
        default:
            cout << "\nInvalid choice! Please try again.\n" << endl;
        }

    } while (choice != 6);

    return 0;
}
