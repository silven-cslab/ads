# Experiment 7: Kruskal's Minimum Spanning Tree

**Aim.** To construct the Minimum Spanning Tree (MST) of a connected, weighted, undirected graph using Kruskal's algorithm, with cycle detection by Warshall's algorithm, and to find the total cost of the tree.

## Algorithm Kruskal's

**Input:** Gptr, N, X → edge list (adjacent list)

**Output:** Minimum spanning tree (TREE)

```text
1. k = 0
2. for i = 1 to N-1 do
  2.1 for j = i+1 to N do
    2.1.1 if (Gptr[i][j] > 0) then
      2.1.1.1 k = k + 1
      2.1.1.2 X[k].vi = i
      2.1.1.3 X[k].vj = j
      2.1.1.4 X[k].weight = Gptr[i][j]
      2.1.1.5 X[k].known = false
    2.1.2 End if
  2.2 End for
3. End for
4. ne = k
5. if (ne < N-1) then
  5.1 print "spanning tree is not possible"
  5.2 Exit
6. End if
7. for i = 1 to N do
  7.1 for j = 1 to N do
    7.1.1 TREE[i][j] = 0
  7.2 End for
8. End for
9. X.SORTEDEDGES()
10. l = 1
11. k = 0
12. while (k < N-1 and l ≤ ne) do
  12.1 temp = TREE
  12.2 i = X[l].vi
  12.3 j = X[l].vj
  12.4 WARSHALLS(temp)
  12.5 if (temp[i][j] = 0) then
    12.5.1 k = k + 1
    12.5.2 TREE[i][j] = 1
    12.5.3 TREE[j][i] = 1
    12.5.4 X[l].known = true
  12.6 End if
  12.7 l = l + 1
13. End while
14. if (k < N-1) then
  14.1 print "graph is disconnected"
  14.2 Exit
15. End if
16. Stop
```
