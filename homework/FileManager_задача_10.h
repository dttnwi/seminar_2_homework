#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
using namespace std;

#pragma pack(push, 1)
struct FileHeader {
    char signature[4];
    int version;
    int studentCount;
};
#pragma pack(pop)

// forward declaration
class Student;

class FileManager {
public:
    static bool saveToFile(const vector<Student*>& students, int kolvo_pred, const string& filename);
    static bool loadFromFile(vector<Student*>& students, int& kolvo_pred, const string& filename);
};

#endif