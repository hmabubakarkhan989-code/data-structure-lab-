#include "file_manager.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>

bool loadStudents(const std::string& path, std::vector<Student>& students, std::string& message) {
    students.clear();
    std::ifstream input(path);
    if (!input) {
        message = "No existing data file found; starting with an empty database.";
        return true;
    }
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        std::stringstream parser(line);
        std::string idText, name, department, semesterText, cgpaText, extra;
        if (!std::getline(parser, idText, '|') || !std::getline(parser, name, '|') ||
            !std::getline(parser, department, '|') || !std::getline(parser, semesterText, '|') ||
            !std::getline(parser, cgpaText, '|') || std::getline(parser, extra, '|')) {
            message = "Invalid data format at line " + std::to_string(lineNumber) + ".";
            return false;
        }
        try {
            Student student;
            std::size_t used = 0;
            student.id = std::stoi(idText, &used);
            if (used != idText.size()) throw std::invalid_argument("id");
            student.name = name;
            student.department = department;
            used = 0; student.semester = std::stoi(semesterText, &used);
            if (used != semesterText.size()) throw std::invalid_argument("semester");
            used = 0; student.cgpa = std::stod(cgpaText, &used);
            if (used != cgpaText.size()) throw std::invalid_argument("cgpa");
            std::string reason;
            if (!isValidStudent(student, reason)) {
                message = "Invalid record at line " + std::to_string(lineNumber) + ": " + reason;
                return false;
            }
            for (const auto& existing : students) if (existing.id == student.id) {
                message = "Duplicate ID at line " + std::to_string(lineNumber) + ".";
                return false;
            }
            students.push_back(student);
        } catch (...) {
            message = "Invalid numeric value at line " + std::to_string(lineNumber) + ".";
            return false;
        }
    }
    message = "Read " + std::to_string(students.size()) + " record(s) from disk.";
    return true;
}

bool saveStudents(const std::string& path, const std::vector<Student>& students, std::string& message) {
    std::ofstream output(path, std::ios::trunc);
    if (!output) { message = "Could not open data file for writing: " + path; return false; }
    output << std::fixed << std::setprecision(2);
    for (const auto& student : students)
        output << student.id << '|' << student.name << '|' << student.department << '|'
               << student.semester << '|' << student.cgpa << '\n';
    if (!output) { message = "An error occurred while writing the data file."; return false; }
    message = "Saved " + std::to_string(students.size()) + " record(s).";
    return true;
}
