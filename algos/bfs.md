# Experiment 3: Breadth First Search (BFS)

**Aim.** To traverse a graph stored as an adjacency list using Breadth First Search.

## Algorithm: Breadth_First_Search(G)

**Input:** G, the graph and v, the starting vertex

**Output:** The vertices visited in BFS order

```text
1. If (Gptr = NULL) then
  1.1 Print "Graph is empty, traversal is not possible"
  1.2 Exit
2. End if
3. Front = 0
4. Rear = 0
5. Queue[Rear] = v
6. Rear = Rear + 1
7. While (Front < Rear) do
  7.1 v = Queue[Front]
  7.2 Front = Front + 1
  7.3 Insert_SL_end(VisPtr, v)
  7.4 ptr = Gptr[v]
  7.5 While (ptr != NULL) do
    7.5.1 u = ptr->data
    7.5.2 If (u is not in VisPtr) then
      7.5.2.1 Queue[Rear] = u
      7.5.2.2 Rear = Rear + 1
    7.5.3 End if
    7.5.4 ptr = ptr->next
  7.6 End while
8. End while
9. Stop
```
