#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

const string FILE_NAME = "cases.txt";

struct CaseRecord {
    string id;
    string type;
    string date;
    string location;
    string description;
    string officer;
    string status;
};


string getInput(string message) {
    string input;
    
    while (true) {
        cout << message;
        getline(cin, input);

        if(input == "exit") {
        cout << "Exiting the program.\n";
        exit(0);
        }

        if (input == "") {
            cout << "Value cannot be empty.\n";
        } else if (input.find('|') != string::npos) {
            cout << "The '|' character is not allowed.\n";
        } else {
            return input;
        }
    }
}


int findCase(vector<CaseRecord> records, string id) {
    for (int i = 0; i < (int)records.size(); i++) {
        if (records[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printCase(CaseRecord r) {
    cout << "ID:          " << r.id << "\n";
    cout << "Type:        " << r.type << "\n";
    cout << "Date:        " << r.date << "\n";
    cout << "Location:    " << r.location << "\n";
    cout << "Description: " << r.description << "\n";
    cout << "Officer:     " << r.officer << "\n";
    cout << "Status:      " << r.status << "\n";
}


vector<CaseRecord> loadCases() {
    vector<CaseRecord> records;
    ifstream file(FILE_NAME);
    CaseRecord r;


    while (getline(file, r.id, '|')) {
        getline(file, r.type, '|');
        getline(file, r.date, '|');
        getline(file, r.location, '|');
        getline(file, r.description, '|');
        getline(file, r.officer, '|');
        getline(file, r.status);
        records.push_back(r);
    }
    return records;
}

void saveCases(vector<CaseRecord> records) {
    ofstream file(FILE_NAME);
    if (!file) {
        cout << "Error: could not save the file.\n";
        return;
    }
    for (int i = 0; i < (int)records.size(); i++) {
        CaseRecord r = records[i];
        file << r.id << "|" << r.type << "|" << r.date << "|"
             << r.location << "|" << r.description << "|"
             << r.officer << "|" << r.status << "\n";
    }
}


void addCase(vector<CaseRecord>& records) {
    CaseRecord r;
    r.id = getInput("Case ID: ");
    if (r.id == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    if (findCase(records, r.id) != -1) {
        cout << "A case with this ID already exists.\n";
        return;
    }

    r.type = getInput("Case type: ");
    if (r.type == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    r.date = getInput("Date (YYYY-MM-DD): ");
    if (r.date == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    r.location = getInput("Location: ");
    if (r.location == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    r.description = getInput("Short description: ");
    if (r.description == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    r.officer = getInput("Assigned officer: ");
    if (r.officer == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }

    r.status = getInput("Status (Open/Under Investigation/Closed): ");
    if (r.status == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }


    records.push_back(r);
    saveCases(records);
    cout << "Case added.\n";
}

void displayCases(vector<CaseRecord> records) {
    if (records.size() == 0) {
        cout << "No cases recorded yet.\n";
        return;
    }
    cout << "\n=== All Cases (" << records.size() << ") ===\n";
    for (int i = 0; i < (int)records.size(); i++) {
        printCase(records[i]);
        cout << "------------------------\n";
    }
}

void searchCase(vector<CaseRecord> records) {
    string id = getInput("Enter case ID to search: ");
    if (id == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }
    int position = findCase(records, id);

    if (position == -1) {
        cout << "Case not found.\n";
    } else {
        printCase(records[position]);
    }
}

void updateCase(vector<CaseRecord>& records) {
    string id = getInput("Enter case ID to update: ");
    if (id == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }
    int position = findCase(records, id);

    if (position == -1) {
        cout << "Case not found.\n";
        return;
    }

    cout << "Current record:\n";
    printCase(records[position]);
       while (true) {
        string updateAtribut = getInput("Enter the attribute (id,type,etc...) ");

        if (updateAtribut == "Menu") {
            cout << "Returning to menu.\n";
            return; 
        } else if (updateAtribut == "id") {
            cout<< "you Cannot edit the ID of a case\n";
            continue;
        } else if (updateAtribut == "type") {
            string value = getInput("New type: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].type = value;
            break;
        } else if (updateAtribut == "date") {
            string value = getInput("New date: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].date = value;
            break;
        } else if (updateAtribut == "location") {
            string value = getInput("New location: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].location = value;
            break;
        } else if (updateAtribut == "description") {
            string value = getInput("New description: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].description = value;
            break;
        } else if (updateAtribut == "officer") {
            string value = getInput("New assigned officer: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].officer = value;
            break;
        } else if (updateAtribut == "status") {
            string value = getInput("New status: ");
            if (value == "Menu") {
                cout << "Returning to menu.\n";
                return;
            }
            records[position].status = value;
            break;
        } else {
            cout << "Invalid attribute. Please try again.\n";
        }
    }

    saveCases(records);
    cout << "Case updated.\n";
}

void removeCase(vector<CaseRecord>& records) {
    string id = getInput("Enter case ID to remove: ");
    if (id == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }
    int position = findCase(records, id);

    if (position == -1) {
        cout << "Case not found.\n";
        return;
    }

    string answer = getInput("Really remove this case? (y/n): ");
    if (answer == "Menu") {
        cout << "Returning to menu.\n";
        return;
    }
    if (answer == "y" || answer == "Y") {
        records.erase(records.begin() + position);
        saveCases(records);
        cout << "Case removed.\n";
    } else {
        cout << "Cancelled.\n";
    }
}

void summaryReport(vector<CaseRecord> records) {
    int open = 0;
    int investigating = 0;
    int closed = 0;
    int other = 0;

    for (int i = 0; i < (int)records.size(); i++) {
        if (records[i].status == "Open") {
            open++;
        } else if (records[i].status == "Under Investigation") {
            investigating++;
        } else if (records[i].status == "Closed") {
            closed++;
        } else {
            other++;
        }
    }

    cout << "\n=== Summary Report ===\n";
    cout << "Total cases:         " << records.size() << "\n";
    cout << "Open:                " << open << "\n";
    cout << "Under Investigation: " << investigating << "\n";
    cout << "Closed:              " << closed << "\n";
    cout << "Other:               " << other << "\n";
}

void showMenu() {
    cout << "\n===== Crime Case Records =====\n";
    cout << "1. Add a case\n";
    cout << "2. Display all cases\n";
    cout << "3. Search for a case\n";
    cout << "4. Update a case\n";
    cout << "5. Remove a case\n";
    cout << "6. Summary report\n";
    cout << "7. Exit\n";
    cout << "Type 'exit' at any prompt to quit the program immediately.\n";
    cout << "Type 'Menu' at any prompt to return to the main menu.\n";
    cout << "===============================\n";
}


int main() {
    vector<CaseRecord> records = loadCases();
    string choice = "";

    while (choice != "7") {
        showMenu();
        choice = getInput("Choice: ");

        if (choice == "1") {
            addCase(records);
        } else if (choice == "2") {
            displayCases(records);
        } else if (choice == "3") {
            searchCase(records);
        } else if (choice == "4") {
            updateCase(records);
        } else if (choice == "5") {
            removeCase(records);
        } else if (choice == "6") {
            summaryReport(records);
        } else if (choice == "7") {
            cout << "Goodbye!\n";
        } else {
            cout << "Invalid choice. Enter a number from 1 to 7.\n";
        }
    }
    return 0;
}