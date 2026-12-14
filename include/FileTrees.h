#pragma once
#include "BinaryTree.h"
#include <iostream>

enum class FileFormat { Text, Binary };

template<typename T>
void read_tree(std::istream& stream, BinaryTree<T>& tree, FileFormat format);

template<typename T>
void write_tree(std::ostream& stream, const BinaryTree<T>& tree, FileFormat format);
