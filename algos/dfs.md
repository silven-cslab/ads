# Experiment 4: Depth First Search (DFS)

**Aim.** To traverse a graph stored as an adjacency list using Depth First Search.

## Algorithm: Depth_First_Search(G)

**Input:** G, the graph and v, the starting vertex

**Output:** The vertices visited in DFS order

```text
1. If (Gptr = NULL) then
  1.1 Print "Graph is empty, traversal is not possible"
  1.2 Exit
2. End if
3. Top = -1
4. Top = Top + 1
5. Stack[Top] = v
6. While (Top != -1) do
  6.1 v = Stack[Top]
  6.2 Top = Top - 1
  6.3 Insert_SL_end(VisPtr, v)
  6.4 ptr = Gptr[v]
  6.5 While (ptr != NULL) do
    6.5.1 u = ptr->data
    6.5.2 If (u is not in VisPtr) then
      6.5.2.1 Top = Top + 1
      6.5.2.2 Stack[Top] = u
    6.5.3 End if
    6.5.4 ptr = ptr->next
  6.6 End while
7. End while
8. Stop
```
