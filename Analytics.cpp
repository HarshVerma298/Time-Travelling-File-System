#include "Analytics.hpp"
#include "Heap.hpp" 
#include "File.hpp" 
#include <iostream>
#include <vector>

using namespace std;

extern Heap<std::pair<int, File*>> Heap_version;
extern Heap<std::pair<time_t, File*>> Heap_modification;

void Biggest_Trees(int num){
    if (num>Heap_version.heap_vector.size()){
        cout<<" Not enough files"<<endl; // Error handling
        return;
    }
    else{
        vector<pair<int,File*>> temp;   // Temperory vector to store removed elements
        for (int i=0;i<num;i++){
            pair<int,File*> max_elem=Heap_version.getMax();
            // Format of the output: number of versions followed by file name
            cout<<max_elem.first<<" "<<max_elem.second->file_name<<endl;  
            temp.push_back(max_elem);
            Heap_version.Delete_max();  // Remove max element from heap
        }
        for (int i=0;i<temp.size();i++){
            Heap_version.insert(temp[i]);  // Reinsert elements back into the heap
        }
    }
}

void Most_Recently_Modified(int num){
    if (num>Heap_modification.heap_vector.size()){
        cout<<" Not enough files"<<endl;  // Error handling
        return;
    }
    else{
        vector<pair<time_t,File*>> temp;  // Temperory vector to store removed elements
        for (int i=0;i<num;i++){
            pair<time_t,File*> max_elem=Heap_modification.getMax();  // Get max element
            //Format of the output: 
            cout<<ctime(&max_elem.first);             //time
            cout<<max_elem.second->file_name<<endl;   //file name
            cout<<endl;                               //blank line for readability
            temp.push_back(max_elem);
            Heap_modification.Delete_max();
        }
        for (int i=0;i<temp.size();i++){
            Heap_modification.insert(temp[i]);  // Reinsert elements back into the heap
        }
    }
}