# Experiment 8: Priority Queue using Binary Heap

**Aim.** To implement a priority queue using a binary (min) heap with insertion, deletion of the minimum element and display operations.

## Algorithm Build heap (heap, size)

**Input:** heap, size

**Output:** heap (min heap)

```text
1. i = 2
2. while (i ≤ size) do
  2.1 Reheap-up (heap, i)
  2.2 i = i + 1
3. End while
4. Stop
```

## Algorithm Reheap-up (heap, i)

**Input:** heap, i

**Output:** heap with the element at i moved up to its place

```text
1. if (i ≠ 0) then
  1.1 p = i div 2
  1.2 if ((p > 0) and (heap[i] < heap[p])) then
    1.2.1 swap (heap[i], heap[p])
    1.2.2 Reheap-up (heap, p)
  1.3 End if
2. End if
3. Stop
```

## Algorithm Binary heap – insertion (item)

**Input:** A[1-N], N, size, item

**Output:** A[1-N+1] (updated min heap)

```text
1. if (N ≥ size) then
  1.1 print "heap is saturated, insertion is not possible"
  1.2 Exit
2. End if
3. N = N + 1
4. A[N] = item
5. i = N
6. p = i div 2
7. while ((p > 0) and (A[p] > A[i])) do
  7.1 swap (A[p], A[i])
  7.2 i = p
  7.3 p = i div 2
8. End while
9. Stop
```

## Algorithm Delete-min ()

**Input:** A[1-N], N

**Output:** item (the minimum element), A[1-N-1]

```text
1. if (N = 0) then
  1.1 print "heap tree is empty: deletion is not possible"
  1.2 Exit
2. End if
3. item = A[1]
4. A[1] = A[N]
5. N = N - 1
6. flag = false
7. i = 1
8. while ((flag = false) and (i < N)) do
  8.1 lchild = 2 * i
  8.2 rchild = 2 * i + 1
  8.3 if (lchild ≤ N) then
    8.3.1 x = A[lchild]
  8.4 else
    8.4.1 x = ∞
  8.5 End if
  8.6 if (rchild ≤ N) then
    8.6.1 y = A[rchild]
  8.7 else
    8.7.1 y = ∞
  8.8 End if
  8.9 if ((A[i] ≤ x) and (A[i] ≤ y)) then
    8.9.1 flag = true
  8.10 else if (x ≤ y) then
    8.10.1 swap (A[i], A[lchild])
    8.10.2 i = lchild
  8.11 else
    8.11.1 swap (A[i], A[rchild])
    8.11.2 i = rchild
  8.12 End if
9. End while
10. return item
11. Stop
```
