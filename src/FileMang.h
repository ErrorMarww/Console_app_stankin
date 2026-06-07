#pragma once 

#include <filesystem>
#include <vector>
#include <windows.h>
#include "Mode.h"

namespace fs = std::filesystem;

class FileManager {
private: 
    fs::path currentPath;
    std::vector<fs::directory_entry> items;

    int cursorPosition;
    Mode mode;

    fs::path markedItem;
    bool hasMarkedItem = false;

public:
    FileManager();

    void run();

private:
    void loadDirectory();
    void draw();
};