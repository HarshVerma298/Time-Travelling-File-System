#pragma once 
#include <string>
#include <vector>
#include <ctime>
using namespace std;

class TreeNode{
    public:
        // Data members of the TreeNode
        int version_id;
        string content;
        string message;
        time_t created_timestamp;
        time_t snapshot_timestamp;
        TreeNode* parent;
        vector<TreeNode*> children;
        bool is_snapshot;

        TreeNode(){
            version_id=0;
            content="";
            message="";
            created_timestamp=time(nullptr);
            parent=nullptr;
            children={};
            is_snapshot=false;
        }
};

// Function to create a new TreeNode
inline TreeNode* create_node(int version, TreeNode* Parent){
    TreeNode* temp = new TreeNode;
    temp->version_id=version;
    temp->parent=Parent;
    temp->created_timestamp=time(nullptr);
    return temp;
}