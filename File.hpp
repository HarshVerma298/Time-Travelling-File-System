#pragma once
#include "TreeNode.hpp"
#include "HashMap.hpp"
#include "Heap.hpp"

using namespace std;

class File{
    public:
        TreeNode* root;
        TreeNode* active_version;
        HashMap<int,TreeNode*> version_map;
        int total_versions;
        vector<TreeNode*> snapshotted_versions;
        string file_name;
        int key=0;
        int key_modification=0;
        time_t last_modification_time;

        File(const string& fname);
        ~File();
        void delete_tree(TreeNode* node);
        string Read();
        void Insert(string &content_to_add);    
        void Update(string content_to_modify);
        void Snapshot(string &add_message);
        void Rollback(int Version_ID);
        void Rollback();
        void History();
        
};