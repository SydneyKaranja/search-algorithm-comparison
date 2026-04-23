#include <iostream>
#include <vector>
#include <unordered_map>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <string>
#include <cstdlib>

using namespace std;

// =============================================
// 1. LINEAR SEARCH
// =============================================
int linearSearch(const vector<int>& arr, int target) {
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// =============================================
// 2. BINARY SEARCH (Iterative)
// =============================================
int binarySearch(const vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return -1;
}

// =============================================
// 3. HASHING (using unordered_map)
// =============================================
unordered_map<int, int> buildHashTable(const vector<int>& arr) {
    unordered_map<int, int> hashTable;
    for (size_t i = 0; i < arr.size(); i++) {
        hashTable[arr[i]] = i;
    }
    return hashTable;
}

int hashSearch(const unordered_map<int, int>& hashTable, int target) {
    auto it = hashTable.find(target);
    if (it != hashTable.end()) {
        return it->second;
    }
    return -1;
}

// =============================================
// 4. ITERATIVE BST IMPLEMENTATION
// =============================================
struct Node {
    int key;
    Node* left;
    Node* right;
    
    Node(int val) : key(val), left(nullptr), right(nullptr) {}
};

Node* insertBST(Node* root, int key) {
    Node* newNode = new Node(key);
    
    if (root == nullptr) {
        return newNode;
    }
    
    Node* current = root;
    Node* parent = nullptr;
    
    while (current != nullptr) {
        parent = current;
        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    if (key < parent->key) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    
    return root;
}

bool searchBST(Node* root, int target) {
    Node* current = root;
    
    while (current != nullptr) {
        if (current->key == target) {
            return true;
        }
        else if (target < current->key) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }
    return false;
}

void deleteBST(Node* root) {
    if (root == nullptr) return;
    
    vector<Node*> stack;
    stack.push_back(root);
    
    while (!stack.empty()) {
        Node* current = stack.back();
        stack.pop_back();
        
        if (current->left) stack.push_back(current->left);
        if (current->right) stack.push_back(current->right);
        
        delete current;
    }
}

// =============================================
// TIMING FUNCTION (using clock() for compatibility)
// =============================================
double getTimeMicroseconds() {
    return (double)clock() * 1000000.0 / CLOCKS_PER_SEC;
}

// =============================================
// UTILITY FUNCTION TO DISPLAY RESULTS
// =============================================
void printComparison(double linearTime, double binaryTime, double hashTime, double bstTime) {
    cout << "\n" << string(60, '=') << endl;
    cout << "                    SEARCH TIME COMPARISON" << endl;
    cout << string(60, '=') << endl;
    
    cout << fixed << setprecision(3);
    cout << "1. Linear Search    : " << linearTime << " microseconds" << endl;
    cout << "2. Binary Search    : " << binaryTime << " microseconds" << endl;
    cout << "3. Hashing          : " << hashTime << " microseconds" << endl;
    cout << "4. BST Search       : " << bstTime << " microseconds" << endl;
    cout << string(60, '-') << endl;
    
    // Find fastest (ignore values that are 0)
    double minTime = linearTime;
    string fastest = "Linear Search";
    
    if (binaryTime > 0 && binaryTime < minTime) {
        minTime = binaryTime;
        fastest = "Binary Search";
    }
    if (hashTime > 0 && hashTime < minTime) {
        minTime = hashTime;
        fastest = "Hashing";
    }
    if (bstTime > 0 && bstTime < minTime) {
        minTime = bstTime;
        fastest = "BST Search";
    }
    
    cout << "[FASTEST] " << fastest << " (" << minTime << " microseconds per search)" << endl;
    cout << string(60, '=') << "\n" << endl;
}

// =============================================
// MAIN PROGRAM
// =============================================
int main() {
    // CONFIGURATION - Adjusted for measurable times
    const int DATASET_SIZE = 200000;       // 200k elements
    const int ITERATIONS_SLOW = 5000;      // For linear search (already slow)
    const int ITERATIONS_FAST = 500000;    // For binary/hash/bst (500k iterations!)
    
    // Create dataset: 1 to DATASET_SIZE
    cout << "\n================================================" << endl;
    cout << "  PREPARING DATA STRUCTURES..." << endl;
    cout << "  Dataset size: " << DATASET_SIZE << " elements" << endl;
    cout << "  Slow algorithms (Linear): " << ITERATIONS_SLOW << " iterations" << endl;
    cout << "  Fast algorithms (Binary/Hash/BST): " << ITERATIONS_FAST << " iterations" << endl;
    cout << "  This may take 10-20 seconds..." << endl;
    cout << "================================================\n" << endl;
    
    vector<int> data;
    data.reserve(DATASET_SIZE);
    for (int i = 1; i <= DATASET_SIZE; i++) {
        data.push_back(i);
    }
    
    // Target to search (near the end for worst-case linear)
    int target = DATASET_SIZE - 1;  // Last element
    
    // Build hash table
    cout << "Building hash table..." << endl;
    unordered_map<int, int> hashTable = buildHashTable(data);
    
    // Build BST
    cout << "Building BST (iterative)..." << endl;
    Node* root = nullptr;
    for (int val : data) {
        root = insertBST(root, val);
    }
    cout << "Ready! All data structures initialized.\n" << endl;
    
    int choice;
    
    do {
        cout << "\n" << string(50, '=') << endl;
        cout << "     SEARCH ALGORITHM COMPARISON TOOL" << endl;
        cout << string(50, '=') << endl;
        cout << "1. Linear Search" << endl;
        cout << "2. Binary Search" << endl;
        cout << "3. Hashing" << endl;
        cout << "4. BST Search" << endl;
        cout << "5. Compare ALL Algorithms" << endl;
        cout << "6. Exit" << endl;
        cout << string(50, '-') << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1: {
                double start = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_SLOW; i++) {
                    linearSearch(data, target);
                }
                double end = getTimeMicroseconds();
                double totalTime = end - start;
                double avgTime = totalTime / (double)ITERATIONS_SLOW;
                
                cout << "\n[+] Linear Search Results:" << endl;
                cout << "    Target found at index: " << linearSearch(data, target) << endl;
                cout << "    Total time (" << ITERATIONS_SLOW << " runs): " << totalTime << " microseconds" << endl;
                cout << "    Average time per search: " << avgTime << " microseconds" << endl;
                break;
            }
            
            case 2: {
                double start = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    binarySearch(data, target);
                }
                double end = getTimeMicroseconds();
                double totalTime = end - start;
                double avgTime = totalTime / (double)ITERATIONS_FAST;
                
                cout << "\n[+] Binary Search Results:" << endl;
                cout << "    Target found at index: " << binarySearch(data, target) << endl;
                cout << "    Total time (" << ITERATIONS_FAST << " runs): " << totalTime << " microseconds" << endl;
                cout << "    Average time per search: " << avgTime << " microseconds" << endl;
                break;
            }
            
            case 3: {
                double start = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    hashSearch(hashTable, target);
                }
                double end = getTimeMicroseconds();
                double totalTime = end - start;
                double avgTime = totalTime / (double)ITERATIONS_FAST;
                
                cout << "\n[+] Hashing Results:" << endl;
                cout << "    Target found at index: " << hashSearch(hashTable, target) << endl;
                cout << "    Total time (" << ITERATIONS_FAST << " runs): " << totalTime << " microseconds" << endl;
                cout << "    Average time per search: " << avgTime << " microseconds" << endl;
                break;
            }
            
            case 4: {
                double start = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    searchBST(root, target);
                }
                double end = getTimeMicroseconds();
                double totalTime = end - start;
                double avgTime = totalTime / (double)ITERATIONS_FAST;
                
                cout << "\n[+] BST Search Results:" << endl;
                cout << "    Target found: " << (searchBST(root, target) ? "Yes" : "No") << endl;
                cout << "    Total time (" << ITERATIONS_FAST << " runs): " << totalTime << " microseconds" << endl;
                cout << "    Average time per search: " << avgTime << " microseconds" << endl;
                break;
            }
            
            case 5: {
                cout << "\n========================================" << endl;
                cout << "  RUNNING COMPREHENSIVE COMPARISON" << endl;
                cout << "  Searching for target: " << target << endl;
                cout << "  Linear: " << ITERATIONS_SLOW << " iterations" << endl;
                cout << "  Binary/Hash/BST: " << ITERATIONS_FAST << " iterations" << endl;
                cout << "========================================\n" << endl;
                
                // Linear Search timing (slower algorithm - fewer iterations)
                double start1 = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_SLOW; i++) {
                    linearSearch(data, target);
                }
                double end1 = getTimeMicroseconds();
                double timeLinear = (end1 - start1) / (double)ITERATIONS_SLOW;
                
                // Binary Search timing (fast algorithm - many iterations)
                double start2 = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    binarySearch(data, target);
                }
                double end2 = getTimeMicroseconds();
                double timeBinary = (end2 - start2) / (double)ITERATIONS_FAST;
                
                // Hashing timing (fast algorithm - many iterations)
                double start3 = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    hashSearch(hashTable, target);
                }
                double end3 = getTimeMicroseconds();
                double timeHash = (end3 - start3) / (double)ITERATIONS_FAST;
                
                // BST Search timing (fast algorithm - many iterations)
                double start4 = getTimeMicroseconds();
                for (int i = 0; i < ITERATIONS_FAST; i++) {
                    searchBST(root, target);
                }
                double end4 = getTimeMicroseconds();
                double timeBST = (end4 - start4) / (double)ITERATIONS_FAST;
                
                // Display comparison
                printComparison(timeLinear, timeBinary, timeHash, timeBST);
                break;
            }
            
            case 6:
                cout << "\nExiting program. Goodbye!" << endl;
                break;
                
            default:
                cout << "\nInvalid choice! Please enter 1-6." << endl;
        }
        
    } while (choice != 6);
    
    // Clean up BST memory
    deleteBST(root);
    
    return 0;
}

