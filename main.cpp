#include <iostream>
#include <cctype>
#include <iomanip>
#include <limits>
#include <fstream>
#include <algorithm>
#include <regex>
#include <unordered_set>
using namespace std;

const string GREEN = "\033[1;32m";
const string YELLOW = "\033[1;33m";
const string RED = "\033[1;31m";
const string CYAN = "\033[1;36m";
const string RESET = "\033[0m";
class EmergencyResponseSystem;
class VolunteerQueue;

//Kate
const int MAX_SUPPLIES = 100;
const string Type[] = { "Medical", "BasicNeeds", "Tools", "Building Materials" };
const int typeCount = sizeof(Type) / sizeof(Type[0]);

struct SupplyBox
{
    string id;
    string type;
    int quantity;
};

class SupplyBaseManager
{
private:
    SupplyBox stack[MAX_SUPPLIES];
    int top;

public:
    SupplyBaseManager()
    {
        top = -1;
    }

    int getCount() const
    {
        return top + 1;    // Since top is 0-based index
    }
    SupplyBox getBoxAt(int index) const
    {
        return stack[index];
    }

    bool isFull()
    {
        return top >= MAX_SUPPLIES - 1;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    bool isDuplicateID(const string& id)
    {
        for (int i = 0; i <= top; ++i)
        {
            if (stack[i].id == id) return true;
        }
        return false;
    }


    bool isEmpty() const
    {
        return top == -1;
    }

    SupplyBox getTopSupply() const
    {
        if (!isEmpty())
        {
            return stack[top];
        }
        return SupplyBox();
    }

    SupplyBox findSupplyByType(const string& type)
    {
        SupplyBaseManager sbm;
        sbm.loadFromFile();

        for (int i = 0; i < sbm.getCount(); i++)
        {
            SupplyBox box = sbm.getBoxAt(i);
            if (box.type == type && box.quantity > 0)
            {
                return box;
            }
        }

        return SupplyBox{"-1", "", 0};
    }

    void releaseSuppliesForEmergency(const string& type)
    {
        bool found = false;
        for (int i = 0; i <= top; ++i)
        {
            if (stack[i].type == type)
            {
                // Remove the box completely
                cout << GREEN << "Released supply box: " << stack[i].id
                     << " (" << stack[i].type << ")" << RESET << endl;

                // Shift all elements down to fill the gap
                for (int j = i; j < top; ++j)
                {
                    stack[j] = stack[j + 1];
                }
                top--;
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << RED << "No supplies of type " << type << " available!" << RESET << endl;
        }
        else
        {
            saveToFile(); // Save changes to file
        }
    }


    void saveToFile()
    {
        ofstream outFile("supplies.txt");
        for (int i = 0; i <= top; ++i)
        {
            outFile << stack[i].id << "," << stack[i].type << "," << stack[i].quantity << "\n";
        }
        outFile.close();
    }


    void loadFromFile()
    {
        ifstream inFile("supplies.txt");
        if (!inFile) return;

        top = -1;
        string id, type, line;
        int quantity;

        while (getline(inFile, line))
        {
            stringstream ss(line);
            string idStr, typeStr, qtyStr;

            if (getline(ss, idStr, ',') && getline(ss, typeStr, ',') && getline(ss, qtyStr))
            {
                id = idStr;
                type = typeStr;
                quantity = stoi(qtyStr);
                if (!isFull())
                {
                    stack[++top] = {id, type, quantity};
                }
            }
        }

        inFile.close();
    }


    void packSupplyBox(const string& id, const string& type, int quantity)
    {
        if (isFull())
        {
            cout << RED << "Stack is full! Cannot pack more supply boxes.\n" << RESET;
            return;
        }
        if (isDuplicateID(id))
        {
            cout << RED << "Duplicate ID found. Each box must have a unique ID.\n" << RESET;
            return;
        }
        stack[++top] = {id, type, quantity};
        cout << GREEN << "Supply box packed successfully.\n" << RESET;
        saveToFile();
    }


    void viewPackedSupplies()
    {
        if (isEmpty())
        {
            cout << RED << "No supply packages packed yet.\n" << RESET;
            return;
        }

        cout << CYAN << "\n================= Packed Supplies ==================\n" << RESET;
        cout << "| " << left << setw(4) << "No"
             << "| " << setw(8) << "ID"
             << "| " << setw(20) << "Type"
             << "| " << setw(10) << "Status" << "|\n";
        cout << "===================================================\n";

        for (int i = top; i >= 0; i--)
        {
            cout << "| " << left << setw(4) << (top - i + 1)
                 << "| " << setw(8) << stack[i].id
                 << "| " << setw(20) << stack[i].type
                 << "| " << setw(10) << "Available" << "|\n";
        }

        cout << "===================================================\n";
    }

};

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void supplyBaseMenu()
{
    SupplyBaseManager manager;
    manager.loadFromFile();
    int typeChoice = 0;
    string selectedType;

    int choice;

    do
    {
        cout << CYAN << "\n===== SUPPLY BASE MANAGER MENU =====\n" << RESET;
        cout << "1. Pack Supply Box\n";
        cout << "2. View Packed Supplies\n";
        cout << "3. Exit to Main Menu\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << RED << "Invalid input! Please enter a number.\n" << RESET;
            clearInput();
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string id;
            int qty;
            string type;

            cout << "Enter Box ID (e.g., BOX001): ";
            while (true)
            {
                cin >> id;
                if (regex_match(id, regex("^BOX\\d+$")))
                {
                    break;
                }
                else
                {
                    cout << RED << "Invalid ID! Must start with 'BOX' followed by digits (e.g., BOX001).\n" << RESET;
                    clearInput();
                    cout << "Enter Box ID: ";
                }
            }

            cout << "Choose the type:" << endl;
            for (int i = 0; i < typeCount; ++i)
            {
                cout << i + 1 << ". " << Type[i] << endl;
            }

            cout << "Enter choice (1-" << typeCount << "): ";
            while (!(cin >> typeChoice) || typeChoice < 1 || typeChoice > typeCount)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << RED << "Invalid choice. Please enter a number between 1 and " << typeCount << ": " << RESET;
            }

            selectedType = Type[typeChoice - 1];
            cout << "You selected: " << selectedType << endl;
            type = selectedType;

            cout << "Enter Quantity: ";
            while (!(cin >> qty) || qty <= 0)
            {
                cout << RED << "Invalid quantity! Must be a positive number.\n" << RESET;
                clearInput();
                cout << "Enter Quantity: ";
            }

            manager.packSupplyBox(id, type, qty);
            break;
        }

        case 2:
            manager.viewPackedSupplies();
            break;
        case 3:
            cout << GREEN << "Returning to main menu...\n" << RESET;
            break;
        default:
            cout << RED << "Invalid choice. Please try again.\n" << RESET;
        }

    }
    while (choice != 3);
}

