# Experiment 1: Graph using an Adjacency List

**Aim.** To implement a graph using an adjacency list with insert and delete operations on vertices and edges.

## Algorithm: Insert_vertex(v)

**Input:** v, the new vertex to be inserted

**Output:** Graph with new vertex v

```text
1. n = n + 1
2. Vₙ = n
3. Gptr[Vₙ] = NULL
4. Stop
```

## Algorithm: Insert_edge(vᵢ, vⱼ)

**Input:** vᵢ, vⱼ, the vertices between which the edge is to be inserted

**Output:** Graph with edge established between vᵢ and vⱼ

```text
1. If (vᵢ > n) or (vⱼ > n) then
  1.1 Print "Vertex doesn't exist in the Graph"
  1.2 Exit
2. End if
3. Insert_SL_end(Gptr[vᵢ], vⱼ)
4. Insert_SL_end(Gptr[vⱼ], vᵢ)
5. Stop
```

## Algorithm: Delete_edge(vᵢ, vⱼ)

**Input:** Gptr, the pointer to the graph, and the edge between vᵢ and vⱼ

**Output:** Graph without the edge between vᵢ and vⱼ

```text
1. If (vᵢ > n) or (vⱼ > n) then
  1.1 Print "Vertex doesn't exist in the Graph"
  1.2 Exit
2. End if
3. Del_SL_anypos(Gptr[vᵢ], vⱼ)
4. Del_SL_anypos(Gptr[vⱼ], vᵢ)
5. Stop
```

## Algorithm: Delete_vertex(v)

**Input:** v, the vertex which has to be removed from the graph

**Output:** Reduced graph without vertex v

```text
1. If (n = 0) then
  1.1 Print "Graph is empty, deletion is not possible"
  1.2 Exit
2. End if
3. If (v > n) then
  3.1 Print "Vertex doesn't exist in the Graph"
  3.2 Exit
4. End if
5. For i = 1 to n do
  5.1 If (i != v) then
    5.1.1 Del_SL_anypos(Gptr[i], v)
  5.2 End if
6. End for
7. Gptr[v] = NULL
8. For i = v to n - 1 do
  8.1 Gptr[i] = Gptr[i + 1]
9. End for
10. n = n - 1
11. Stop
```
