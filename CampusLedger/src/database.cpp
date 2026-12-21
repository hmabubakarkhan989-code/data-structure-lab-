// Main database logic. Each public method demonstrates how the DSA
// structures work together to add, update, delete, search, sort, and undo records.

#include "database.hpp"
#include "algorithms.hpp"
#include <chrono>
#include <sstream>
#include <algorithm>

Database::Database() : idIndex_(1009), lookupQueue_(64), relationships_(0), weightedRelationships_(0) {}

int Database::findLinearIndex(int id) const {
    for (std::size_t i = 0; i < records_.size(); ++i)
        if (records_[i].id == id) return static_cast<int>(i);
    return -1;
}

void Database::rebuildIndexes() {
    idIndex_.clear();
    orderedIds_.clear();
    balancedIds_.clear();
    for (std::size_t i = 0; i < records_.size(); ++i) {
        idIndex_.insert(records_[i].id, i);
        orderedIds_.insert(records_[i].id);
        balancedIds_.insert(records_[i].id);
    }
}

void Database::recordHistory(const std::string& message) {
    history_.pushFront(message);
}

bool isValidStudent(const Student& student, std::string& reason) {
    if (student.id <= 0) { reason = "Student ID must be a positive integer."; return false; }
    if (student.name.empty() || student.department.empty()) {
        reason = "Name and department cannot be empty."; return false;
    }
    if (student.name.find('|') != std::string::npos ||
        student.department.find('|') != std::string::npos) {
        reason = "Name and department cannot contain the | character."; return false;
    }
    if (student.semester < 1 || student.semester > 12) {
        reason = "Semester must be between 1 and 12."; return false;
    }
    if (student.cgpa < 0.0 || student.cgpa > 4.0) {
        reason = "CGPA must be between 0.00 and 4.00."; return false;
    }
    return true;
}

std::string studentToString(const Student& student) {
    std::ostringstream out;
    out << "ID: " << student.id << " | Name: " << student.name
        << " | Department: " << student.department
        << " | Semester: " << student.semester
        << " | CGPA: " << student.cgpa;
    return out.str();
}

bool Database::addStudent(const Student& student, std::string& message) {
    if (!isValidStudent(student, message)) return false;
    if (findLinearIndex(student.id) != -1) { message = "That student ID already exists."; return false; }
    records_.pushBack(student);
    rebuildIndexes();
    undoStack_.push({UndoAction::Type::Add, Student{}, student});
    recordHistory("Added student " + std::to_string(student.id));
    message = "Student added successfully.";
    return true;
}

bool Database::updateStudent(int id, const Student& replacement, std::string& message) {
    const int index = findLinearIndex(id);
    if (index < 0) { message = "Student not found."; return false; }
    Student updated = replacement;
    updated.id = id;
    if (!isValidStudent(updated, message)) return false;
    Student previous = records_[static_cast<std::size_t>(index)];
    records_[static_cast<std::size_t>(index)] = updated;
    rebuildIndexes();
    undoStack_.push({UndoAction::Type::Update, previous, updated});
    recordHistory("Updated student " + std::to_string(id));
    message = "Student updated successfully.";
    return true;
}

bool Database::deleteStudent(int id, std::string& message) {
    const int index = findLinearIndex(id);
    if (index < 0) { message = "Student not found."; return false; }
    Student previous = records_[static_cast<std::size_t>(index)];
    records_.eraseAt(static_cast<std::size_t>(index));
    rebuildIndexes();
    undoStack_.push({UndoAction::Type::Delete, previous, Student{}});
    recordHistory("Deleted student " + std::to_string(id));
    message = "Student deleted successfully.";
    return true;
}

bool Database::undo(std::string& message) {
    if (undoStack_.empty()) { message = "There is no operation to undo."; return false; }
    UndoAction action = undoStack_.top();
    undoStack_.pop();
    if (action.type == UndoAction::Type::Add) {
        int index = findLinearIndex(action.after.id);
        if (index >= 0) records_.eraseAt(static_cast<std::size_t>(index));
        recordHistory("Undo: add " + std::to_string(action.after.id));
    } else if (action.type == UndoAction::Type::Update) {
        int index = findLinearIndex(action.before.id);
        if (index >= 0) records_[static_cast<std::size_t>(index)] = action.before;
        recordHistory("Undo: update " + std::to_string(action.before.id));
    } else {
        records_.pushBack(action.before);
        recordHistory("Undo: delete " + std::to_string(action.before.id));
    }
    rebuildIndexes();
    message = "Last operation undone.";
    return true;
}

bool Database::findStudent(int id, Student& student) const {
    std::size_t index = 0;
    if (!idIndex_.find(id, index) || index >= records_.size()) return false;
    student = records_[index];
    return true;
}

std::vector<Student> Database::allStudents() const {
    std::vector<Student> result;
    for (std::size_t i = 0; i < records_.size(); ++i) result.push_back(records_[i]);
    return result;
}

