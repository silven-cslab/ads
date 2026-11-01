# Experiment 2: Graph using an Adjacency Matrix

**Aim.** To implement a graph using an adjacency matrix with insert and delete operations on vertices and edges.

## Algorithm: Insert_vertex(v)

**Input:** v, the new vertex to be inserted

**Output:** Graph with new vertex v

```text
1. n = n + 1
2. Vₙ = n
3. For i = 1 to n do
  3.1 G[Vₙ][i] = 0
  3.2 G[i][Vₙ] = 0
4. End for
5. Stop
```

## Algorithm: Insert_edge(vᵢ, vⱼ)

**Input:** vᵢ, vⱼ, the vertices between which the edge is to be inserted

**Output:** Graph with edge established between vᵢ and vⱼ

```text
1. If (vᵢ > n) or (vⱼ > n) then
  1.1 Print "Vertex doesn't exist in the Graph"
  1.2 Exit
2. End if
3. G[vᵢ][vⱼ] = 1
4. G[vⱼ][vᵢ] = 1
5. Stop
```

## Algorithm: Delete_edge(vᵢ, vⱼ)

**Input:** vᵢ, vⱼ, the vertices between which the edge is to be deleted

**Output:** Graph without the edge between vᵢ and vⱼ

```text
1. If (vᵢ > n) or (vⱼ > n) then
  1.1 Print "Vertex doesn't exist in the Graph"
  1.2 Exit
2. End if
3. G[vᵢ][vⱼ] = 0
4. G[vⱼ][vᵢ] = 0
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
5. For i = v to n - 1 do
  5.1 For j = 1 to n do
    5.1.1 G[i][j] = G[i + 1][j]
    5.1.2 G[j][i] = G[j][i + 1]
  5.2 End for
6. End for
7. n = n - 1
8. Stop
```
