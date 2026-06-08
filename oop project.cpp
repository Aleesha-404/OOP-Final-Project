#include <string>

#include <vector>

#include <fstream>

#include <limits>

using namespace std;

// Base Class

class AccessGuard {

public:

bool check() = 0;

virtual void showType() const = 0;

virtual ~AccessGuard() {}

};

// Derived Classes

class HardwareGuard : AccessGuard {

private:

string authorizedHWID;

public:

HardwareGuard() {

authorizedHWID = "HW-9900-PAK";

}

void showType() const override {

cout << "\nRunning Hardware Check...";

}

bool check() override {

string inputID;

cout << "\nEnter Hardware ID: ";

cin >> inputID;

return (inputID == authorizedHWID);

}

};

class LocationGuard : public AccessGuard {

private:

string authorizedIP;

public:

LocationGuard() {

authorizedIP = "192.168.1.1";

}

void showType() const override {

cout << "\nRunning Location Check...";

}

bool check() override {

string inputIP;

cout << "\nEnter IP Address: ";

cin >> inputIP;

return (inputIP == authorizedIP);

}

};

// Secure Container

class SecureContainer {

private:

string fileName;

string data;

bool isCompromised;

public:

SecureContainer(string fName) {

fileName = fName;

isCompromised = false;

data = "";

}

// Read from file

bool loadFromFile() {

ifstream infile;

infile.open(fileName.c_str());

if (!infile) {

cout << "' " << fileName << "' not found. Creating a file..." << endl;

outfile;

outfile.open(fileName.c_str());

if (outfile.is_open()) {

outfile << "PROJECT DATA";

outfile.close();

}

data = "PROJECT DATA";

return true;

}

getline(infile, data);

infile.close();

return true;

}

void showData() const {

if (isCompromised) {

cout << "\nError: Data has been destroyed." << endl;

cout << "Reason: Unauthorized access detected." << endl;

cout << "File Content: " << data << endl;

} else {

cout << "\nAccess granted! Content: " << data << endl;

}

}

// file

void selfDestruct() {

data = "garbage";

isCompromised = true;

ofstream outfile;

outfile.open(fileName.c_str() ios::trunc);

if (outfile.is_open()) {

outfile << data;

outfile.close();

}

cout << "\nSecurity breach! File overwritten." << endl;

}

};

// Controller

class CipherPortal {

public:

void processAccess(SecureContainer &file const vector<AccessGuard*>& guards) {

bool accessAllowed = true;

cout << "Verification Portal" << endl;

file.loadFromFile();

, for (size_t i = 0; i < guards.size(); i++) {

guards[i]->showType();

if (!guards[i]->check()) {

accessAllowed = false;

cin.clear();

cin.ignore(numeric_limits<streamsize>::max() '\n');

break;

}

cout << "[+] Passed." << endl;

}

if (accessAllowed) {

file.showData();

}

file.selfDestruct();

file.showData();

}

}

};

// Main function

int main() {

SecureContainer myFile("secret.txt");

HardwareGuard hGuard;

LocationGuard lGuard;

vector<AccessGuard*> securityProtocol;

securityProtocol.push_back(&hGuard);

securityProtocol.push_back(&lGuard);

CipherPortal portal;

portal.processAccess(myFile, securityProtocol);

return 0;

}
