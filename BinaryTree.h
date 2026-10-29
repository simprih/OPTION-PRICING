#pragma once
#include <vector>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <string>


template <typename T> 
class BinaryTree
{
    private:
    int _depth = 0;
    std::vector<std::vector<T>> _tree;

    // Create a function verifying indices validity 
    void checkIndices(int n, int i) const
    {
        if(n > _depth || n < 0) {throw std::out_of_range("BinaryTree: the step chosen is out of the range");}
        if(i > n || i < 0) {throw std::out_of_range("BinaryTree: the node chosen is out of the range");}
    }

    public:
    BinaryTree() {setDepth(0);} // default constructor

    void setDepth(int depth) 
    {
        if(depth<0) {throw std::invalid_argument("BinaryTree: depth must be nonnegative");}
        _depth = depth;
        _tree.resize(depth+1); // a tree of depth n contains n+1 steps
        for (int n = 0; n < depth+1; n++)
        {
            _tree[n].resize(n+1); // each step contains n+1 nodes 
        }  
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
        // First version, steps version
        for (int n = 0; n <= _depth; n++)
        {
            for (int i = 0; i <= n; i++)
            {
                std::cout << _tree[n][i] << " ";
            }
            std::cout << "\n";
        }

        std::cout << "\n";

        // Largeur d'une case : calculée à partir de la valeur la plus longue
        int maxLen = 0;
        for (int n = 0; n <= _depth; n++)
        {
            for (int i = 0; i <= n; i++)
            {
                std::ostringstream oss;
                oss << _tree[n][i];
                maxLen = std::max(maxLen, static_cast<int>(oss.str().size()));
            }
        }
        int w = std::max(6, maxLen + 2); // space length for each node value, at least 6 + 2 spaces
        if (w % 2 != 0) {w++;} // w must be pair so that w/2 shows out well

        // Second version, triangle display
        for (int n = 0; n <= _depth; n++)
        {
            for (int k = 0; k < (_depth - n) * w/2; k++) {std::cout << " ";} // add the right amount of space for each step
            for (int i = 0; i <= n; i++)
            {
                std::ostringstream oss;
                oss << _tree[n][i]; // convert the node value into a string
                std::string s = oss.str();
                int left = std::max(0, (w - static_cast<int>(s.size())-1) / 2); // get the left spaces
                int right = std::max(0, w - static_cast<int>(s.size()) - left); // get the right spaces
                std::cout << std::string(left, ' ') << s << std::string(right, ' ');
            }
            std::cout << "\n";

            if (n < _depth)
            {
                for (int k = 0; k < (_depth - n) * w / 2; k++) {std::cout << " ";}
                for (int i = 0; i <= n; i++)
                {
                    std::cout << "/" << std::string(w - 3, ' ') << "\\ ";
                }
                std::cout << "\n";
            }
        }
        std::cout << "\n";
    }

};