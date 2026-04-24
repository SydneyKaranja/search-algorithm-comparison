Search Algorithm Comparison Tool

ICS2105 Data Structures and Algorithms Project

Done by: 
- Sydney Karanja - SCT221-0212/2024


Problem Statement
This program compares the performance of four different search algorithms on a large dataset to demonstrate their time complexity differences.

Algorithms Implemented
| Algorithm | Time Complexity | Implementation |
|-----------|----------------|----------------|
| Linear Search | O(n) | Sequential traversal |
| Binary Search | O(log n) | Divide and conquer (requires sorted data) |
| Hashing | O(1) average | Unordered_map (hash table) |
| Binary Search Tree (BST) | O(log n) average | Tree-based search with iterators |

Dataset
- Size: 200,000 elements (1 to 200,000)
- Target: Last element (199,999) - worst case for linear search
- Type: Sorted integers

Testing Methodology
To get accurate measurements:
- Linear Search: 5,000 iterations (slower algorithm)
- Binary Search/Hashing/BST: 500,000 iterations (faster algorithms)
- Timer: C++ clock() function (microsecond resolution)

Results
| Algorithm | Average Time | Relative Speed |
|-----------|-------------|----------------|
| Linear Search | ~1001.6 microseconds | Slowest (baseline) |
| Binary Search | ~0.045 microseconds | ~22,000x faster |
| Hashing | ~0.012 microseconds | ~83,000x faster |
| BST Search | ~0.089 microseconds | ~11,000x faster |

Winner: Hashing (O(1) average-case lookup)

How to Run
1. Open `main.cpp` in Code::Blocks
2. Ensure C++11 standard is enabled: `Settings → Compiler → Compiler Flags → Check "Have g++ follow C++11"`
3. Build: Press `Ctrl+F9` or Build menu
4. Run: Press `Ctrl+F10` or Run menu
5. Select option **5** to compare all algorithms
