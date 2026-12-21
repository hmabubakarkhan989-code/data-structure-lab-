#ifndef CAMPUSCORE_FILE_MANAGER_HPP
#define CAMPUSCORE_FILE_MANAGER_HPP

#include "database.hpp"
#include <string>
#include <vector>

bool loadStudents(const std::string& path, std::vector<Student>& students, std::string& message);
bool saveStudents(const std::string& path, const std::vector<Student>& students, std::string& message);

#endif
