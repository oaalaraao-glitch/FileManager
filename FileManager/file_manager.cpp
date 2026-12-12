#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>



class FileSystemNode
{
public:
    std::string name;
    virtual void showInfo() = 0;
    virtual ~FileSystemNode() {}
};

class File : public FileSystemNode 
{
public:
    File(std::string n) { name = n; }
    void showInfo() override 
    {
        std::cout << "файл " << name << std::endl;
    }
};

class Folder : public FileSystemNode 
{
public:
    Folder(std::string n) {   name = n; }
    void showInfo() override 
    {
        std::cout << "папка " << name << std::endl;
    }
};

class FileManager 
{
public:
    // 1. Показ содержимого
    void showContents() {
        std::cout << "\nТекущая папка: " << std::filesystem::current_path() << std::endl;
        for (auto& item : std::filesystem::directory_iterator(std::filesystem::current_path()))
        {
            FileSystemNode* node;
            if (item.is_directory()) node = new Folder(item.path().filename().string());
            else node = new File(item.path().filename().string());
            node->showInfo();
            delete node;
        }
    }

    // 2. Создание папки
    void createFolder() 
    {
        std::string name;
        std::cout << "Имя папки: "; std::cin >> name;
        if (std::filesystem::create_directory(name))

            std::cout << "Папка создана!" << std::endl;

        else std::cout << "Ошибка: папка уже существует." << std::endl;
    }

    // 3. Создание файла
    void createFile() 
    {
        std::string name;
        std::cout << "Имя файла (например test.txt): "; std::cin >> name;
        std::ofstream f(name);
        if (f.is_open()) 
        {
            std::cout << "Файл создан!" << std::endl;
            f.close();
        }
        else std::cout << "Ошибка создания." << std::endl;
    }

    // 4. Удаление
    void removeItem() 
    {
        std::string name;
        std::cout << "Что удалить? ";
        std::cin >> name;
        if (std::filesystem::remove_all(name)) std::cout << "Удалено!" << std::endl;
        else std::cout << "Не найдено." << std::endl;
    }

    // 5. Переименование
    void renameItem() 
    {
        std::string oldName, newName;
        std::cout << "Старое имя: ";
        std::cin >> oldName;
        std::cout << "Новое имя: "; 
        std::cin >> newName;
        if (std::filesystem::exists(oldName))
        {
            std::filesystem::rename(oldName, newName);
            std::cout << "Переименовано!" << std::endl;
        }
        else std::cout << "Ошибка: не найдено." << std::endl;
    }

    // 6. Копирование
    void copyItem() 
    {
        std::string source, dest;
        std::cout << "Что копируем? ";
        std::cin >> source;
        std::cout << "Новое имя (копия): ";
        std::cin >> dest;
        try 
        {
            std::filesystem::copy(source, dest, std::filesystem::copy_options::recursive);
            std::cout << "Скопировано!" << std::endl;
        }
        catch (...) 
        {
            std::cout << "Ошибка копирования." << std::endl;
        }
    }

    // 7. Размер
    void showSize() 
    {
        std::string name;
        std::cout << "Имя файла/папки: "; std::cin >> name;
        if (!std::filesystem::exists(name))
        {
            std::cout << "Не найдено." << std::endl;
            return;
        }

        uintmax_t size = 0;
        if (std::filesystem::is_directory(name)) 
        {
            for (auto& item : std::filesystem::recursive_directory_iterator(name)) 
            {
                if (std::filesystem::is_regular_file(item)) size += std::filesystem::file_size(item);
            }
        }
        else 
        {
            size = std::filesystem::file_size(name);
        }
        std::cout << "Размер: " << size << " байт" << std::endl;
    }

    // 8. Поиск по маске
    void searchByMask() 
    {
        std::string mask;
        std::cout << "Введите маску (например, *.txt): "; 
        std::cin >> mask;
        std::cout << "Результаты поиска:" << std::endl;

        for (auto& item : std::filesystem::recursive_directory_iterator(std::filesystem::current_path())) 
        {
            std::string filename = item.path().filename().string();
            if (mask == "*.*" || filename.find(mask.substr(1)) != std::string::npos) 
            {
                std::cout << item.path().string() << std::endl;
            }
        }
    }
};