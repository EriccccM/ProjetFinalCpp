#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <stdexcept>

template <typename T>
class BinaryTree {
private:
    int _depth;
    std::vector<std::vector<T>> _tree;

public:
    BinaryTree() : _depth(0) { setDepth(0); }

    void setDepth(int depth) {
        if (depth < 0)
            throw std::invalid_argument("BinaryTree: depth must be nonnegative");
        _depth = depth;
        _tree.resize(static_cast<size_t>(depth) + 1);
        for (int n = 0; n <= depth; ++n)
            _tree[n].resize(static_cast<size_t>(n) + 1);
    }

    void setNode(int n, int i, T value) {
        if (n < 0 || n > _depth || i < 0 || i > n)
            throw std::out_of_range("BinaryTree::setNode: invalid index");
        _tree[n][i] = value;
    }

    T getNode(int n, int i) const {
        if (n < 0 || n > _depth || i < 0 || i > n)
            throw std::out_of_range("BinaryTree::getNode: invalid index");
        return _tree[n][i];
    }

    void display() const {
        // 1) affichage niveau par niveau
        for (int n = 0; n <= _depth; ++n) {
            for (int i = 0; i <= n; ++i) {
                std::cout << _tree[n][i];
                if (i < n) std::cout << " ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";

        // 2) affichage en pyramide
        std::vector<std::vector<std::string>> s(_depth + 1);
        size_t w = 1;
        for (int n = 0; n <= _depth; ++n)
            for (int i = 0; i <= n; ++i) {
                std::ostringstream oss;
                oss << _tree[n][i];
                s[n].push_back(oss.str());
                w = std::max(w, s[n].back().size());
            }
        const size_t u = w + 1;
        const size_t width = 2 * static_cast<size_t>(_depth) * u + w;

        for (int n = 0; n <= _depth; ++n) {
            std::string line(width, ' ');
            for (int i = 0; i <= n; ++i) {
                size_t start = static_cast<size_t>(_depth - n) * u + 2 * static_cast<size_t>(i) * u;
                line.replace(start, s[n][i].size(), s[n][i]);
            }
            std::cout << line << "\n";

            if (n < _depth) {
                std::string conn(width, ' ');
                for (int i = 0; i <= n; ++i) {
                    size_t start = static_cast<size_t>(_depth - n) * u + 2 * static_cast<size_t>(i) * u;
                    size_t c = start + w / 2;
                    conn[c - 1] = '/';
                    conn[c + 1] = '\\';
                }
                std::cout << conn << "\n";
            }
        }
    }
};
