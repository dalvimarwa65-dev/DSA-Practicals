#include <iostream>
#include <vector>
using namespace std;

int hashFunc(int key, int size) {
    return ((key % size) + size) % size;
}

void displayTable(const vector<int>& table, const string& title) {
    cout << "\n--- " << title << " ---\n";
    for (size_t i = 0; i < table.size(); i++) {
        cout << "Index " << i << ": ";
        if (table[i] == -1) cout << "EMPTY\n";
        else cout << table[i] << "\n";
    }
}

void insertWithoutReplacement(vector<int>& table, int key) {
    int size = table.size();
    int idx = hashFunc(key, size);
    int start = idx;

    while (table[idx] != -1) {
        idx = (idx + 1) % size;
        if (idx == start) {
            cout << "Hash table is full! Could not insert " << key << "\n";
            return;
        }
    }
    table[idx] = key;
}

void insertWithReplacement(vector<int>& table, int key) {
    int size = table.size();
    int homeIdx = hashFunc(key, size);

    if (table[homeIdx] == -1) {
        table[homeIdx] = key;
        return;
    }

    int existingHome = hashFunc(table[homeIdx], size);
    int currentKey = key;

    // If existing key is not at its own home index, replace it
    if (existingHome != homeIdx) {
        currentKey = table[homeIdx];
        table[homeIdx] = key;
    }

    int idx = (homeIdx + 1) % size;
    int start = homeIdx;
    while (table[idx] != -1) {
        idx = (idx + 1) % size;
        if (idx == start) {
            cout << "Hash table is full! Could not place " << currentKey << "\n";
            return;
        }
    }
    table[idx] = currentKey;
}

int main() {
    int size, n;
    cout << "Enter hash table size: ";
    cin >> size;

    vector<int> withoutRep(size, -1);
    vector<int> withRep(size, -1);

    cout << "Enter number of keys to insert: ";
    cin >> n;
    cout << "Enter keys: ";
    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;
        insertWithoutReplacement(withoutRep, k);
        insertWithReplacement(withRep, k);
    }

    displayTable(withoutRep, "Linear Probing WITHOUT Replacement");
    displayTable(withRep, "Linear Probing WITH Replacement");
    return 0;
}