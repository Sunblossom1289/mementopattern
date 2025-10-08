#include <iostream>
#include <string>
#include <map>
#include <memory>

using namespace std;

class DatabaseMemento {
private:
    map<string, string> data;
    
public:
    DatabaseMemento(const map<string, string>& dbData) {
        this->data = dbData;
    }
    
    map<string, string> getState() const {
        return data;
    }
};

class Database {
private:
    map<string, string> records;
    
public:
    void insert(const string& key, const string& value) {
        records[key] = value;
        cout << "Inserted: " << key << " = " << value << endl;
    }
    
    void update(const string& key, const string& value) {
        if (records.find(key) != records.end()) {
            records[key] = value;
            cout << "Updated: " << key << " = " << value << endl;
        } else {
            cout << "Key not found for update: " << key << endl;
        }
    }
    
    void remove(const string& key) {
        auto it = records.find(key);
        if (it != records.end()) {
            records.erase(it);
            cout << "Deleted: " << key << endl;
        } else {
            cout << "Key not found for deletion: " << key << endl;
        }
    }
    
    DatabaseMemento* createMemento() {
        cout << "Creating database backup..." << endl;
        return new DatabaseMemento(records);
    }
    
    void restoreFromMemento(const DatabaseMemento& memento) {
        records = memento.getState();
        cout << "Database restored from backup!" << endl;
    }
    
    void displayRecords() {
        cout << "\n--- Current Database State ---" << endl;
        if (records.empty()) {
            cout << "Database is empty" << endl;
        } else {
            for (const auto& record : records) {
                cout << record.first << " = " << record.second << endl;
            }
        }
        cout << "-----------------------------\n" << endl;
    }
};

class TransactionManager {
private:
    DatabaseMemento* backup;
    
public:
    TransactionManager() : backup(nullptr) {}
    
    ~TransactionManager() {
        if (backup) {
            delete backup;
        }
    }
    
    void beginTransaction(Database& db) {
        cout << "=== BEGIN TRANSACTION ===" << endl;
        if (backup) {
            delete backup; 
        }
        backup = db.createMemento();
    }
    
    void commitTransaction() {
        cout << "=== COMMIT TRANSACTION ===" << endl;
        if (backup) {
            delete backup;
            backup = nullptr;
        }
        cout << "Transaction committed successfully!" << endl;
    }
    
    void rollbackTransaction(Database& db) {
        cout << "=== ROLLBACK TRANSACTION ===" << endl;
        if (backup) {
            db.restoreFromMemento(*backup);
            delete backup;
            backup = nullptr;
            cout << "Transaction rolled back!" << endl;
        } 
        else {
            cout << "No backup available for rollback!" << endl;
        }
    }
};

int main() {
    Database db;
    TransactionManager txManager;
    
    txManager.beginTransaction(db);
    db.insert("user1", "Aditya");
    db.insert("user2", "Rohit");
    txManager.commitTransaction();

    db.displayRecords();

    txManager.beginTransaction(db);
    db.insert("user3", "Saurav");
    db.insert("user4", "Manish");

    db.displayRecords();
    
    cout << "ERROR: Something went wrong during transaction!" << endl;
    txManager.rollbackTransaction(db);
    
    db.displayRecords();
    
    return 0;
}
