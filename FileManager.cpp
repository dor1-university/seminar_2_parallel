#include "FileManager.hpp"
#include "Student.hpp"
#include <fstream>
#include <cstring>
#include <cstdint>

namespace {
    const char SIGNATURE[8] = {'G', 'R', 'P', 'F', '\x00', '\x00', '\x00', '\x00'};

    void writeString(std::ofstream& out, const std::string& s) {
        uint32_t len = static_cast<uint32_t>(s.size());
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(s.data(), len);
    }

    bool readString(std::ifstream& in, std::string& s) {
        uint32_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        if (!in || len > 10000) return false;
        s.resize(len);
        if (len > 0)
            in.read(&s[0], len);
        return in.good();
    }
}

bool FileManager::saveGroup(const Group& group, const std::string& filepath) {
    std::ofstream out(filepath, std::ios::binary);
    if (!out) return false;

    out.write(SIGNATURE, 8);
    writeString(out, group.getName());
    uint32_t count = static_cast<uint32_t>(group.getStudentCount());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const Student* s : group.getStudents()) {
        writeString(out, s->getName());
        writeString(out, s->getRecordBook().getNumber());
        const std::vector<double>& grades = s->getRecordBook().getGrades();
        uint32_t gc = static_cast<uint32_t>(grades.size());
        out.write(reinterpret_cast<const char*>(&gc), sizeof(gc));
        if (!grades.empty())
            out.write(reinterpret_cast<const char*>(grades.data()), grades.size() * sizeof(double));
    }
    out.close();
    return true;
}

bool FileManager::loadGroup(Group& group, const std::string& filepath,
                            std::vector<Student*>& outStudents) {
    std::ifstream in(filepath, std::ios::binary);
    if (!in) return false;

    char sig[8];
    in.read(sig, 8);
    if (!in || std::memcmp(sig, SIGNATURE, 8) != 0) return false;

    std::string groupName;
    if (!readString(in, groupName)) return false;
    group.clear();
    group.setName(groupName);

    uint32_t count;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in) return false;

    for (uint32_t i = 0; i < count; ++i) {
        std::string name, recordNumber;
        if (!readString(in, name) || !readString(in, recordNumber)) return false;
        uint32_t gradeCount;
        in.read(reinterpret_cast<char*>(&gradeCount), sizeof(gradeCount));
        if (!in || gradeCount > 1000) return false;

        Student* st = new Student(name, recordNumber);
        for (uint32_t j = 0; j < gradeCount; ++j) {
            double g;
            in.read(reinterpret_cast<char*>(&g), sizeof(g));
            if (!in) { delete st; return false; }
            st->addGrade(g);
        }
        group.addStudent(st);
        outStudents.push_back(st);
    }
    in.close();
    return true;
}
