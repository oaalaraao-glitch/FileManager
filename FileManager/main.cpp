#include <iostream>
#include <windows.h>

#include "file_manager.h"

int main() 
{
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");

    FileManager fm;

    while (true) 
    {
        std::cout << "\n Файловый менеджер  " << std::endl;

        std::cout << "1 Показать содержимое" << std::endl;

        std::cout << "2 Создать папку" << std::endl;

        std::cout << "3 Создать файл" << std::endl;

        std::cout << "4 Удалить" << std::endl;

        std::cout << "5 Переименовать" << std::endl;

        std::cout << "6 Копировать" << std::endl;

        std::cout << "7 Размер файла/папки" << std::endl;

        std::cout << "8 Поиск по маске" << std::endl;

        std::cout << "0 Выход" << std::endl;

        

        int choice;
        std::cin >> choice;

        if (choice == 0) break;

        else if (choice == 1) fm.showContents();

        else if (choice == 2) fm.createFolder();

        else if (choice == 3) fm.createFile();

        else if (choice == 4) fm.removeItem();

        else if (choice == 5) fm.renameItem();

        else if (choice == 6) fm.copyItem();

        else if (choice == 7) fm.showSize();


        else if (choice == 8) fm.searchByMask();

        else std::cout << "Нет такого пункта." << std::endl;
    }
    return 0;
}

