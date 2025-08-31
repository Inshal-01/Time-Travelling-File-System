#include <iostream>
#include "tree.hpp"
#include <unordered_map>

using namespace std;


class File
{
    public:
    TreeNode* root;
    TreeNode* active_version;
    int total_versions;
    unordered_map<int,TreeNode*> version_map;



    File(string message)
    {
        root = new TreeNode(message);
        active_version = root;
        total_versions = 1;
        version_map[0] = root;
    }
};