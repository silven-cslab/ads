# Experiment 5: Dijkstra's Shortest Path Algorithm

**Aim.** To implement Dijkstra's algorithm in C using the adjacency matrix representation of a weighted graph, and to find the shortest distance and path from a given source vertex to every other vertex of the graph.

## Algorithm Dijkstra(S)

**Input:** Gptr, source S, N

**Output:** d[1-N], path[1-N]

```text
1. for i = 1 to N do
  1.1 known[i] = false
  1.2 if (Gptr[S][i] ≠ 0) then
    1.2.1 d[i] = Gptr[S][i]
    1.2.2 path[i] = S
  1.3 else
    1.3.1 d[i] = ∞
    1.3.2 path[i] = NULL
  1.4 End if
2. End for
3. known[S] = true
4. d[S] = 0
5. complete = false
6. while (not complete) do
  6.1 j = search_min(d, known)
  6.2 known[j] = true
  6.3 for i = 1 to N do
    6.3.1 if (known[i] = false) and (Gptr[j][i] ≠ 0) then
      6.3.1.1 if (d[j] + Gptr[j][i] < d[i]) then
        6.3.1.1.1 d[i] = d[j] + Gptr[j][i]
        6.3.1.1.2 path[i] = j
      6.3.1.2 End if
    6.3.2 End if
  6.4 End for
  6.5 complete = true
  6.6 for i = 1 to N do
    6.6.1 if (known[i] = false) then
      6.6.1.1 complete = false
      6.6.1.2 Break
    6.6.2 End if
  6.7 End for
7. End while
8. Stop
```
