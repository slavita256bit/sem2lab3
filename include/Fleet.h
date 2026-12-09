#pragma once
#include "BinaryTree.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"

enum class FileFormat
{
    Text = 1,
    Binary
};

class Fleet
{
private:
    BinaryTree<DumpTruck> dump_trucks;                                                               // Самосвалы
    BinaryTree<Bus> buses;                                                                           // Автобусы
    BinaryTree<Trolleybus> trolleybuses;                                                             // Троллейбусы

public:
    BinaryTree<DumpTruck>& get_dump_trucks();                                                        // Дерево самосвалов
    BinaryTree<Bus>& get_buses();                                                                    // Дерево автобусов
    BinaryTree<Trolleybus>& get_trolleybuses();                                                      // Дерево троллейбусов

    void load(FileFormat format, const String& path);                                                // Загрузка всех деревьев
    void save(FileFormat format, const String& path) const;                                         // Сохранение всех деревьев

    friend std::istream& operator>>(std::istream& stream, Fleet& fleet);
    friend std::ostream& operator<<(std::ostream& stream, const Fleet& fleet);
    friend std::istream& read_binary(std::istream& stream, Fleet& fleet);
    friend std::ostream& write_binary(std::ostream& stream, const Fleet& fleet);
};
