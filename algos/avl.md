# Experiment 10: AVL Trees

**Aim.** To perform insertion and deletion operations on an AVL tree.

## Algorithm Compute-height (ptr)

**Input:** ptr

**Output:** height of the subtree rooted at ptr

```text
1. if (ptr = 0) then
  1.1 height = 0
  1.2 return (height)
2. else
  2.1 lptr = ptr.lchild
  2.2 rptr = ptr.rchild
  2.3 hL = compute-height (lptr)
  2.4 hR = compute-height (rptr)
  2.5 if (hL ≤ hR) then
    2.5.1 height = 1 + hR
  2.6 else
    2.6.1 height = 1 + hL
  2.7 End if
  2.8 return (height)
3. End if
4. Stop
```

## Algorithm Rotation-left of left (pptr)

**Input:** pptr

**Output:** root of the rotated subtree

```text
1. Aptr = pptr.lchild
2. pptr.lchild = Aptr.rchild
3. Aptr.rchild = pptr
4. pptr.height = compute-height (pptr)
5. Aptr.height = compute-height (Aptr)
6. pptr = Aptr
7. return pptr
8. Stop
```

## Algorithm Rotation-right of right (pptr)

**Input:** pptr

**Output:** root of the rotated subtree

```text
1. Bptr = pptr.rchild
2. pptr.rchild = Bptr.lchild
3. Bptr.lchild = pptr
4. pptr.height = compute-height (pptr)
5. Bptr.height = compute-height (Bptr)
6. pptr = Bptr
7. return pptr
8. Stop
```

## Algorithm Rotation-left of right (pptr)

**Input:** pptr

**Output:** root of the rotated subtree

```text
1. Aptr = pptr.lchild
2. pptr.lchild = rotation-right of right (Aptr)
3. pptr = rotation-left of left (pptr)
4. return pptr
5. Stop
```

## Algorithm Rotation-right of left (pptr)

**Input:** pptr

**Output:** root of the rotated subtree

```text
1. Bptr = pptr.rchild
2. pptr.rchild = rotation-left of left (Bptr)
3. pptr = rotation-right of right (pptr)
4. return pptr
5. Stop
```

## Algorithm AVL-insertion (root, Nptr)

**Input:** root, Nptr

**Output:** root of the balanced tree

```text
1. ptr = root
2. if (ptr = 0) then
  2.1 Nptr.height = 1
  2.2 return Nptr
3. else if (Nptr.data < ptr.data) then
  3.1 ptr.lchild = AVL-insertion (ptr.lchild, Nptr)
  3.2 lptr = ptr.lchild
  3.3 rptr = ptr.rchild
  3.4 if (rptr = 0) then
    3.4.1 hR = 0
  3.5 else
    3.5.1 hR = rptr.height
  3.6 End if
  3.7 hL = lptr.height
  3.8 bf = hL - hR
  3.9 if (bf = 2) then
    3.9.1 if (Nptr.data < lptr.data) then
      3.9.1.1 ptr = rotation-left of left (ptr)
    3.9.2 else
      3.9.2.1 ptr = rotation-left of right (ptr)
    3.9.3 End if
  3.10 End if
  3.11 ptr.height = compute-height (ptr)
4. else if (Nptr.data > ptr.data) then
  4.1 ptr.rchild = AVL-insertion (ptr.rchild, Nptr)
  4.2 rptr = ptr.rchild
  4.3 lptr = ptr.lchild
  4.4 if (lptr = 0) then
    4.4.1 hL = 0
  4.5 else
    4.5.1 hL = lptr.height
  4.6 End if
  4.7 hR = rptr.height
  4.8 bf = hL - hR
  4.9 if (bf = -2) then
    4.9.1 if (Nptr.data > rptr.data) then
      4.9.1.1 ptr = rotation-right of right (ptr)
    4.9.2 else
      4.9.2.1 ptr = rotation-right of left (ptr)
    4.9.3 End if
  4.10 End if
  4.11 ptr.height = compute-height (ptr)
5. else
  5.1 print "element already exists"
  5.2 free (Nptr)
6. End if
7. return ptr
8. Stop
```

## Algorithm AVL-deletion (root, data)

**Input:** root, data

**Output:** root of the balanced tree

```text
1. ptr = root
2. if (ptr = 0) then
  2.1 print "element not found"
  2.2 return ptr
3. else if (ptr.data > data) then
  3.1 ptr.lchild = AVL-deletion (ptr.lchild, data)
4. else if (ptr.data < data) then
  4.1 ptr.rchild = AVL-deletion (ptr.rchild, data)
5. else
  5.1 if (ptr.lchild = 0 and ptr.rchild = 0) then
    5.1.1 free (ptr)
    5.1.2 return 0
  5.2 else if (ptr.rchild = 0) then
    5.2.1 temp = ptr.lchild
    5.2.2 free (ptr)
    5.2.3 return temp
  5.3 else if (ptr.lchild = 0) then
    5.3.1 temp = ptr.rchild
    5.3.2 free (ptr)
    5.3.3 return temp
  5.4 else
    5.4.1 temp = ptr.rchild
    5.4.2 while (temp.lchild ≠ 0) do
      5.4.2.1 temp = temp.lchild
    5.4.3 End while
    5.4.4 ptr.data = temp.data
    5.4.5 ptr.rchild = AVL-deletion (ptr.rchild, temp.data)
  5.5 End if
6. End if
7. ptr.height = compute-height (ptr)
8. lptr = ptr.lchild
9. rptr = ptr.rchild
10. if (rptr = 0) then
  10.1 hR = 0
11. else
  11.1 hR = rptr.height
12. End if
13. if (lptr = 0) then
  13.1 hL = 0
14. else
  14.1 hL = lptr.height
15. End if
16. bf = hL - hR
17. if (bf > 1) then
  17.1 if (compute-height (lptr.lchild) ≥ compute-height (lptr.rchild)) then
    17.1.1 ptr = rotation-left of left (ptr)
  17.2 else
    17.2.1 ptr = rotation-left of right (ptr)
  17.3 End if
18. End if
19. if (bf < -1) then
  19.1 if (compute-height (rptr.rchild) ≥ compute-height (rptr.lchild)) then
    19.1.1 ptr = rotation-right of right (ptr)
  19.2 else
    19.2.1 ptr = rotation-right of left (ptr)
  19.3 End if
20. End if
21. ptr.height = compute-height (ptr)
22. return ptr
23. Stop
```
