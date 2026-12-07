#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;

struct Plane {
    string name;
    int fuel;       // remaining fuel
    int time;       // time to reach airport
    int passengers; // number of passengers
};

enum Criteria { FUEL = 1, TIME = 2, PASSENGERS = 3 };

// returns the key used for comparison depending on the criteria
int keyOf(const Plane &p, Criteria c) {
    if (c == FUEL) return p.fuel;
    if (c == TIME) return p.time;
    return p.passengers;
}

// swapping priority: true if a has HIGHER priority (smaller key) than b
bool hasHigherPriority(const Plane &a, const Plane &b, Criteria c) {
    return keyOf(a, c) < keyOf(b, c);
}

class MinHeap {
    vector<Plane> h; // index 0 unused -> we use 1-based indexing
    Criteria crit;

public:
    MinHeap(Criteria c) : crit(c) { h.push_back(Plane{"", 0, 0, 0}); }

    bool empty() const { return h.size() == 1; }

    void insert(const Plane &p) {
        h.push_back(p);
        int i = h.size() - 1;
        while (i > 1 && hasHigherPriority(h[i], h[i / 2], crit)) {
            swap(h[i], h[i / 2]);
            i /= 2;
        }
    }

    Plane deleteMin() {
        Plane top = h[1];
        h[1] = h.back();
        h.pop_back();
        int n = h.size() - 1, i = 1;
        while (true) {
            int l = 2 * i, r = 2 * i + 1, best = i;
            if (l <= n && hasHigherPriority(h[l], h[best], crit)) best = l;
            if (r <= n && hasHigherPriority(h[r], h[best], crit)) best = r;
            if (best == i) break;
            swap(h[i], h[best]);
            i = best;
        }
        return top;
    }

    // sideways tree: right child on top, root on the left
    void printTree(int i = 1, int level = 0) const {
        if (i >= (int)h.size()) return;
        printTree(2 * i + 1, level + 1);
        cout << string(level * 8, ' ') << h[i].name << "(" << keyOf(h[i], crit) << ")\n";
        printTree(2 * i, level + 1);
    }

    void printLevels() const {
        int n = h.size() - 1, idx = 1, level = 0;
        while (idx <= n) {
            int cnt = 1 << level;
            cout << "  Level " << level << ": ";
            for (int k = 0; k < cnt && idx <= n; k++, idx++)
                cout << h[idx].name << "(" << keyOf(h[idx], crit) << ") ";
            cout << "\n";
            level++;
        }
    }
};

string critName(Criteria c) {
    if (c == FUEL) return "FUEL PRIORITY (least fuel lands first)";
    if (c == TIME) return "TIME PRIORITY (least arrival time lands first)";
    return "PASSENGER PRIORITY (fewest passengers lands first)";
}

void runCriteria(const vector<Plane> &planes, Criteria c) {
    cout << "\n==============================================\n";
    cout << critName(c) << "\n";
    cout << "==============================================\n";

    MinHeap heap(c);
    for (auto &p : planes) heap.insert(p);

    cout << "\nMin Heap (tree format, root at left, right subtree on top):\n\n";
    heap.printTree();

    cout << "\nMin Heap (level by level):\n";
    heap.printLevels();

    cout << "\nLanding order:\n";
    int pos = 1;
    while (!heap.empty()) {
        Plane p = heap.deleteMin();
        cout << "  " << pos++ << ". " << left << setw(6) << p.name
             << " | Fuel: " << setw(4) << p.fuel
             << " | Time: " << setw(4) << p.time
             << " | Passengers: " << p.passengers << "\n";
    }
}

int main() {
    // Fuel values are the given values: 37, 105, 41, 87, 313, 76, 225, 198, 76, 115
    // Time and passengers are sample data (change them freely).
    vector<Plane> planes = {
        {"PK-101", 37, 55, 180},
        {"PK-102", 105, 20, 120},
        {"PK-103", 41, 75, 90},
        {"PK-104", 87, 30, 250},
        {"PK-105", 313, 90, 60},
        {"PK-106", 76, 45, 300},
        {"PK-107", 225, 15, 150},
        {"PK-108", 198, 65, 75},
        {"PK-109", 76, 25, 210},
        {"PK-110", 115, 80, 110}
    };

    cout << "Planes:\n";
    for (auto &p : planes)
        cout << "  " << p.name << " | Fuel: " << p.fuel << " | Time: " << p.time
             << " | Passengers: " << p.passengers << "\n";

    runCriteria(planes, FUEL);
    runCriteria(planes, TIME);
    runCriteria(planes, PASSENGERS);

    return 0;
}