#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

using namespace std;

enum Spec { CS, INF, ME, PI, LT };
const string specStr[] = {
    "Comp. Science",
    "Informatics",
    "Math & Econ.",
    "Phys. & Inf.",
    "Labor Train."
};

struct Student {
    string lastName;
    int course;
    Spec spec;
    int physics;
    int math;
    int informatics;
};

int InputInt(const string& prompt, int minVal, int maxVal);
double InputDouble(const string& prompt, double minVal, double maxVal);
double GetAverage(const Student& s);
void Create(Student* p, const int N);
void Print(const Student* p, const int N);
bool ShouldSwap(const Student& a, const Student& b);
void Sort(Student* p, const int N);
int* IndexSort(const Student* p, const int N);
void PrintIndexSorted(const Student* p, const int* I, const int N);
int BinSearch(const Student* p, const int N, const string& lastName, double avg, int informatics);

int main() {
    int N = InputInt("Enter the number of students (N > 0): ", 1, 10000);
    Student* p = new Student[N];

    bool dataCreated = false;
    bool isSorted = false;
    int menuItem;

    do {
        cout << "\n================ MENU ================\n";
        cout << " [1] - Enter data from keyboard\n";
        cout << " [2] - Display data as a table\n";
        cout << " [3] - Physical sort\n";
        cout << " [4] - Index sort and display\n";
        cout << " [5] - Binary search for a student\n";
        cout << " [0] - Exit\n";
        cout << "======================================\n";
        menuItem = InputInt("Choose an action: ", 0, 5);
        cout << endl;

        switch (menuItem) {
        case 1:
            Create(p, N);
            dataCreated = true;
            isSorted = false;
            break;

        case 2:
            if (!dataCreated) {
                cout << "Please enter data first (option [1])!\n";
            }
            else {
                Print(p, N);
            }
            break;

        case 3:
            if (!dataCreated) {
                cout << "Please enter data first (option [1])!\n";
            }
            else {
                Sort(p, N);
                isSorted = true;
                cout << "The array has been physically sorted.\n";
                Print(p, N);
            }
            break;

        case 4:
            if (!dataCreated) {
                cout << "Please enter data first (option [1])!\n";
            }
            else {
                int* I = IndexSort(p, N);
                cout << "Index-sorted list:\n";
                PrintIndexSorted(p, I, N);
                delete[] I;
            }
            break;

        case 5:
            if (!dataCreated) {
                cout << "Please enter data first (option [1])!\n";
            }
            else if (!isSorted) {
                cout << "For binary search, please perform a physical sort first (option [3])!\n";
            }
            else {
                string lastName;
                cout << "Enter search keys:\n";
                cin.get();  
                cin.sync(); 
                cout << " Last name: ";
                getline(cin, lastName);
                double avg = InputDouble(" Average grade (1.0 - 5.0): ", 1.0, 5.0);
                int inf = InputInt(" Informatics grade (1 - 5): ", 1, 5);

                int found = BinSearch(p, N, lastName, avg, inf);
                if (found != -1) {
                    cout << "\nStudent found at position #" << found + 1 << " in the sorted table.\n";
                }
                else {
                    cout << "\nStudent not found.\n";
                }
            }
            break;

        case 0:
            cout << "Program terminated.\n";
            break;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}


int InputInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Error! Enter an integer from " << minVal << " to " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}


double InputDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Error! Enter a number from " << minVal << " to " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}


double GetAverage(const Student& s) {
    return (s.physics + s.math + s.informatics) / 3.0;
}


void Create(Student* p, const int N) {
    for (int i = 0; i < N; i++) {
        cout << "Student #" << i + 1 << ":\n";
        cin.get();  
        cin.sync(); 
        cout << " Last name: ";
        getline(cin, p[i].lastName);
        p[i].course = InputInt(" Course (1 - 6): ", 1, 6);
        int spec = InputInt(" Specialty (0 - CS, 1 - INF, 2 - ME, 3 - PI, 4 - LT): ", 0, 4);
        p[i].spec = static_cast<Spec>(spec);
        p[i].physics = InputInt(" Physics grade (1 - 5): ", 1, 5);
        p[i].math = InputInt(" Math grade (1 - 5): ", 1, 5);
        p[i].informatics = InputInt(" Informatics grade (1 - 5): ", 1, 5);
        cout << endl;
    }
}


void Print(const Student* p, const int N) {
    cout << "===============================================================================\n";
    cout << "| #  | Last Name      | Course | Specialty     | Physics | Math | Informatics |\n";
    cout << "-------------------------------------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << p[i].lastName << " ";
        cout << "| " << setw(6) << right << p[i].course << " ";
        cout << "| " << setw(13) << left << specStr[p[i].spec] << " ";
        cout << "| " << setw(7) << right << p[i].physics << " ";
        cout << "| " << setw(4) << right << p[i].math << " ";
        cout << "| " << setw(11) << right << p[i].informatics << " |\n";
    }
    cout << "===============================================================================\n\n";
}

bool ShouldSwap(const Student& a, const Student& b) {
    const double EPS = 1e-6;
    double avgA = GetAverage(a);
    double avgB = GetAverage(b);

    if (fabs(avgA - avgB) > EPS)
        return avgA > avgB;
    if (a.informatics != b.informatics)
        return a.informatics > b.informatics;
    return a.lastName < b.lastName; 
}

void Sort(Student* p, const int N) {
    Student tmp;
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (ShouldSwap(p[j], p[j + 1])) {
                tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

int* IndexSort(const Student* p, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;

    for (int i = 1; i < N; i++) {
        int value = I[i];
        int j;
        for (j = i - 1; j >= 0 && ShouldSwap(p[I[j]], p[value]); j--) {
            I[j + 1] = I[j];
        }
        I[j + 1] = value;
    }
    return I;
}


void PrintIndexSorted(const Student* p, const int* I, const int N) {
    cout << "===============================================================================\n";
    cout << "| #  | Last Name      | Course | Specialty     | Physics | Math | Informatics |\n";
    cout << "-------------------------------------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        int idx = I[i];
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << p[idx].lastName << " ";
        cout << "| " << setw(6) << right << p[idx].course << " ";
        cout << "| " << setw(13) << left << specStr[p[idx].spec] << " ";
        cout << "| " << setw(7) << right << p[idx].physics << " ";
        cout << "| " << setw(4) << right << p[idx].math << " ";
        cout << "| " << setw(11) << right << p[idx].informatics << " |\n";
    }
    cout << "===============================================================================\n\n";
}


int BinSearch(const Student* p, const int N, const string& lastName, double avg, int informatics) {
    const double EPS = 1e-2; 
    int L = 0, R = N - 1;

    while (L <= R) {
        int m = (L + R) / 2;
        double mAvg = GetAverage(p[m]);

        if (fabs(mAvg - avg) <= EPS && p[m].informatics == informatics && p[m].lastName == lastName) {
            return m;
        }

        if ((mAvg < avg - EPS) ||
            (fabs(mAvg - avg) <= EPS && p[m].informatics < informatics) ||
            (fabs(mAvg - avg) <= EPS && p[m].informatics == informatics && p[m].lastName > lastName)) {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    }
    return -1;
}