# DS-Project--250201054---CS06B-
AquaTrack - Water Quality Sensor Data Indexing and Contamination Range-Query Alert System using Singly Linked List, BST, and AVL Tree.
## Time and Space Complexity

Here, n represents the number of sensor records.

### 1. Time Complexity

| Data Structure | Operation | Best | Average | Worst |
|     ---        |     ---   |  --- |   ---   |  ---  |
| Linked List    | Insertion | O(1) | O(1)    | O(1)  |
| Linked List    | Searching | O(1) | O(n)    | O(n)  |
| BST            | Insertion | O(1) | O(log n)| O(n)  |
| BST            | Searching | O(1) | O(log n)| O(n)  |
| AVL Tree       | Insertion | O(1) | O(log n)| O(log n)|
| AVL Tree       | Searching | O(1) | O(log n)| O(log n)|

### 2. Space Complexity

| Data Structure | Best | Average | Worst |
|      ---       |  --- |   ---   | ---   |
| Linked List    | O(n) | O(n)    | O(n)  |
| BST            | O(n) | O(n)    | O(n)  |
| AVL Tree       | O(n) | O(n)    | O(n)  |

### 3. Optimal Data Structure

- Time: AVL Tree provides the most consistent
  searching performance.
- Space: Linked List has the lowest per-node
  storage overhead.
- Overall: AVL Tree is preferred for fast searching.

### 4. Important Notes

- Linked List insertion is O(1) because a tail
  pointer is maintained.
- BST average complexity assumes a reasonably
  balanced tree.
- Sequential SensorIDs can make BST skewed.
- AVL Tree maintains balance through rotations.
- Space complexity represents total node storage.