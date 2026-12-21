// The Database class connects student records to the DSA structures.
// Read this file first to see which structure is used for each operation.

#ifndef CAMPUSCORE_DATABASE_HPP
#define CAMPUSCORE_DATABASE_HPP

#include "structures.hpp"
#include <string>
#include <vector>

struct Student {
    int id = 0;
    std::string name;
    std::string department;
    int semester = 1;
    double cgpa = 0.0;
};

struct UndoAction {
    enum class Type { Add, Update, Delete };
    Type type;
    Student before;
    Student after;
};

class Database {
private:
    DynamicArray<Student> records_;
    HashTable<int, std::size_t> idIndex_;
    BinarySearchTree<int> orderedIds_;
    LinkedStack<UndoAction> undoStack_;
    LinkedList<std::string> history_;
    CircularQueue<int> lookupQueue_;
    Graph relationships_;
    WeightedGraph weightedRelationships_;
    AVLTree<int> balancedIds_;

    int findLinearIndex(int id) const;
    void rebuildIndexes();
    void recordHistory(const std::string& message);

public:
    Database();
    bool addStudent(const Student& student, std::string& message);
    bool updateStudent(int id, const Student& replacement, std::string& message);
    bool deleteStudent(int id, std::string& message);
    bool undo(std::string& message);
    bool findStudent(int id, Student& student) const;
    std::vector<Student> allStudents() const;
    std::vector<Student> studentsSortedByName() const;
    std::vector<int> orderedIds() const;
    std::vector<std::string> recentHistory() const;
    bool queueLookup(int id, std::string& message);
    bool processNextLookup(std::string& message);
    bool addRelationship(int firstId, int secondId, std::string& message);
    std::vector<int> traverseRelationships(int startId, bool breadthFirst) const;
    bool addWeightedRelationship(int firstId, int secondId, int weight, std::string& message);
    std::vector<int> shortestRelationshipDistances(int startId) const;
    std::string benchmarkSearch(int id) const;
    bool load(const std::vector<Student>& students, std::string& message);
    std::size_t size() const { return records_.size(); }
};

bool isValidStudent(const Student& student, std::string& reason);
std::string studentToString(const Student& student);

#endif
