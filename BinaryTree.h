#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class BinaryTree
{
private:
    int _depth = 0;
    std::vector<std::vector<T>> _tree;

    void checkIndices(int n, int i) const
    {
        if (n < 0 || n > _depth || i < 0 || i > n)
        {
            throw std::out_of_range("Indice hors de l'arbre");
        }
    }

public:
    BinaryTree()
    {
        setDepth(0);
    }

    void setDepth(int depth)
    {
        if (depth < 0)
        {
            throw std::invalid_argument("La profondeur doit etre positive ou nulle");
        }

        const std::size_t dernierNiveau = depth;
        //pour que les lignes aillent jusqu'a la profondeur
        _tree.resize(dernierNiveau + 1);

        for (std::size_t i = 0; i <= dernierNiveau; i++)
        {
            //à la ligne i il y'a i + 1 cases (genre baisse puis hausse = hausse puis baisse, soit -1 + 2 = 1 noeuds en + à chaque lignes)
            _tree[i].resize(i + 1);
        }
        _depth = depth;
    }

    void setNode(int n, int i, T value)
    {
        checkIndices(n, i);
        _tree[n][i] = value;
    }

    T getNode(int n, int i) const
    {
        checkIndices(n, i);
        return _tree[n][i];
    }

    void display() const
    {
        for (int n = 0; n <= _depth; n++)
        {
            for (int i = 0; i <= n; i++)
            {
                std::cout << _tree[n][i] << ' ';
            }
            std::cout << '\n';
        }
    }
};

