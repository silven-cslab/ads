Algorithm: B+tree_search(root, item)
1. ptr1 = root
2. if ptr1 = NULL then
   2.1 print "Tree is empty"
   2.2 return
3. end if
4. while ptr1.isleaf = false do
   4.1 i = 1
   4.2 while i <= ptr1.n and item >= ptr1.key[i] do
       4.2.1 i = i + 1
   4.3 end while
   4.4 ptr1 = ptr1.ptr[i-1]
5. end while
6. for i = 1 to ptr1.n do
   6.1 if ptr1.key[i] = item then
       6.1.1 print "item found in leaf node"
       6.1.2 return
   6.2 end if
7. end for
8. print "item not found"
9. stop

Algorithm: B+tree_insert(root, item)
1. if root = NULL then
   1.1 root = create_newnode()
   1.2 root.key[1] = item
   1.3 root.n = 1
   1.4 root.isleaf = true
   1.5 return
2. end if
3. leaf = findleaf(root, item)
4. insertintoleaf(leaf, item)
5. if leaf.n = M then
   5.1 split_leaf(leaf)
6. end if
7. stop

Algorithm: findleaf(root, item)
1. ptr1 = root
2. while ptr1.isleaf = false do
   2.1 i = 1
   2.2 while i <= ptr1.n and item >= ptr1.key[i] do
       2.2.1 i = i + 1
   2.3 end while
   2.4 ptr1 = ptr1.ptr[i-1]
3. end while
4. return ptr1
5. stop

Algorithm: insertintoleaf(leaf, item)
1. i = leaf.n
2. while i >= 1 and item < leaf.key[i] do
   2.1 leaf.key[i+1] = leaf.key[i]
   2.2 i = i - 1
3. end while
4. leaf.key[i+1] = item
5. leaf.n = leaf.n + 1
6. stop

Algorithm: split_leaf(leaf)
1. new_leaf = create_newnode()
2. new_leaf.isleaf = true
3. mid = ceil(M/2)
4. for i = mid+1 to M do
   4.1 new_leaf.key[i-mid] = leaf.key[i]
5. end for
6. new_leaf.n = M - mid
7. leaf.n = mid
8. new_leaf.next = leaf.next
9. leaf.next = new_leaf
10. promote_key = new_leaf.key[1]
11. insertinparent(leaf, promote_key, new_leaf)
12. stop

Algorithm: insertinparent(left, key, right)
1. if left = root then
   1.1 new_root = create_newnode()
   1.2 new_root.key[1] = key
   1.3 new_root.ptr[0] = left
   1.4 new_root.ptr[1] = right
   1.5 new_root.n = 1
   1.6 new_root.isleaf = false
   1.7 root = new_root
   1.8 return
2. end if
3. parent = findparent(root, left)
4. insertintonode(parent, key, right)
5. if parent.n = M then
   5.1 split_internal(parent)
6. end if
7. stop

Algorithm: split_internal(node)
1. new_node = create_newnode()
2. mid = ceil(M/2)
3. promote_key = node.key[mid]
4. for i = mid+1 to M do
   4.1 new_node.key[i-mid] = node.key[i]
5. end for
6. for j = mid to M do
   6.1 new_node.ptr[j-mid] = node.ptr[j]
7. end for
8. new_node.n = M - mid
9. node.n = mid - 1
10. insertinparent(node, promote_key, new_node)
11. stop

Algorithm: Deletefromleaf(leaf, item)
1. found = false
2. for i = 1 to leaf.n do
   2.1 if leaf.key[i] = item then
       2.1.1 found = true
       2.1.2 break
   2.2 end if
3. end for
4. if found = false then
   4.1 print "Key not found"
   4.2 return
5. end if
6. for j = i to leaf.n - 1 do
   6.1 leaf.key[j] = leaf.key[j+1]
7. end for
8. leaf.n = leaf.n - 1
9. stop

Algorithm: fix_leaf_underflow(leaf)
1. parent = findparent(root, leaf)
2. left_sibling = getleftsibling(parent, leaf)
3. right_sibling = getrightsibling(parent, leaf)
4. if left_sibling != NULL and left_sibling.n > ceil((M-1)/2) then
   4.1 Borrowfromleft(leaf, left_sibling, parent)
5. else if right_sibling != NULL and right_sibling.n > ceil((M-1)/2) then
   5.1 Borrowfromright(leaf, right_sibling, parent)
6. else
   6.1 merge_leaves(leaf, left_sibling, right_sibling, parent)
7. end if
8. stop

Algorithm: Borrowfromleft(leaf, left, parent)
1. shift_right(leaf)
2. leaf.key[1] = left.key[left.n]
3. left.n = left.n - 1
4. leaf.n = leaf.n + 1
5. update_parent_key(parent, leaf)
6. stop

Algorithm: Borrowfromright(leaf, right, parent)
1. leaf.key[leaf.n+1] = right.key[1]
2. right.shiftleft()
3. right.n = right.n - 1
4. leaf.n = leaf.n + 1
5. update_parent_key(parent, right)
6. stop

Algorithm: merge_leaves(leaf, left, right, parent)
1. if left != NULL then
   1.1 for i = 1 to leaf.n do
       1.1.1 left.key[left.n+i] = leaf.key[i]
   1.2 end for
   1.3 left.n = left.n + leaf.n
   1.4 left.next = leaf.next
   1.5 DeleteEntry(parent, leaf)
2. else if right != NULL then
   2.1 for i = 1 to right.n do
       2.1.1 leaf.key[leaf.n+i] = right.key[i]
   2.2 end for
   2.3 leaf.n = leaf.n + right.n
   2.4 leaf.next = right.next
   2.5 DeleteEntry(parent, right)
3. end if
4. stop

Algorithm: Bplustree_rangesearch(root, x, y)
1. leaf = findleaf(root, x)
2. while leaf != NULL do
   2.1 for i = 1 to leaf.n do
       2.1.1 if leaf.key[i] >= x and leaf.key[i] <= y then
             2.1.1.1 print leaf.key[i]
       2.1.2 else if leaf.key[i] > y then
             2.1.2.1 return
       2.1.3 end if
   2.2 end for
   2.3 leaf = leaf.next
3. end while
4. stop
5.