std::vector<Student> Database::studentsSortedByName() const {
    std::vector<Student> result = allStudents();
    // Selection sort by student name.
    for (std::size_t i = 0; i < result.size(); ++i) {
        std::size_t smallest = i;
        for (std::size_t j = i + 1; j < result.size(); ++j)
            if (result[j].name < result[smallest].name) smallest = j;
        if (smallest != i) std::swap(result[i], result[smallest]);
    }
    return result;
}

std::vector<int> Database::orderedIds() const {
    std::vector<int> result;
    orderedIds_.inorder([&result](const int& id) { result.push_back(id); });
    return result;
}

std::vector<std::string> Database::recentHistory() const {
    std::vector<std::string> result;
    history_.forEach([&result](const std::string& item) {
        if (result.size() < 10) result.push_back(item);
    });
    return result;
}

bool Database::queueLookup(int id, std::string& message) {
    if (!lookupQueue_.enqueue(id)) { message = "Lookup queue is full."; return false; }
    message = "Lookup request added to queue.";
    return true;
}

bool Database::processNextLookup(std::string& message) {
    int id = 0;
    if (!lookupQueue_.dequeue(id)) { message = "Lookup queue is empty."; return false; }
    Student student;
    if (findStudent(id, student)) message = "Queued lookup found: " + studentToString(student);
    else message = "Queued lookup: student ID " + std::to_string(id) + " was not found.";
    return true;
}

bool Database::addRelationship(int firstId, int secondId, std::string& message) {
    int firstIndex = findLinearIndex(firstId), secondIndex = findLinearIndex(secondId);
    if (firstIndex < 0 || secondIndex < 0) { message = "Both student IDs must exist."; return false; }
    // Graph vertices use current record positions. Existing edges remain for this session.
    relationships_.ensureSize(records_.size());
    if (!relationships_.addEdge(firstIndex, secondIndex)) { message = "Invalid relationship."; return false; }
    message = "Relationship added (graph is session-only).";
    return true;
}

std::vector<int> Database::traverseRelationships(int startId, bool breadthFirst) const {
    std::vector<int> result;
    int start = findLinearIndex(startId);
    if (start < 0) return result;
    std::vector<int> indices = breadthFirst ? relationships_.bfs(start) : relationships_.dfs(start);
    for (int index : indices)
        if (index >= 0 && static_cast<std::size_t>(index) < records_.size())
            result.push_back(records_[static_cast<std::size_t>(index)].id);
    return result;
}

bool Database::addWeightedRelationship(int firstId, int secondId, int weight, std::string& message) {
    int a=findLinearIndex(firstId), b=findLinearIndex(secondId);
    if(a<0||b<0){message="Both student IDs must exist.";return false;}
    weightedRelationships_.ensureSize(records_.size());
    if(!weightedRelationships_.addEdge(a,b,weight)){message="Use two different students and a non-negative distance.";return false;}
    message="Weighted connection added.";return true;
}

std::vector<int> Database::shortestRelationshipDistances(int startId) const {
    int start=findLinearIndex(startId);if(start<0)return {};
    std::vector<int> distances=weightedRelationships_.shortestDistances(start);
    for(std::size_t i=0;i<distances.size();++i)if(distances[i]>=1000000000)distances[i]=-1;
    return distances;
}

std::string Database::benchmarkSearch(int id) const {
    using Clock = std::chrono::steady_clock;
    volatile int sink = -1;
    auto start = Clock::now();
    for (int repeat = 0; repeat < 2000; ++repeat) sink = findLinearIndex(id);
    auto linearTime = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();

    std::vector<int> ids;
    for (std::size_t i = 0; i < records_.size(); ++i) ids.push_back(records_[i].id);
    std::sort(ids.begin(), ids.end());
    start = Clock::now();
    for (int repeat = 0; repeat < 2000; ++repeat) sink = binarySearch(ids.data(), ids.size(), id);
    auto binaryTime = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();

    std::size_t foundIndex = 0;
    start = Clock::now();
    for (int repeat = 0; repeat < 2000; ++repeat) {
        std::size_t temp = 0;
        if (idIndex_.find(id, temp)) foundIndex = temp;
    }
    auto hashTime = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
    (void)sink; (void)foundIndex;

    std::ostringstream out;
    out << "Search benchmark (2,000 repeated lookups; microseconds)\n"
        << "Linear search: " << linearTime << "\n"
        << "Binary search (sorted IDs): " << binaryTime << "\n"
        << "Hash lookup: " << hashTime << "\n"
        << "Note: small-data timings vary by machine and are illustrative.";
    return out.str();
}

bool Database::load(const std::vector<Student>& students, std::string& message) {
    DynamicArray<Student> candidate;
    for (const Student& student : students) {
        std::string reason;
        if (!isValidStudent(student, reason)) { message = reason; return false; }
        for (std::size_t i = 0; i < candidate.size(); ++i)
            if (candidate[i].id == student.id) { message = "Duplicate ID in data file."; return false; }
        candidate.pushBack(student);
    }
    records_ = std::move(candidate);
    rebuildIndexes();
    relationships_.reset(records_.size());
    weightedRelationships_.reset(records_.size());
    undoStack_.clear();
    message = "Loaded " + std::to_string(records_.size()) + " student record(s).";
    return true;
}
