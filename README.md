# DS-Project--250201054---CS06B-
AquaTrack - Water Quality Sensor Data Indexing and Contamination Range-Query Alert System using Singly Linked List, BST, and AVL Tree.
## Time and Space Complexity

The following table shows the theoretical time and space
complexity of the three implemented data structures.

| Operation | Linked List | BST (Average) | AVL Tree |
|    ---    |     ---     |    ---        |  ---     |
| Insertion | O(1)        | O(log n)      | O(log n) |
| Searching | O(n)        | O(log n)      | O(log n) |
| Deletion  | O(n)        | O(log n)      | O(log n) |
| Space     | O(n)        | O(n)          | O(n)     |

Note: Linked List insertion is O(1) because a tail pointer
is used. BST operations can take O(n) in the worst case.

## Complexity Comparison

- Linked List is efficient for insertion at the end.
- BST provides efficient searching when the tree is balanced.
- AVL Tree maintains balance and provides O(log n)
  searching, insertion and deletion in the worst case.

## Optimal Data Structure

### Time Complexity
AVL Tree is the best choice for consistent search performance
because it automatically maintains its balance.

### Space Complexity
All three data structures require O(n) space.
AVL Tree has additional height information in each node,
which increases its memory overhead.

Here, n represents the number of sensor records.