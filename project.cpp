#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Resource {
public:
    string name;
    Resource(string n) { name = n; }
};

class Booking {
public:
    string resource, start, end;
    int s, e;
    static int total;

    Booking(string r, string a, string b) {
        resource = r;
        start = a;
        end = b;
        s = time(a);
        e = time(b);
        if (e < s) e += 24;
    }

    static int time(string t) {
        int h = stoi(t);
        int p = t.find('P') != string::npos ||
                t.find('p') != string::npos;

        if (h < 1 || h > 12) return -1;

        return h % 12 + p * 12;
    }
};

int Booking::total = 0;

class BookingOffice {
    Resource r[2] = {Resource("Projector"), Resource("Hall")};

public:
    BookingOffice() {
        ifstream f("resources.txt");
        string a, b, c;
        while (f >> a >> b >> c) Booking::total++;
    }

    void book() {
        int n;
        string s, e;

        cout << "1.Projector  2.Hall\nSelect: ";
        cin >> n;

        if (n < 1 || n > 2) {
            cout << "Invalid choice!\n";
            return;
        }

        cout << "Start time (9AM): ";
        cin >> s;

        cout << "End time (10PM): ";
        cin >> e;

        Booking b(r[n-1].name, s, e);

        if (b.s == -1 || b.e == -1 || b.s == b.e) {
            cout << "Invalid time!\n";
            return;
        }

        ifstream f("resources.txt");
        string a, x, y;

        while (f >> a >> x >> y) {
            if (a == b.resource) {
                Booking old(a, x, y);

                for (int d = -24; d <= 24; d += 24) {
                    if (b.s < old.e + d &&
                        old.s + d < b.e) {
                        cout << "Already booked!\n";
                        return;
                    }
                }
            }
        }
        f.close();

        ofstream out("resources.txt", ios::app);
        out << b.resource << " " << s << " " << e << endl;

        Booking::total++;
        cout << "Booking Successful!\n";
        cout << "Total: " << Booking::total << endl;
    }

    void report() {
        ifstream f("resources.txt");
        int p = 0, h = 0;
        string a, b, c;

        while (f >> a >> b >> c) {
            if (a == "Projector") p++;
            else if (a == "Hall") h++;
        }

        cout << "\nProjector: " << p;
        cout << "\nHall: " << h;
        cout << "\nTotal Bookings: " << Booking::total << endl;
    }
};

int main() {
    BookingOffice office;
    int ch;

    do {
        cout << "\n1.Book Resource\n2.Usage Report\n3.Exit\nChoice: ";
        cin >> ch;

        if (ch == 1) office.book();
        else if (ch == 2) office.report();
        else if (ch == 3) cout << "Thank You!";
        else cout << "Invalid Choice!";

    } while (ch != 3);

    return 0;
}