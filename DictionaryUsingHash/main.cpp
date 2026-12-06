#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string key;
    string value;
    Node* next;

    Node(string k, string v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashTable {
private:
    Node** table;
    int size;

    int hashFunction(string key) {
        unsigned long int hashValue = 0;
        for (char c : key) {
            hashValue = hashValue * 93 + c;
        }
        return hashValue % size;
    }

public:
    HashTable(int tableSize = 10) {
        size = tableSize;
        table = new Node*[size];
        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }

    ~HashTable() {
        clear();
        delete[] table;
    }

    void insert(string key, string value) {
        int index = hashFunction(key);

        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }

        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string search(string key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        return "Key Not found";
    }

    void remove(string key) {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* prev = NULL;

        while (current != NULL) {
            if (current->key == key) {
                if (prev == NULL) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    void display() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            cout << "index " << i << " : ";
            while (current != NULL) {
                cout << current->key << ":" << current->value << "  ,  ";
                current = current->next;
            }
            cout << endl;
        }
    }

    void clear() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = NULL;
        }
    }
};

int main() {
    HashTable dict(5);

    dict.insert("name", "Ehab");
    dict.insert("role", "DevOps");
    dict.insert("city", "Cairo");
    dict.insert("os", "Ubuntu");


    dict.insert("city", "New Cairo");

    dict.display();

    cout << "\nSearch 'role': " << dict.search("role") << endl;
    cout << "Search 'age':  " << dict.search("age") << endl;

    dict.remove("role");
    cout << "\nAfter removing 'role':" << endl;
    dict.display();

    return 0;
}
