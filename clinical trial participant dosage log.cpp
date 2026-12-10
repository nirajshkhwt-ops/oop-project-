// Clinical Trial Dose Logger
// Build: g++ -o dose_log dose_log.cpp
// Each line in trial.txt:  participantID,drugCode,quantity,timeSlot

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Dose {
    string participantId;
    string drugCode;
    double quantity;
    string timeSlot;
};

struct Participant {
    string id;
    double total;
    int count;
};

class TrialLog {
    string filename;
    double limit;

public:
    TrialLog(string file, double maxDose) {
        filename = file;
        limit = maxDose;
    }

    void setLimit(double newLimit) { limit = newLimit; }

    // Add one dose to the end of the file
    void addDose(Dose d) {
        ofstream out(filename, ios::app);
        out << d.participantId << "," << d.drugCode << ","
            << d.quantity << "," << d.timeSlot << "\n";
    }

    // Convert one line of text into a Dose. Throws an error if the line is bad.
    Dose readLine(string line) {
        stringstream ss(line);
        Dose d;
        string qty, extra;

        getline(ss, d.participantId, ',');
        getline(ss, d.drugCode, ',');
        getline(ss, qty, ',');
        getline(ss, d.timeSlot, ',');

        if (d.participantId == "" || d.drugCode == "" || qty == "" || d.timeSlot == "")
            throw string("missing field");
        if (getline(ss, extra, ','))
            throw string("too many fields");

        try {
            d.quantity = stod(qty);
        } catch (...) {
            throw string("quantity is not a number");
        }
        if (d.quantity <= 0)
            throw string("quantity must be more than 0");

        return d;
    }

    void report() {
        ifstream in(filename);
        if (!in) {
            cout << "No log file yet. Add a dose first.\n";
            return;
        }

        vector<Participant> people;
        vector<string> errors;
        string line;
        int lineNo = 0;

        while (getline(in, line)) {
            lineNo++;
            if (line == "") continue;

            try {
                Dose d = readLine(line);

                // find this participant in the array
                int pos = -1;
                for (int i = 0; i < people.size(); i++) {
                    if (people[i].id == d.participantId) pos = i;
                }
                // not found, so add a new participant
                if (pos == -1) {
                    Participant p = {d.participantId, 0, 0};
                    people.push_back(p);
                    pos = people.size() - 1;
                }
                people[pos].total += d.quantity;
                people[pos].count++;

            } catch (string msg) {
                errors.push_back("Line " + to_string(lineNo) + ": " + msg + " -> " + line);
            }
        }

        cout << "\n--- DOSE SUMMARY (limit " << limit << " mg) ---\n";
        cout << left << setw(12) << "Participant" << setw(8) << "Doses"
             << setw(12) << "Total(mg)" << "Status\n";

        for (int i = 0; i < people.size(); i++) {
            cout << left << setw(12) << people[i].id << setw(8) << people[i].count
                 << setw(12) << people[i].total;
            if (people[i].total > limit)
                cout << "OVER LIMIT";
            else
                cout << "OK";
            cout << "\n";
        }

        if (errors.size() > 0) {
            cout << "\nSkipped " << errors.size() << " bad line(s):\n";
            for (int i = 0; i < errors.size(); i++)
                cout << "  " << errors[i] << "\n";
        }
    }
};

int main() {
    TrialLog log("trial.txt", 500);   // default limit = 500 mg
    int choice;

    do {
        cout << "\n1. Add dose\n2. Show report\n3. Change limit\n4. Exit\nChoose: ";
        cin >> choice;

        if (choice == 1) {
            Dose d;
            cout << "Participant ID: ";  cin >> d.participantId;
            cout << "Drug code: ";       cin >> d.drugCode;
            cout << "Quantity (mg): ";   cin >> d.quantity;
            cout << "Time slot: ";       cin >> d.timeSlot;
            if (d.quantity <= 0)
                cout << "Quantity must be more than 0. Not saved.\n";
            else {
                log.addDose(d);
                cout << "Saved.\n";
            }
        } else if (choice == 2) {
            log.report();
        } else if (choice == 3) {
            double newLimit;
            cout << "New limit (mg): ";
            cin >> newLimit;
            log.setLimit(newLimit);
        }
    } while (choice != 4);

    return 0;
}
