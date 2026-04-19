#include <iostream>
#include <vector>
#include <fstream>
#include <limits>
using namespace std;

class Vehicle {
protected:
    int id;
    string name;
    float rentPerDay;
    bool isRented;
    int accidentCount;
    string damageLevel;
    float fineAmount;
    int rentedDays;
    string currentCustomer;

public:
    Vehicle(int i = 0, string n = "", float r = 0) {
        id = i;
        name = n;
        rentPerDay = r;
        isRented = false;
        accidentCount = 0;
        damageLevel = "None";
        fineAmount = 0;
        rentedDays = 0;
        currentCustomer = "";
    }

    int getId() { return id; }
    string getName() { return name; }
    float getRent() { return rentPerDay; }
    bool getStatus() { return isRented; }
    float getFine() { return fineAmount; }
    int getDays() { return rentedDays; }
    string getCustomer() { return currentCustomer; }

    void setRented(bool s) { isRented = s; }

    void setRental(int days, string cust) {
        rentedDays = days;
        currentCustomer = cust;
    }

    void reportDamage(string damage) {
        damageLevel = damage;
        accidentCount++;
        if (damage == "Minor") fineAmount = 500;
        else if (damage == "Major") fineAmount = 2000;
        else fineAmount = 0;
    }

    void resetDamage() {
        damageLevel = "None";
        fineAmount = 0;
    }

    virtual float calculateRent(int days) = 0;

    virtual void display() {
        cout << id << " | " << name << " | " << rentPerDay
             << " | " << (isRented ? "Rented" : "Available")
             << " | Accidents: " << accidentCount
             << " | Damage: " << damageLevel << endl;
    }
};

class Car : public Vehicle {
public:
    Car(int i, string n, float r) : Vehicle(i, n, r) {}
    float calculateRent(int days) {
        return days * rentPerDay * 1.2;
    }
};

class Bike : public Vehicle {
public:
    Bike(int i, string n, float r) : Vehicle(i, n, r) {}
    float calculateRent(int days) {
        return days * rentPerDay;
    }
};

vector<Vehicle*> vehicles;

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ---------- ADMIN SYSTEM ----------
void initializeAdmin() {
    ifstream check("admin.txt");
    if (!check.good()) {
        ofstream file("admin.txt");
        file << "admin 1234";
    }
}

bool login() {
    string user, pass, storedUser, storedPass;
    ifstream file("admin.txt");

    file >> storedUser >> storedPass;

    cout << "Username: ";
    getline(cin, user);
    cout << "Password: ";
    getline(cin, pass);

    return (user == storedUser && pass == storedPass);
}

void changePassword() {
    string user, pass;
    cout << "Enter new username: ";
    getline(cin, user);
    cout << "Enter new password: ";
    getline(cin, pass);

    ofstream file("admin.txt");
    file << user << " " << pass;

    cout << "Credentials updated!\n";
    pauseScreen();
}

// ---------- FILE ----------
void saveToFile() {
    ofstream file("vehicles.txt");
    for (int i = 0; i < vehicles.size(); i++) {
        file << vehicles[i]->getId() << " "
             << vehicles[i]->getName() << " "
             << vehicles[i]->getRent() << " "
             << vehicles[i]->getStatus() << endl;
    }
}

void loadFromFile() {
    vehicles.clear();
    ifstream file("vehicles.txt");

    int id;
    string name;
    float rent;
    bool status;

    while (file >> id >> name >> rent >> status) {
        Vehicle* v = new Car(id, name, rent);
        v->setRented(status);
        vehicles.push_back(v);
    }
}

// ---------- FEATURES ----------
void addVehicle() {
    int type, id;
    string name;
    float rent;

    cout << "1.Car  2.Bike\nChoice: ";
    cin >> type;
    cout << "ID: ";
    cin >> id;

    cin.ignore();
    cout << "Name: ";
    getline(cin, name);

    cout << "Rent/day: ";
    cin >> rent;

    if (type == 1)
        vehicles.push_back(new Car(id, name, rent));
    else
        vehicles.push_back(new Bike(id, name, rent));

    saveToFile();
    cout << "Added!\n";
    pauseScreen();
}

void displayVehicles() {
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i]->display();
    pauseScreen();
}

void rentVehicle() {
    int id, days;
    string name;

    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getId() == id && !vehicles[i]->getStatus()) {
            cin.ignore();
            cout << "Customer Name: ";
            getline(cin, name);

            cout << "Days: ";
            cin >> days;

            vehicles[i]->setRented(true);
            vehicles[i]->setRental(days, name);

            saveToFile();
            cout << "Rented!\n";
            pauseScreen();
            return;
        }
    }
    cout << "Not Available!\n";
    pauseScreen();
}

void returnVehicle() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getId() == id && vehicles[i]->getStatus()) {

            float rent = vehicles[i]->calculateRent(vehicles[i]->getDays());
            float total = rent + vehicles[i]->getFine();

            cout << "Total Bill: " << total << endl;

            vehicles[i]->setRented(false);
            vehicles[i]->resetDamage();

            saveToFile();
            pauseScreen();
            return;
        }
    }
    cout << "Invalid!\n";
    pauseScreen();
}

void reportDamage() {
    int id, c;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getId() == id) {
            cout << "1.No 2.Minor 3.Major: ";
            cin >> c;

            if (c == 1) vehicles[i]->reportDamage("None");
            else if (c == 2) vehicles[i]->reportDamage("Minor");
            else vehicles[i]->reportDamage("Major");

            pauseScreen();
            return;
        }
    }
}

void deleteVehicle() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getId() == id && !vehicles[i]->getStatus()) {
            delete vehicles[i];
            vehicles.erase(vehicles.begin() + i);
            saveToFile();
            cout << "Deleted!\n";
            pauseScreen();
            return;
        }
    }
    cout << "Cannot delete!\n";
    pauseScreen();
}

// ---------- MAIN ----------
int main() {
    initializeAdmin();

    if (!login()) {
        cout << "Access Denied!\n";
        return 0;
    }

    loadFromFile();

    int ch;
    do {
        cout << "\n1.Add \n2.Display \n3.Rent \n4.Return \n5.Damage \n6.Delete \n7.ChangePass \n8.Exit\n";
        cin >> ch;

        cin.ignore();

        switch (ch) {
            case 1: addVehicle(); break;
            case 2: displayVehicles(); break;
            case 3: rentVehicle(); break;
            case 4: returnVehicle(); break;
            case 5: reportDamage(); break;
            case 6: deleteVehicle(); break;
            case 7: changePassword(); break;
        }

    } while (ch != 8);

    return 0;
}
