#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    string name;
    string category;
    string description;
    string location;
    string date;
};

void addItem(string filename) {
    ofstream file(filename, ios::app);
    Item item;
    cout << "\nEnter Item ID: ";
    cin >> item.id;
    cin.ignore();
    cout << "Enter Item Name: ";
    getline(cin, item.name);
    cout << "Enter Category: ";
    getline(cin, item.category);
    cout << "Enter Description: ";
    getline(cin, item.description);
    cout << "Enter Location: ";
    getline(cin, item.location);
    cout << "Enter Date (DD-MM-YYYY): ";
    getline(cin, item.date);

    file << item.id << "|" << item.name << "|" << item.category << "|"
         << item.description << "|" << item.location << "|" << item.date << endl;

    cout << "\nItem record added successfully!\n";
    file.close();
}

void viewItems(string filename) {
    ifstream file(filename);
    if (!file) {
        cout << "\nNo records found!\n";
        return;
    }

    string line;
    cout << "\n-----------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(15) << "Name" << setw(15)
         << "Category" << setw(20) << "Location" << setw(15) << "Date" << endl;
    cout << "-----------------------------------------------\n";

    while (getline(file, line)) {
        if (line.empty()) continue; // skip blank lines

        string data[6];
        size_t pos = 0;
        int i = 0;
        string temp = line;

        while ((pos = temp.find("|")) != string::npos && i < 5) {
            data[i++] = temp.substr(0, pos);
            temp.erase(0, pos + 1);
        }
        data[i] = temp; // remaining part

        cout << left << setw(10) << data[0]
             << setw(15) << data[1]
             << setw(15) << data[2]
             << setw(20) << data[4]
             << setw(15) << data[5] << endl;
    }

    cout << "-----------------------------------------------\n";
    file.close();
}

void searchMatch() {
    ifstream lostFile("lost.txt");
    ifstream foundFile("found.txt");
    if (!lostFile || !foundFile) {
        cout << "\nLost or Found records missing!\n";
        return;
    }

    string lostLine, foundLine;
    cout << "\nPossible Matches:\n";
    cout << "-----------------------------------------------\n";

    while (getline(lostFile, lostLine)) {
        if (lostLine.empty()) continue;

        string lostData[6];
        int i = 0;
        size_t pos;
        string temp = lostLine;
        while ((pos = temp.find("|")) != string::npos && i < 5) {
            lostData[i++] = temp.substr(0, pos);
            temp.erase(0, pos + 1);
        }
        lostData[i] = temp;

        foundFile.clear();
        foundFile.seekg(0);

        while (getline(foundFile, foundLine)) {
            if (foundLine.empty()) continue;

            string foundData[6];
            int j = 0;
            temp = foundLine;
            while ((pos = temp.find("|")) != string::npos && j < 5) {
                foundData[j++] = temp.substr(0, pos);
                temp.erase(0, pos + 1);
            }
            foundData[j] = temp;

            if (lostData[2] == foundData[2]) {
                cout << "Lost Item: " << lostData[1] << " (" << lostData[2]
                     << ") | Found Item: " << foundData[1]
                     << " at " << foundData[4] << endl;
            }
        }
    }

    cout << "-----------------------------------------------\n";
    lostFile.close();
    foundFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n====== Lost and Found Item Management ======\n";
        cout << "1. Add Lost Item\n";
        cout << "2. Add Found Item\n";
        cout << "3. View Lost Items\n";
        cout << "4. View Found Items\n";
        cout << "5. Search Matched Items\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addItem("lost.txt"); break;
            case 2: addItem("found.txt"); break;
            case 3: viewItems("lost.txt"); break;
            case 4: viewItems("found.txt"); break;
            case 5: searchMatch(); break;
            case 6: cout << "\nExiting program...\n"; break;
            default: cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
