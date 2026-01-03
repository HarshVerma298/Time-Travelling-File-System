#include "File.hpp"
#include <iostream>

using namespace std;

extern Heap<std::pair<int, File*>> Heap_version;
extern Heap<std::pair<time_t, File*>> Heap_modification;

//Funtionality implementations of the member functions of File class.

File::File(const string& fname){
    file_name=fname;// Storing the name of the file as well. Taken in the constructor as parameter.
    root=create_node(0,nullptr);  //Parent of root is nullptr

    // Root is always a snapshot
    // Root is not provided with content. 
    root->is_snapshot=true;
    root->message="Root created and snapshot by default.";  

    root->snapshot_timestamp=time(nullptr);
    last_modification_time=time(nullptr);
    active_version=root;
    total_versions=1;
    // Insert the file into both heaps
    Heap_version.insert({total_versions,this});
    Heap_modification.insert({last_modification_time,this});
    version_map.Insert_to_map(0,root);  // Map version 0 to root
}

File::~File(){
    delete_tree(root); // Recursively delete the tree to free memory
}

void File::delete_tree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    for (TreeNode* child : node->children) {
        delete_tree(child);
    }
    // Delete the node itself after its children are gone
    delete node;
}

string File::Read(){
    return active_version->content;  // Return the content of the active version
}

void File::Insert(string &content_to_add){
    if (active_version->is_snapshot==true){   // If current version is a snapshot, create a new child version
        TreeNode* temp = create_node(total_versions,active_version);

        //content is appended to the content of the active version in the new version
        temp->content=active_version->content;
        temp->content=temp->content+content_to_add;
        active_version->children.push_back(temp);
        version_map.Insert_to_map(total_versions,temp);
        last_modification_time=time(nullptr);
        total_versions+=1;
        // Update the heaps with new total versions and last modification time
        Heap_version.Update_heap(key,{total_versions,this});
        Heap_modification.Update_heap(key_modification,{last_modification_time,this});
        active_version=temp;
    }
    else{
        active_version->content=active_version->content+content_to_add;
        last_modification_time=time(nullptr);
        Heap_modification.Update_heap(key_modification,{last_modification_time,this});
    }
}

void File::Update(string content_to_modify){
    //same logic as insert
    if (active_version->is_snapshot==true){
        TreeNode* temp = create_node(total_versions,active_version);
        //content is replaced in the new version
        temp->content=content_to_modify;
        active_version->children.push_back(temp);
        version_map.Insert_to_map(total_versions,temp);// Map new version
        total_versions+=1;
        last_modification_time=time(nullptr);  // Update last modification time
        // Update the heaps with new total versions and last modification time
        Heap_version.Update_heap(key,{total_versions,this});
        Heap_modification.Update_heap(key_modification,{last_modification_time,this});
        active_version=temp;
    }
    else{
        active_version->content=content_to_modify;
        last_modification_time=time(nullptr);
        Heap_modification.Update_heap(key_modification,{last_modification_time,this});
    }
}

void File::Snapshot(string &add_message){
    if (active_version->is_snapshot==true){
        cout<<" Already a snapshot. No new snapshot created."<<endl; //error message
        return;
    }
    active_version->snapshot_timestamp=time(nullptr);
    active_version->is_snapshot=true;
    active_version->message=add_message;
    snapshotted_versions.push_back(active_version);
}

//Using Funtion Overloading for Rollback function if version id is provided or not.
void File::Rollback(int Version_ID){
    if (version_map.get(Version_ID)==nullptr){
        cout<<" Incorrect Version Id"<<endl;  //error message
        return;
    }
    else{
        active_version=version_map.get(Version_ID);   // Set active version to the specified version
    }
    
}

void File::Rollback(){  // Rollback to parent version
    if (active_version!=root){
        active_version=active_version->parent;
    }
    else{
        cout<<" Rollback not possible. Present at Root."<<endl;   //Present at root error message
    }
}

void File::History(){
    //Assumed that output is expected from root to active version(chronological order)
    TreeNode* temp=active_version;
    vector<TreeNode*> path_snapshots;
    if (temp->is_snapshot==true){   // If active version is a snapshot, include it. else start from parent
            path_snapshots.push_back(temp);
            temp=temp->parent;
    }
    else{
        temp=temp->parent;
    }
    while(temp!=nullptr){
        path_snapshots.push_back(temp);
        temp=temp->parent;
    }
    for (int i=path_snapshots.size()-1;i>=0;i--){
        // Display version details
        cout<<"Version "<<path_snapshots[i]->version_id<<endl;  //Version ID
        cout<<ctime(&path_snapshots[i]->snapshot_timestamp);   // Snapshot Timestamp
        cout<<"Message: "<<path_snapshots[i]->message<<endl;   //Snapshot message
        cout<<endl;
    }
}