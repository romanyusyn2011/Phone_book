#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Abonent {
private:
    string name;
    string phone;

public:
    Abonent() : name(""), phone("") {}
    Abonent(string n, string p) : name(n), phone(p) {}

    string GetName() const { return name; }
    string GetPhone() const { return phone; }

    void Show() const {
        cout << "Name: " << name << ", Phone: " << phone << endl;
    }

    void SaveToFile(ofstream& out) const {
        if (out.is_open()) {
            out << name << "\n" << phone << "\n";
        }
    }

    void LoadFromFile(ifstream& in) {
        if (in.is_open()) {
            getline(in, name);
            getline(in, phone);
        }
    }
};

class PhoneBook {
private:
    Abonent* abonents;
    int countAbonent;

public:
    PhoneBook() : abonents(nullptr), countAbonent(0) {}

    ~PhoneBook() {
        delete[] abonents;
    }

    void Add(const Abonent& a) {
        Abonent* temp = new Abonent[countAbonent + 1];
        for (int i = 0; i < countAbonent; i++) {
            temp[i] = abonents[i];
        }
        temp[countAbonent] = a;

        delete[] abonents;
        abonents = temp;
        countAbonent++;
        cout << "Subscriber successfully added!\n";
    }

    void Delete(string phone) {
        int index = -1;
        for (int i = 0; i < countAbonent; i++) {
            if (abonents[i].GetPhone() == phone) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Subscriber with this phone number was not found.\n";
            return;
        }

        Abonent* temp = new Abonent[countAbonent - 1];
        int j = 0;
        for (int i = 0; i < countAbonent; i++) {
            if (i != index) {
                temp[j++] = abonents[i];
            }
        }

        delete[] abonents;
        abonents = temp;
        countAbonent--;
        cout << "Subscriber successfully deleted!\n";
    }

    void SearchByName(string name) const {
        bool found = false;
        for (int i = 0; i < countAbonent; i++) {
            if (abonents[i].GetName() == name) {
                abonents[i].Show();
                found = true;
            }
        }
        if (!found) cout << "No subscribers found with this name.\n";
    }

    void SearchByPhone(string phone) const {
        bool found = false;
        for (int i = 0; i < countAbonent; i++) {
            if (abonents[i].GetPhone() == phone) {
                abonents[i].Show();
                found = true;
            }
        }
        if (!found) cout << "No subscribers found with this phone number.\n";
    }

    void ShowAll() const {
        if (countAbonent == 0) {
            cout << "Phone book is empty.\n";
            return;
        }
        for (int i = 0; i < countAbonent; i++) {
            abonents[i].Show();
        }
    }

    int GetCount() const { return countAbonent; }
    const Abonent& GetAbonent(int index) const { return abonents[index]; }
};

int main() {
    PhoneBook pb;
    int choice;
    string name, phone;

    do {
        cout << "\n--- PHONE BOOK MENU ---\n";
        cout << "1. Add subscriber\n";
        cout << "2. Delete subscriber by phone\n";
        cout << "3. Search by name\n";
        cout << "4. Search by phone\n";
        cout << "5. Show all subscribers\n";
        cout << "6. Save book to file (1 by 1)\n";
        cout << "7. Load book from file (1 by 1)\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter name: ";
            getline(cin, name);
            cout << "Enter phone: ";
            getline(cin, phone);
            pb.Add(Abonent(name, phone));
            break;

        case 2:
            cout << "Enter phone to delete: ";
            getline(cin, phone);
            pb.Delete(phone);
            break;

        case 3:
            cout << "Enter name to search: ";
            getline(cin, name);
            pb.SearchByName(name);
            break;

        case 4:
            cout << "Enter phone to search: ";
            getline(cin, phone);
            pb.SearchByPhone(phone);
            break;

        case 5:
            cout << "\nList of all subscribers:\n";
            pb.ShowAll();
            break;

        case 6: {
            ofstream out("phonebook.txt");
            if (!out) {
                cout << "Error opening file for writing!\n";
                break;
            }
            out << pb.GetCount() << "\n";

            for (int i = 0; i < pb.GetCount(); i++) {
                pb.GetAbonent(i).SaveToFile(out);
            }
            out.close();
            cout << "Data successfully saved to phonebook.txt!\n";
            break;
        }

        case 7: {
            ifstream in("phonebook.txt");
            if (!in) {
                cout << "File not found or error reading!\n";
                break;
            }
            int itemsCount = 0;
            in >> itemsCount;
            in.ignore();

            pb = PhoneBook();

            for (int i = 0; i < itemsCount; i++) {
                Abonent a;
                a.LoadFromFile(in);
                pb.Add(a);
            }
            in.close();
            cout << "Data successfully loaded from file!\n";
            break;
        }

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
