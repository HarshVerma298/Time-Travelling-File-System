#pragma once
#include <vector>
#include <utility> 
#include <iostream>

using namespace std;
class File; // Forward declaration

/* I have modified the heap according to the assignement requirements.
   The heap now stores pairs where the first element is either the version count or the last modification time,
   and the second element is a pointer to the corresponding File object.
   This allows us to efficiently retrieve and update the File objects in the heap.
   This was done as I am storing the indices of the files in the File class itself. 
   An alternative approach could have been to use a map to store the indices externally.
*/

enum HeapType { VERSION, MODIFICATION };  //specify the type of heap

template<typename T>

// Create a max heap
class Heap{

    public:
        vector<T> heap_vector;
        int size=0;
        HeapType type;
        Heap(HeapType t) : type(t) { }

       void Heapify_up(int index) {
            //Building on the logic of heapify apporach as discussed in class.
            while(index>0 && heap_vector[(index-1)/2]<heap_vector[index]){
                
                swap(heap_vector[(index-1)/2], heap_vector[index]);
                // Update indices in the File objects depending on heap type
                if (type == VERSION){
                    heap_vector[(index-1)/2].second->key=(index-1)/2;
                    heap_vector[index].second->key=index;
                }
                else{
                    heap_vector[(index-1)/2].second->key_modification=(index-1)/2;
                    heap_vector[index].second->key_modification=index;
                }
                index=(index-1)/2;
            }
            if (index<0){
                index=0;
            }
        
        } 

        void Heapify_down(int index) {
            while(2*index+1<size){
                int left=2*index+1;
                int right=2*index+2;
                int largest=index;
                if (left<size && heap_vector[left]>heap_vector[largest]){
                    largest=left;
                }
                if (right<size && heap_vector[right]>heap_vector[largest]){
                    largest=right;
                }
                if (largest!=index){
                    swap(heap_vector[largest],heap_vector[index]);
                    // Update indices in the File objects depending on heap type
                    if (type == VERSION){
                        heap_vector[largest].second->key=largest;
                        heap_vector[index].second->key=index;
                    }
                    else{
                        heap_vector[largest].second->key_modification=largest;
                        heap_vector[index].second->key_modification=index;
                    }
                    
                    index=largest;
                }
                else{
                    break;
                }
            }
        }

        void insert(T value) {
            // Insert the new value at the end of the heap and heapify up
            heap_vector.push_back(value);
            size++;
            // Update indices in the File objects depending on heap type
            if (type == VERSION)
                value.second->key=size-1;
            else
                value.second->key_modification=size-1;
            Heapify_up(size - 1);
        }

        void Update_heap(int index, T new_value){
            //Using the index stored in the File object to find the position in the heap.
            if (index<0){
                cout<<" Invalid Index"<<endl;
                return;
            }
            T old_value=heap_vector[index];  // Store the old value for comparison
            heap_vector[index]=new_value;  // Update the value at the given index
            if (new_value>old_value){
                Heapify_up(index);
            }
            else{
                Heapify_down(index);
            }
        }
        
        void Delete_max() {
            if (heap_vector.empty())
                return;
            heap_vector[0] = heap_vector.back(); // Move the last element to the root
            // Update the index in the File object depending on heap type
            if (type == VERSION)
                heap_vector[0].second->key=0;
            else{
                heap_vector[0].second->key_modification=0;
            }
            heap_vector.pop_back();
            size--;
            Heapify_down(0);
        }

        T getMax(){
            if (heap_vector.empty())
                return T(); 
            return heap_vector[0];  // Return the max element
        }

        bool empty() {
            return heap_vector.empty(); // Check if the heap is empty
        }
};