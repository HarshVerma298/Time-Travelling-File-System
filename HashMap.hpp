#pragma once
#include <vector>
#include <list>
#include <string>
#include <utility> 

using namespace std;

/* I have implemented a simple hash map using separate chaining for collision resolution.
   The hash function is based on polynomial rolling hash to minimize collisions.
   The keys are converted to strings for uniform handling, allowing both integer and string keys.
   This is done because I am using both integer keys (for version IDs) and string keys (for file names).
   An alternative approach could have been to use differenet hash functions for different key types.
   The hash map supports insertion, retrieval, and deletion of key-value pairs.
   This implementation assumes that the Address_Type is a pointer type (e.g., TreeNode*).
*/

template<typename Key_Type,typename Address_Type>

class HashMap{
    public:
        static const int N = 1000;
        //Collision resolution using separate chaining. Thats why list of pairs.
        vector<list<pair<string,Address_Type>>> hash_table;

        //lomg long to avoid overflow for large strings
        long long hash(string &key){
            long long hash_value_calc=0;
            long long p=31;
            long long mod=1000000009LL;
            long long p_pow=1;
            for (char c : key) {
                hash_value_calc=(hash_value_calc+(c+1)*p_pow)%mod;  // Simple polynomial rolling hash
                p_pow=(p_pow*p)%mod;
            }
            return ((hash_value_calc%N+N)%N);  // Ensure non-negative index and within table size
        }

        string key_To_String(int key) {
            return to_string(key);  // Convert integer key to string
        }

        string key_To_String(const string &key) {
            return key;
        }

        HashMap(){
            hash_table.resize(N);
        }

        void Insert_to_map(Key_Type key,Address_Type value){
            string keyStr = key_To_String(key);
            int idx=hash(keyStr);
            for (auto& p : hash_table[idx]) {
                if (p.first==keyStr) {
                    p.second=value;  // update existing key
                    return;
                }
            }
            hash_table[idx].emplace_back(keyStr, value);  // insert new key
        }

        Address_Type get(Key_Type key) {
            string keyStr=key_To_String(key);
            int idx = hash(keyStr);
            for (auto& p : hash_table[idx]) {
                if (p.first==keyStr)
                    return p.second;   // return the value if key found. Address type is pointer type
            }
            return nullptr;  // if not found
        }

        void remove(Key_Type key) {
            string keyStr=key_To_String(key);
            int idx=hash(keyStr);

            for (auto it = hash_table[idx].begin(); it != hash_table[idx].end(); ++it) {
                if (it->first == keyStr) {    // key found
                    hash_table[idx].erase(it);  // erase the key-value pair
                    return;
                }
            }
        }
};