//Yuke
const int MAX_VEHICLES = 100;

struct Vehicle
{
    string id;
    string status;
    string assignedEmergencyId = "";
};

class CircularQueue
{
private:
    Vehicle vehicles[MAX_VEHICLES];
    int front, rear, count;

public:
    CircularQueue()
    {
        front = 0;
        rear = -1;
        count = 0;
        loadFromFile();
    }

    int getFrontIndex() const
    {
        return front;
    }
    int getCount() const
    {
        return count;
    }
    Vehicle getVehicle(int index) const
    {
        return vehicles[index];
    }

    bool isFull()
    {
        return count == MAX_VEHICLES;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isDuplicateID(string id)
    {
        int idx = front;
        for (int i = 0; i < count; i++)
        {
            if (vehicles[idx].id == id) return true;
            idx = (idx + 1) % MAX_VEHICLES;
        }
        return false;
    }

    void updateVehicle(int index, const Vehicle& updatedVehicle)
    {
        if (index >= 0 && index < count)
        {
            vehicles[index] = updatedVehicle;
        }
    }

    Vehicle getFrontVehicle() const
    {
        if (!isEmpty())
        {
            return vehicles[front];
        }
        return Vehicle();
    }

    void rotate()
    {
        if (!isEmpty())
        {
            front = (front + 1) % MAX_VEHICLES;
            saveToFile();
        }
    }

    bool isEmpty() const
    {
        return count == 0;
    }

    void saveToFile()
    {
        ofstream outFile("vehicles.txt", ios::trunc); // Clear file before writing
        int idx = front;
        for (int i = 0; i < count; i++)
        {
            // Only write valid entries
            if (!vehicles[idx].id.empty())
            {
                outFile << vehicles[idx].id << ","
                        << vehicles[idx].status << ","
                        << vehicles[idx].assignedEmergencyId << "\n";
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }
        outFile.close();
    }


    void loadFromFile()
    {
        ifstream inFile("vehicles.txt");
        front = 0;
        rear = -1;
        count = 0;

        string line;
        unordered_set<string> existingIds; // Track existing IDs to prevent duplicates

        while (getline(inFile, line))
        {
            // Remove any trailing commas
            if (!line.empty() && line.back() == ',')
            {
                line.pop_back();
            }

            stringstream ss(line);
            string id, status, assignedEmergencyId;

            if (getline(ss, id, ',') && getline(ss, status, ','))
            {
                // assignedEmergencyId is optional
                getline(ss, assignedEmergencyId);

                // Trim whitespace from fields
                id.erase(remove(id.begin(), id.end(), ' '), id.end());
                status.erase(remove(status.begin(), status.end(), ' '), status.end());

                if (!id.empty())
                {
                    rear = (rear + 1) % MAX_VEHICLES;
                    vehicles[rear] = {id, status, assignedEmergencyId};
                    count++;
                }
            }
        }
        inFile.close();
    }

    void releaseVehiclesForEmergency(const string& emergencyId)
    {
        int idx = front;
        for (int i = 0; i < count; i++)
        {
            if (vehicles[idx].assignedEmergencyId == emergencyId)
            {
                vehicles[idx].status = "Available";
                vehicles[idx].assignedEmergencyId = "";
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }
        saveToFile();
    }


    void addVehicle(string id, string status)
    {
        if (isFull())
        {
            cout << RED << "Schedule is full. Cannot add more vehicles.\n" << RESET;
            return;
        }
        if (isDuplicateID(id))
        {
            cout << RED << "Duplicate vehicle ID. Please enter a unique ID.\n" << RESET;
            return;
        }
        rear = (rear + 1) % MAX_VEHICLES;
        vehicles[rear] = {id, status};
        count++;
        saveToFile();
        cout << GREEN << "Vehicle \"" << id << "\" added to schedule.\n" << RESET;
    }
    void displaySchedule()
    {
        if (isEmpty())
        {
            cout << RED << "No vehicles in schedule.\n" << RESET;
            return;
        }

        int availableCount = 0;
        int idx = front;
        // First count available vehicles
        for (int i = 0; i < count; i++)
        {
            if (vehicles[idx].status == "Available")
            {
                availableCount++;
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }

        if (availableCount == 0)
        {
            cout << RED << "No available vehicles.\n" << RESET;
            return;
        }

        cout << CYAN << "\n========== Vehicle Schedule ==========\n" << RESET;
        cout << "| No |  Vehicle ID  |    Status    |\n";
        cout << "=======================================\n";

        idx = front;
        int displayNum = 1;
        for (int i = 0; i < count; i++)
        {
            if (vehicles[idx].status == "Available")
            {
                cout << "| " << setw(2) << right << displayNum++ << " ";
                cout << "| " << setw(13) << left << vehicles[idx].id;
                cout << "| " << setw(13) << left << vehicles[idx].status<< "|\n";
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }
        cout << "========================================\n";
    }
};

void transportSchedulerMenu()
{
    CircularQueue transportQueue;
    int choice;

    do
    {
        cout << CYAN << "\n--- Transport Unit Scheduler ---\n" << RESET;
        cout << "1. Add Vehicle to Schedule\n";
        cout << "2. Display Vehicle Schedule\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << RED << "Invalid input! Please enter a number.\n" << RESET;
            clearInput();
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string id, type, status;

            cout << "Enter Vehicle ID: ";
            cin >> ws;
            getline(cin, id);
            while (id.empty())
            {
                cout << RED << "Vehicle ID cannot be empty. Re-enter: " << RESET;
                getline(cin, id);
            }

            int choice;
            do
            {
                cout << "Select Vehicle Status:\n";
                cout << "[1] Available\n";
                cout << "[2] Busy\n";
                cout << "Enter choice: ";
                cin >> choice;

                if (cin.fail() || (choice != 1 && choice != 2))
                {
                    cout << RED << "Invalid choice! Please enter 1 or 2.\n" << RESET;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            while (choice != 1 && choice != 2);

            cin.ignore(); // Clear leftover newline
            status = (choice == 1) ? "Available" : "Busy";


            // Normalize status
            status[0] = toupper(status[0]);
            for (int i = 1; i < status.length(); ++i)
                status[i] = tolower(status[i]);

            transportQueue.addVehicle(id,status);
            break;
        }

        case 2:
            transportQueue.displaySchedule();
            break;

        case 3:
            cout << GREEN << "Exiting Transport Scheduler...\n" << RESET;
            break;

        default:
            cout << RED << "Invalid choice.\n" << RESET;
        }
    }
    while (choice != 3);
}


//Kai Ying
// Data Options
const string SKILLS[] = { "Medical", "Logistics", "Rescue", "Shelter" };
const string AGES[] = { "Under 18", "18-30", "31-45", "46-60", "60+" };
const string GENDERS[] = { "Male", "Female", "Other" };
const string EXPERIENCES[] = { "No Experience", "<1 Year", "1-3 Years", "3+ Years" };
const string STATUS[] = { "Available", "Busy" };

const int MAX_VOLUNTEERS = 100;

struct Volunteer
{
    string name;
    string email;
    string phone;
    string skill;
    string ageRange;
    string gender;
    string availability;
    string experience;
    string status;
    string assignedEmergencyId = "";
};

class VolunteerQueue
{
private:
    Volunteer queue[MAX_VOLUNTEERS];
    int front, rear;

public:
    VolunteerQueue()
    {
        front = 0;
        rear = -1;
        loadFromFile();
    }

    bool isFull()
    {
        return rear == MAX_VOLUNTEERS - 1;
    }

    bool isEmpty()
    {
        return front > rear;
    }

    bool isDuplicatePhone(string phone)
    {
        for (int i = front; i <= rear; i++)
        {
            if (queue[i].phone == phone) return true;
        }
        return false;
    }

    int getCount() const
    {
        if (front > rear) return 0;
        return rear - front + 1;
    }

    Volunteer getVolunteerAt(int index) const
    {
        if (index >= 0 && index < getCount())
        {
            return queue[front + index];
        }
        return Volunteer();
    }

    void updateVolunteer(int index, const Volunteer& updatedVolunteer)
    {
        if (index >= 0 && index < getCount())
        {
            queue[front + index] = updatedVolunteer;
            saveToFile();
        }
    }


    void saveToFile()
    {
        ofstream outFile("volunteers.txt", ios::trunc); // Clear file before writing
        for (int i = front; i <= rear; i++)
        {
            // Ensure all fields have values
            if (!queue[i].phone.empty() && !queue[i].name.empty())
            {
                outFile << queue[i].name << ","
                        << queue[i].email << ","
                        << queue[i].phone << ","
                        << queue[i].skill << ","
                        << queue[i].ageRange << ","
                        << queue[i].gender << ","
                        << queue[i].experience << ","
                        << (!queue[i].status.empty() ? queue[i].status : "Available") << ","
                        << queue[i].assignedEmergencyId << "\n";
            }
        }
        outFile.close();
    }

    void loadFromFile()
    {
        ifstream inFile("volunteers.txt");
        front = 0;
        rear = -1;

        string line;
        unordered_set<string> existingPhones; // Track existing phones to prevent duplicates
        while (getline(inFile, line))
        {
            Volunteer v;
            stringstream ss(line);
            string field;

            // Use more robust parsing that handles missing fields
            try
            {
                getline(ss, v.name, ',');
                getline(ss, v.email, ',');
                getline(ss, v.phone, ',');
                getline(ss, v.skill, ',');
                getline(ss, v.ageRange, ',');
                getline(ss, v.gender, ',');
                getline(ss, v.experience, ',');
                getline(ss, v.status, ',');
                getline(ss, v.assignedEmergencyId);

                // Skip if phone is empty or duplicate
                if (v.phone.empty() || existingPhones.count(v.phone))
                {
                    continue;
                }

                // Set default status if empty
                if (v.status.empty())
                {
                    v.status = "Available";
                }

                existingPhones.insert(v.phone);
                queue[++rear] = v;
            }
            catch (...)
            {
                cout << "Skipping malformed volunteer record: " << line << endl;
                continue;
            }
        }
        inFile.close();
    }

    void releaseVolunteersForEmergency(const string& emergencyId)
    {
        for (int i = front; i <= rear; i++)
        {
            if (queue[i].assignedEmergencyId == emergencyId)
            {
                queue[i].status = "Available";
                queue[i].assignedEmergencyId = "";
            }
        }
        saveToFile();
    }




    void enqueue(Volunteer v)
    {
        if (isFull())
        {
            cout << RED << "Volunteer queue is full.\n" << RESET;
            return;
        }
        if (isDuplicatePhone(v.phone))
        {
            cout << RED << "Duplicate phone number. Each volunteer must have a unique contact." << RESET;
            return;
        }
        queue[++rear] = v;
        saveToFile();
        cout << GREEN << "Volunteer \"" << v.name << "\" registered successfully.\n" << RESET;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << RED << "No registered volunteers.\n" << RESET;
            return;
        }

        int availableCount = 0;
        // First count available volunteers
        for (int i = front; i <= rear; i++)
        {
            if (queue[i].status == "Available")
            {
                availableCount++;
            }
        }

        if (availableCount == 0)
        {
            cout << RED << "No available volunteers.\n" << RESET;
            return;
        }

        cout << CYAN << "\n=== Available Volunteers (Total: " << availableCount << ") ===\n" << RESET;
        cout << "========================================================================================================================================\n";
        cout << "| No |        Name         |         Email         |    Phone     |    Skill    |  Age Range  |  Gender  | Experience     | Status     |\n";
        cout << "=========================================================================================================================================\n";

        int displayNum = 1;
        for (int i = front; i <= rear; i++)
        {
            if (queue[i].status == "Available")
            {
                cout << "| " << setw(2) << displayNum++ << " ";
                cout << "| " << setw(20) << left << queue[i].name;
                cout << "| " << setw(22) << left << queue[i].email;
                cout << "| " << setw(13) << left << queue[i].phone;
                cout << "| " << setw(12) << left << queue[i].skill;
                cout << "| " << setw(12) << left << queue[i].ageRange;
                cout << "| " << setw(9) << left << queue[i].gender;
                cout << "| " << setw(15) << left << queue[i].experience;
                cout << "| " << setw(11) << left << queue[i].status << "|\n";
            }
        }

        cout << "========================================================================================================================================\n";
    }
};

string selectFromOptions(const string title, const string options[], int size)
{
    cout << CYAN << title << RESET << "\n";
    for (int i = 0; i < size; i++)
    {
        cout << "  [" << i + 1 << "] " << options[i] << "\n";
    }
    int choice;
    cout << "Enter your choice (1-" << size << "): ";
    cin >> choice;
    cin.ignore();
    if (choice >= 1 && choice <= size)
    {
        return options[choice - 1];
    }
    else
    {
        cout << RED << "Invalid input. Defaulting to Unknown.\n" << RESET;
        return "Unknown";
    }
}

bool isValidEmail(const string& email)
{
    return email.find('@') != string::npos && email.find('.') != string::npos;
}

bool isValidPhone(const string& phone)
{
    for (char c : phone)
    {
        if (!isdigit(c)) return false;
    }
    return phone.length() >= 10;
}

void volunteerMenu()
{
    VolunteerQueue vQueue;
    int choice;

    do
    {
        cout << CYAN << "\n==== Volunteer Operations Officer Menu ====\n" << RESET;
        cout << "1. Register Volunteer\n";
        cout << "2. Show List of Registered Volunteers\n";
        cout << "3. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
        {
            Volunteer v;

            cout << "Enter Full Name: ";
            getline(cin, v.name);

            // Validate Email
            do
            {
                cout << "Enter Email: ";
                getline(cin, v.email);
                if (!isValidEmail(v.email))
                    cout << RED << "Invalid email format. Please try again.\n" << RESET;
            }
            while (!isValidEmail(v.email));

            // Validate Phone
            do
            {
                cout << "Enter Phone Number (numbers only): ";
                getline(cin, v.phone);
                if (!isValidPhone(v.phone))
                    cout << RED << "Invalid phone number. Must be numeric and at least 10 digits.\n" << RESET;
            }
            while (!isValidPhone(v.phone));

            // Select Attributes
            v.skill = selectFromOptions("Select Skill Area:", SKILLS, 4);
            v.ageRange = selectFromOptions("Select Age Range:", AGES, 5);
            v.gender = selectFromOptions("Select Gender:", GENDERS, 3);
            v.experience = selectFromOptions("Select Experience Level:", EXPERIENCES, 4);
            v.status = selectFromOptions("Select Availability Status:", STATUS, 2);

            // Enqueue Volunteer
            vQueue.enqueue(v);
            break;
        }

        case 2:
            vQueue.display();
            break;

        case 3:
            cout << GREEN << "Returning to Main Menu...\n" << RESET;
            break;

        default:
            cout << RED << "Invalid choice. Try again.\n" << RESET;
        }

    }
    while (choice != 3);
}


//Ching Ying
const string EMERGENCY_TYPES[] = { "Medical", "Logistics", "Rescue", "Shelter" };
const string SUPPLY_TYPES[] = { "Medical", "BasicNeeds", "Tools", "Building Materials" };
const string STATUS_OPTIONS[] = { "Pending", "Approved", "Resolved" };

struct EmergencyRequest
{
    string id;
    string location;
    string type;
    int urgency;
    string requiredSupplies;
    int numVolunteers;
    int numVehicles;
    string status;

    bool operator>(const EmergencyRequest& other) const
    {
        return urgency > other.urgency;
    }

    void resolve()
    {
        status = "Resolved";
        VolunteerQueue().releaseVolunteersForEmergency(id);
        CircularQueue().releaseVehiclesForEmergency(id);
        SupplyBaseManager().releaseSuppliesForEmergency(type);
    }
};

bool isDuplicateID(EmergencyRequest* pq, int size, const string& id)
{
    for (int i = 0; i < size; ++i)
    {
        if (pq[i].id == id) return true;
    }
    return false;
}

void resizeQueue(EmergencyRequest*& pq, int& capacity)
{
    int newCapacity = capacity * 2;
    EmergencyRequest* newArray = new EmergencyRequest[newCapacity];
    for (int i = 0; i < capacity; ++i)
    {
        newArray[i] = pq[i];
    }
    delete[] pq;
    pq = newArray;
    capacity = newCapacity;
}

string selectFromOptionsE(const string& prompt, const string options[], int count)
{
    int choice;
    cout << prompt << endl;
    for (int i = 0; i < count; ++i)
    {
        cout << "  " << (i + 1) << ". " << options[i] << endl;
    }
    cout << "Enter your choice (1-" << count << "): ";
    while (!(cin >> choice) || choice < 1 || choice > count)
    {
        cout << "Invalid choice. Try again: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(); // clear newline
    return options[choice - 1];
}

void saveToFile(EmergencyRequest* pq, int size)
{
    ofstream outFile("emergency_requests.txt");
    for (int i = 0; i < size; ++i)
    {
        outFile << pq[i].id << ","
                << pq[i].location << ","
                << pq[i].type << ","
                << pq[i].urgency << ","
                << pq[i].requiredSupplies << ","
                << pq[i].numVolunteers << ","
                << pq[i].numVehicles << ","
                << pq[i].status << "\n";
    }
    outFile.close();
}

void loadFromFile(EmergencyRequest*& pq, int& size, int& capacity)
{
    ifstream inFile("emergency_requests.txt");
    size = 0;
    unordered_set<string> existingIds; // Track existing IDs

    string line;
    while (getline(inFile, line))
    {
        if (size >= capacity) resizeQueue(pq, capacity);

        stringstream ss(line);
        EmergencyRequest req;
        string temp;

        if (getline(ss, req.id, ',') &&
                getline(ss, req.location, ',') &&
                getline(ss, req.type, ',') &&
                getline(ss, temp, ',') &&
                getline(ss, req.requiredSupplies, ',') &&
                getline(ss, temp, ',') &&
                getline(ss, temp, ',') &&
                getline(ss, req.status))
        {
            // Handle legacy files that don't have numVehicles
            try
            {
                req.urgency = stoi(temp);
                req.numVolunteers = stoi(temp);
                req.numVehicles = 1; // Default to 1 if not in file
            }
            catch (...)
            {
                cout << "Skipping invalid data in line: " << line << endl;
                continue;
            }

            // Skip duplicates
            if (existingIds.find(req.id) != existingIds.end())
            {
                continue;
            }

            existingIds.insert(req.id);
            try
            {
                req.urgency = stoi(temp);
                req.numVolunteers = stoi(temp);

                // Insert in sorted order by urgency
                int i = size - 1;
                while (i >= 0 && pq[i].urgency < req.urgency)
                {
                    pq[i + 1] = pq[i];
                    i--;
                }
                pq[i + 1] = req;
                size++;
            }
            catch (...)
            {
                cout << "Skipping invalid data in line: " << line << endl;
            }
        }
    }
    inFile.close();
}

void logEmergencyRequest(EmergencyRequest*& pq, int& size, int& capacity)
{
    if (size >= capacity) resizeQueue(pq, capacity);

    EmergencyRequest newReq;

    cout << "Enter Unique Request ID: ";
    cin >> ws;
    getline(cin, newReq.id);
    while (newReq.id.empty() || isDuplicateID(pq, size, newReq.id))
    {
        cout << "Invalid or duplicate ID. Enter again: ";
        getline(cin, newReq.id);
    }

    cout << "Enter Location: ";
    getline(cin, newReq.location);
    while (newReq.location.empty())
    {
        cout << "Location cannot be empty. Enter again: ";
        getline(cin, newReq.location);
    }

    newReq.type = selectFromOptionsE("Select Emergency Type:", EMERGENCY_TYPES, 4);

    cout << "Enter Urgency Level (1-10): ";
    while (!(cin >> newReq.urgency) || newReq.urgency < 1 || newReq.urgency > 10)
    {
        cout << "Invalid urgency! Must be between 1 and 10: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();

    newReq.requiredSupplies = selectFromOptionsE("Select Required Supplies:", SUPPLY_TYPES, 4);

    cout << "Enter number of volunteers required: ";
    while (!(cin >> newReq.numVolunteers) || newReq.numVolunteers <= 0)
    {
        cout << "Invalid number. Enter a positive integer: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    newReq.numVehicles = 1; // Always assign just 1 vehicle
    cin.ignore();

    newReq.status = "Pending";

    int i = size - 1;
    while (i >= 0 && pq[i].urgency < newReq.urgency)
    {
        pq[i + 1] = pq[i];
        i--;
    }
    pq[i + 1] = newReq;
    size++;

    saveToFile(pq, size);
    cout << "Request logged successfully.\n";
}

void viewPendingRequests(EmergencyRequest*& pq, int size)
{
    int count = 0;
    // First count how many pending/approved requests we have
    for (int i = 0; i < size; ++i)
    {
        if (pq[i].status == "Pending" || pq[i].status == "Approved")
        {
            count++;
        }
    }

    if (count == 0)
    {
        cout << "No pending or approved emergency requests.\n";
        return;
    }

    cout << "\n=== Pending/Approved Emergency Requests (Total: " << count << ") ===\n";
    cout << "=========================================================================================================================================\n";
    cout << "| No  | ID        | Location           | Type            | Urgency | Supplies Required     | Volunteers | Num of Vehicle | Status       |\n";
    cout << "=========================================================================================================================================\n";

    int displayNum = 1;
    for (int i = 0; i < size; ++i)
    {
        if (pq[i].status == "Pending" || pq[i].status == "Approved")
        {
            cout << "| " << setw(4) << displayNum++
                 << "| " << setw(9) << pq[i].id
                 << " | " << setw(18) << pq[i].location
                 << " | " << setw(15) << pq[i].type
                 << " | " << setw(7) << pq[i].urgency
                 << " | " << setw(21) << pq[i].requiredSupplies
                 << " | " << setw(14) << pq[i].numVolunteers
                 << " | " <<setw(10) <<pq[i].numVehicles
                 << " | " << setw(12) << pq[i].status
                 << " |\n";
        }
    }

    cout << "=========================================================================================================================================\n";
}

class EmergencyResponseSystem;

void emergencyRequestMenu()
{
    EmergencyRequest* pq = new EmergencyRequest[10];
    int size = 0;
    int capacity = 10;
    loadFromFile(pq, size, capacity);
    int choice;

    do
    {
        cout << "\n=== Emergency Request Coordinator ===\n";
        cout << "1. Log Emergency Request\n";
        cout << "2. View Pending Requests\n";
        cout << "3. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            logEmergencyRequest(pq, size, capacity);
            break;
        case 2:
            viewPendingRequests(pq, size);
            break;
        case 3:
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
    while (choice != 3);

    delete[] pq;
}




//EmergencyRequestCoordinator
class EmergencyQueue
{
private:
    EmergencyRequest requests[100];
    int count;

public:
    void loadFromFile()
    {
        ifstream inFile("emergency_requests.txt");
        count = 0;
        string line;

        while (getline(inFile, line) && count < 100)
        {
            stringstream ss(line);
            EmergencyRequest req;

            getline(ss, req.id, ',');
            getline(ss, req.location, ',');
            getline(ss, req.type, ',');

            string temp;
            getline(ss, temp, ',');
            req.urgency = stoi(temp);

            getline(ss, req.requiredSupplies, ',');

            getline(ss, temp, ',');
            req.numVolunteers = stoi(temp);

            getline(ss, temp, ',');
            req.numVehicles = stoi(temp);

            getline(ss, req.status);

            requests[count++] = req;
        }
        inFile.close();
    }

    void saveToFile()
    {
        ofstream outFile("emergency_requests.txt");
        for (int i = 0; i < count; i++)
        {
            outFile << requests[i].id << ","
                    << requests[i].location << ","
                    << requests[i].type << ","
                    << requests[i].urgency << ","
                    << requests[i].requiredSupplies << ","
                    << requests[i].numVolunteers << ","
                    << requests[i].numVehicles<< ","
                    << requests[i].status << "\n";
        }
        outFile.close();
    }

    EmergencyRequest getEmergencyById(const string& id)
    {
        for (int i = 0; i < count; i++)
        {
            if (requests[i].id == id)
            {
                return requests[i];
            }
        }
        return EmergencyRequest();
    }

    void updateEmergencyStatus(const string& id, const string& status)
    {
        for (int i = 0; i < count; i++)
        {
            if (requests[i].id == id)
            {
                requests[i].status = status;
                saveToFile();
                return;
            }
        }
    }
};

// Emergency Response System
class EmergencyResponseSystem
{
private:
    VolunteerQueue volunteerQueue;
    CircularQueue vehicleQueue;
    SupplyBaseManager supplyManager;
    EmergencyQueue emergencyQueue;

    // Load emergency requests from file
    EmergencyRequest* loadEmergencyRequests(int& size)
    {
        ifstream inFile("emergency_requests.txt");
        EmergencyRequest* requests = new EmergencyRequest[100];
        size = 0;
        string line;

        while (getline(inFile, line))
        {
            stringstream ss(line);
            string id, location, type, urgencyStr, requiredSupplies, numVolStr,numVehicle, status;

            getline(ss, id, ',');
            getline(ss, location, ',');
            getline(ss, type, ',');
            getline(ss, urgencyStr, ',');
            getline(ss, requiredSupplies, ',');
            getline(ss, numVolStr, ',');
            getline(ss, numVehicle, ',');
            getline(ss, status);

            requests[size].id = id;
            requests[size].location = location;
            requests[size].type = type;
            requests[size].urgency = stoi(urgencyStr);
            requests[size].requiredSupplies = requiredSupplies;
            requests[size].numVolunteers = stoi(numVolStr);
            requests[size].numVehicles=stoi(numVehicle);
            requests[size].status = status;

            cout << "DEBUG: Loaded [" << requests[size].status << "] for request ID: " << requests[size].id << endl;
            size++;
        }

        inFile.close();
        return requests;
    }


    SupplyBox findSupplyByType(const string& type)
    {
        SupplyBaseManager sbm;
        sbm.loadFromFile();

        for (int i = 0; i < sbm.getCount(); i++)
        {
            SupplyBox box = sbm.getBoxAt(i);
            if (box.type == type && box.quantity > 0)
            {
                return box;
            }
        }
        return SupplyBox{"-1", "", 0};
    }

    Volunteer findVolunteerBySkillWithAssignment(const string& skill, const string& emergencyId)
    {
        VolunteerQueue vq;
        vq.loadFromFile();

        for (int i = 0; i < vq.getCount(); i++)
        {
            Volunteer v = vq.getVolunteerAt(i);
            if (v.skill == skill && v.status == "Available")
            {
                v.status = "Busy";
                v.assignedEmergencyId = emergencyId;
                vq.updateVolunteer(i, v);
                vq.saveToFile();

                cout << GREEN << "Assigned volunteer: " << v.name
                     << " (" << v.skill << ") to Emergency ID: " << emergencyId << RESET << endl;
                return v;
            }
        }

        cout << RED << "No available volunteer with skill " << skill << " found!" << RESET << endl;
        return Volunteer();
    }

    Vehicle getNextAvailableVehicle(const string& emergencyId)
    {
        CircularQueue cq;
        cq.loadFromFile();

        int idx = cq.getFrontIndex();
        for (int i = 0; i < cq.getCount(); i++)
        {
            Vehicle vehicle = cq.getVehicle(idx);
            if (vehicle.status == "Available")
            {
                vehicle.status = "Busy";
                vehicle.assignedEmergencyId = emergencyId;
                cq.updateVehicle(idx, vehicle);
                cq.saveToFile();

                cout << GREEN << "Assigned Vehicle: " << vehicle.id
                     << " to Emergency ID: " << emergencyId << RESET << endl;
                return vehicle;
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }

        cout << RED << "No available vehicles found!" << RESET << endl;
        return Vehicle();
    }

public:
    void processMostCriticalRequest()
    {
        int requestCount = 0;
        EmergencyRequest* requests = loadEmergencyRequests(requestCount);

        if (requestCount == 0)
        {
            cout << RED << "No emergency requests available!" << RESET << endl;
            delete[] requests;
            return;
        }

        // Find the most urgent PENDING request
        EmergencyRequest mostUrgent;
        bool foundPending = false;

        for (int i = 0; i < requestCount; i++)
        {
            if (requests[i].status == "Pending" &&
                    (!foundPending || requests[i].urgency < mostUrgent.urgency))
            {
                mostUrgent = requests[i];
                foundPending = true;
            }
        }

        if (!foundPending)
        {
            cout << RED << "No pending emergency requests!" << RESET << endl;
            delete[] requests;
            return;
        }

        cout << YELLOW << "\nProcessing Most Critical Request:" << RESET << endl;
        cout << "Request ID: " << mostUrgent.id << endl;
        cout << "Location: " << mostUrgent.location << endl;
        cout << "Type: " << mostUrgent.type << endl;
        cout << "Urgency: " << mostUrgent.urgency << "/10\n";

        callEmergency(mostUrgent.id);

        delete[] requests;
    }




    void callEmergency(const string& emergencyId)
    {
        EmergencyQueue eq;
        eq.loadFromFile();
        EmergencyRequest emergency = eq.getEmergencyById(emergencyId);

        if (emergency.id == "" || emergency.status != "Pending")
        {
            cout << RED << "Emergency not found or not in Pending state!" << RESET << endl;
            return;
        }

        // Check resources before approving
        bool canApprove = true;

        // Check volunteers
        int availableVolunteers = 0;
        VolunteerQueue vq;
        vq.loadFromFile();
        for (int i = 0; i < vq.getCount(); i++)
        {
            Volunteer v = vq.getVolunteerAt(i);
            if (v.skill == emergency.type && v.status == "Available")
            {
                availableVolunteers++;
            }
        }
        if (availableVolunteers < emergency.numVolunteers)
        {
            cout << RED << "Not enough volunteers available! Needed: "
                 << emergency.numVolunteers << ", Available: " << availableVolunteers << RESET << endl;
            canApprove = false;
        }

        // Check vehicles
        int availableVehicles = 0;
        CircularQueue cq;
        cq.loadFromFile();
        int idx = cq.getFrontIndex();
        for (int i = 0; i < cq.getCount(); i++)
        {
            Vehicle vehicle = cq.getVehicle(idx);
            if (vehicle.status == "Available")
            {
                availableVehicles++;
            }
            idx = (idx + 1) % MAX_VEHICLES;
        }
        if (availableVehicles < 1)
        {
            cout << RED << "Not enough vehicles available!" << RESET << endl;
            canApprove = false;
        }

        // Check supplies
        SupplyBaseManager sbm;
        sbm.loadFromFile();
        bool supplyFound = false;
        for (int i = 0; i <= sbm.getCount(); i++)
        {
            SupplyBox box = sbm.getBoxAt(i);
            if (box.type == emergency.requiredSupplies && box.quantity > 0)
            {
                supplyFound = true;
                break;
            }
        }
        if (!supplyFound)
        {
            cout << RED << "No supplies of type " << emergency.requiredSupplies << " available!" << RESET << endl;
            canApprove = false;
        }

        if (!canApprove)
        {
            cout << RED << "Cannot approve emergency " << emergencyId
                 << " due to insufficient resources!" << RESET << endl;
            return;
        }
        eq.updateEmergencyStatus(emergencyId, "Approved");

        for (int i = 0; i < emergency.numVolunteers; ++i)
        {
            Volunteer v = findVolunteerBySkillWithAssignment(emergency.type, emergencyId);
        }

        Vehicle ve = getNextAvailableVehicle(emergencyId);

        sbm.releaseSuppliesForEmergency(emergency.requiredSupplies);

        cout << GREEN << "Emergency " << emergencyId << " has been approved with "
             << emergency.numVolunteers << " volunteers and 1 vehicle." << RESET << endl;
    }



    void resolveEmergency(const string& emergencyId)
    {
        EmergencyQueue eq;
        eq.loadFromFile();

        EmergencyRequest emergency = eq.getEmergencyById(emergencyId);
        if (emergency.id == "")
        {
            cout << RED << "Emergency not found!" << RESET << endl;
            return;
        }

        eq.updateEmergencyStatus(emergencyId, "Resolved");

        // Release volunteers
        VolunteerQueue vq;
        vq.loadFromFile();
        vq.releaseVolunteersForEmergency(emergencyId);

        // Release vehicles
        CircularQueue cq;
        cq.loadFromFile();
        cq.releaseVehiclesForEmergency(emergencyId);

        // Release supplies
        SupplyBaseManager sbm;
        sbm.loadFromFile();
        sbm.releaseSuppliesForEmergency(emergency.type);

        cout << GREEN << "Emergency " << emergencyId << " marked as Resolved and all resources released." << RESET << endl;
    }
};

int main()
{
    int mainChoice;
    EmergencyResponseSystem emergencySystem;

    do
    {
        cout << "\n\033[1;36m==== Disaster Relief Logistics Management System ====\033[0m\n";
        cout << "[1] Register/Manage Resources\n";
        cout << "[2] Emergency Call Processing\n";
        cout << "[3] Change Emergency Status\n";
        cout << "[4] Exit\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;
        cin.ignore();

        switch (mainChoice)
        {
        case 1:
        {
            int subChoice;
            do
            {
                cout << "\n\033[1;36m==== Resource Management ====\033[0m\n";
                cout << "[1] Supply Base Manager\n";
                cout << "[2] Volunteer Operations Officer\n";
                cout << "[3] Emergency Request Coordinator\n";
                cout << "[4] Transport Unit Scheduler\n";
                cout << "[5] Return to Main Menu\n";
                cout << "Enter your choice: ";
                cin >> subChoice;
                cin.ignore();

                switch (subChoice)
                {
                case 1:
                    supplyBaseMenu();
                    break;
                case 2:
                    volunteerMenu();
                    break;
                case 3:
                    emergencyRequestMenu();
                    break;
                case 4:
                    transportSchedulerMenu();
                    break;
                case 5:
                    break;
                default:
                    cout << RED << "Invalid option.\n" << RESET;
                }
            }
            while (subChoice != 5);
            break;
        }

        case 2:
            emergencySystem.processMostCriticalRequest();
            break;

        case 3:
        {
            string emergencyId;
            cout << "Enter the ID you wanted to be resolved: ";
            cin >> emergencyId;
            emergencySystem.resolveEmergency(emergencyId);
            break;
        }

        case 4:
            cout << GREEN << "Exiting... Thank you!\n" << RESET;
            break;

        default:
            cout << RED << "Invalid option.\n" << RESET;
        }

    }
    while (mainChoice != 4);

    return 0;
}
