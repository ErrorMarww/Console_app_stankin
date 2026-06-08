#include "FileMang.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

FileManager::FileManager() { 
    currentPath = fs::current_path();
    cursorPosition = 0;
    mode = Mode::FileManager;

    loadDirectory();
}

void FileManager::loadDirectory(){
    items.clear();

    for (const auto& entry : fs::directory_iterator(currentPath)) {
        items.push_back(entry);
    }

    cursorPosition = 0;
}

void FileManager::run(){
    while (mode != Mode::Exit){
        draw();

        int key = _getch();

        if (key == 27) {
            mode = Mode::Exit;
        }

        else if (key == 224) {
            int arrow = _getch();
            if (arrow == 72){
                if (cursorPosition > 0){
                    cursorPosition--;
                }
            }

            else if (arrow == 80){
                if (cursorPosition < static_cast<int> (items.size()) - 1){
                    cursorPosition++;
                }
            }
            else if (arrow == 83){
                if (!items.empty())
                {
                    fs::path target = items[cursorPosition].path();

                    try
                    {
                        if (items[cursorPosition].is_directory())
                        {
                            fs::remove_all(target);
                        }
                        else
                        {
                            fs::remove(target);
                        }

                        loadDirectory();
                    }
                    catch (...)
                    {
                    }
                }
            }
        }
        else if (key ==13) {
            if (!items.empty() && items[cursorPosition].is_directory()){
                currentPath = items[cursorPosition].path();
                loadDirectory();
            }
        }
        else if (key == 8){
            if (currentPath.has_parent_path()){
                currentPath = currentPath.parent_path();
                loadDirectory();
            }
        }
        else if (key == 'm' || key == 'M') {
            if (!items.empty())
            {
                markedItem = items[cursorPosition].path();
                hasMarkedItem = true;
            }
        }
        
        else if ((key == 'c' || key == 'C') && hasMarkedItem){
            try
            {
                fs::path destination =
                    currentPath / markedItem.filename();

                if (fs::is_directory(markedItem))
                {
                    fs::copy(
                        markedItem,
                        destination,
                        fs::copy_options::recursive
                    );
                }
                else
                {
                    fs::copy_file(
                        markedItem,
                        destination,
                        fs::copy_options::overwrite_existing
                    );
                }

                loadDirectory();
            }
            catch (...)
            {
            }
        }
        else if ((key == 'x' || key == 'X') && hasMarkedItem){
            try
            {
                fs::path destination =
                    currentPath / markedItem.filename();

                fs::rename(markedItem, destination);

                hasMarkedItem = false;

                loadDirectory();
            }
            catch (...)
            {
            }
        }
    }
}

void FileManager::draw(){
    system("cls");

    cout << "Текущая папка:" << currentPath << endl;
    if (hasMarkedItem) {
        cout << "Отмечено: "
            << markedItem.filename().string()
            << endl;
    }
    cout << endl; 

    for ( size_t i = 0; i < items.size(); i++){
        if ( i == cursorPosition) {
            cout << "> ";
        }
        else {
            cout << " ";
        }

        cout << items[i].path().filename().string();

        if (items[i].is_directory()){
            cout << " [DIR]";
        }
        cout << endl;
    }

    cout << endl;

    cout << "↑ ↓ - движение" << endl;
    cout << "Enter - открыть" << endl;
    cout << "Backspace - назад" << endl;
    cout << "M - отметить" << endl;
    cout << "C - копировать" << endl;
    cout << "X - переместить" << endl;
    cout << "Del - удалить" << endl;
    cout << "ESC - выход" << endl;
}
