#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include "Group.hpp"
#include "Student.hpp"
#include <string>
#include <vector>

class FileManager {
public:
    static bool saveGroup(const Group& group, const std::string& filepath);
    static bool loadGroup(Group& group, const std::string& filepath,
                         std::vector<Student*>& outStudents);
};

#endif

