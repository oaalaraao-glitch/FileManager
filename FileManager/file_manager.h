#pragma once
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

class FileSystemNode
{
public:
    std::string name;


    FileSystemNode() {};
    FileSystemNode(const std::string& n) : name{ n } {};

    virtual void showInfo() = 0;

    virtual ~FileSystemNode() = default; 


   
};
class File : public FileSystemNode
{
public:
    File(const std::string& n) :FileSystemNode{ n } {}

    void showInfo() override;
};
class Folder : public FileSystemNode
{
public:
    Folder( const std::string& n) : FileSystemNode{ n } {}

    void showInfo() override;
    
};
class FileManager
{
public:
    // 1. Показ содержимого
    void showContents();
    // 2. Создание папки
    void createFolder();
    // 3. Создание файла
    void createFile();
    // 4. Удаление
    void removeItem();
    // 5. Переименование
    void renameItem();
    // 6. Копирование
    void copyItem();
    // 7. Размер
    void showSize();
    // 8. Поиск по маске
    void searchByMask();
};