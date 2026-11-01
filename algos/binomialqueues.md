# Experiment 9: Binomial Queues

**Aim.** To implement binomial queues and perform insertion, merging, find-minimum and delete-minimum operations.

## Algorithm Insertion (heap, key)

**Input:** heap, key

**Output:** heap

```text
1. new = create-node (key)
2. new→degree = 0
3. new→parent = NULL
4. new→child = NULL
5. new→sibling = NULL
6. heap = merge (heap, new)
7. return heap
8. Stop
```

## Algorithm Merge (H1, H2)

**Input:** H1, H2

**Output:** head of the merged binomial queue

```text
1. if (H1 = NULL) then
  1.1 return H2
2. End if
3. if (H2 = NULL) then
  3.1 return H1
4. End if
5. head = NULL
6. tail = NULL
7. while (H1 ≠ NULL and H2 ≠ NULL) do
  7.1 if (H1→deg ≤ H2→deg) then
    7.1.1 temp = H1
    7.1.2 H1 = H1→sibling
  7.2 else
    7.2.1 temp = H2
    7.2.2 H2 = H2→sibling
  7.3 End if
  7.4 if (head = NULL) then
    7.4.1 head = temp
    7.4.2 tail = temp
  7.5 else
    7.5.1 tail→sibling = temp
    7.5.2 tail = temp
  7.6 End if
8. End while
9. if (H1 ≠ NULL) then
  9.1 tail→sibling = H1
10. else
  10.1 tail→sibling = H2
11. End if
12. prev = NULL
13. curr = head
14. next = curr→sibling
15. while (next ≠ NULL) do
  15.1 if (curr→deg ≠ next→deg) then
    15.1.1 prev = curr
    15.1.2 curr = next
  15.2 else if (next→sibling ≠ NULL and next→sibling→deg = curr→deg) then
    15.2.1 prev = curr
    15.2.2 curr = next
  15.3 else if (curr→key ≤ next→key) then
    15.3.1 curr→sibling = next→sibling
    15.3.2 next→parent = curr
    15.3.3 next→sibling = curr→child
    15.3.4 curr→child = next
    15.3.5 curr→deg = curr→deg + 1
  15.4 else
    15.4.1 if (prev = NULL) then
      15.4.1.1 head = next
    15.4.2 else
      15.4.2.1 prev→sibling = next
    15.4.3 End if
    15.4.4 curr→parent = next
    15.4.5 curr→sibling = next→child
    15.4.6 next→child = curr
    15.4.7 next→deg = next→deg + 1
    15.4.8 curr = next
  15.5 End if
  15.6 next = curr→sibling
16. End while
17. return head
18. Stop
```

## Algorithm Delete-min (heap)

**Input:** heap

**Output:** heap without the minimum node

```text
1. if (heap = NULL) then
  1.1 return NULL
2. End if
3. min = find-min (heap)
4. prev = NULL
5. curr = heap
6. while (curr ≠ min) do
  6.1 prev = curr
  6.2 curr = curr→sibling
7. End while
8. if (prev = NULL) then
  8.1 heap = min→sibling
9. else
  9.1 prev→sibling = min→sibling
10. End if
11. child = min→child
12. rev = NULL
13. while (child ≠ NULL) do
  13.1 next = child→sibling
  13.2 child→parent = NULL
  13.3 child→sibling = rev
  13.4 rev = child
  13.5 child = next
14. End while
15. heap = merge (heap, rev)
16. free (min)
17. return heap
18. Stop
```

## Algorithm Find-min (heap)

**Input:** heap

**Output:** node holding the minimum key

```text
1. if (heap = NULL) then
  1.1 return NULL
2. End if
3. min = heap
4. curr = heap
5. while (curr ≠ NULL) do
  5.1 if (curr→key < min→key) then
    5.1.1 min = curr
  5.2 End if
  5.3 curr = curr→sibling
6. End while
7. return min
8. Stop
```
