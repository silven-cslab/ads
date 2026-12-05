Algorithm: RB_insert(root, newnode)
1. parent = NULL
2. ptr = root
3. while ptr != NULL do
   3.1 parent = ptr
   3.2 if newnode.key < ptr.key then
       3.2.1 ptr = ptr.left
   3.3 else
       3.3.1 ptr = ptr.right
   3.4 end if
4. end while
5. newnode.parent = parent
6. if parent = NULL then
   6.1 root = newnode
7. else
   7.1 if newnode.key < parent.key then
       7.1.1 parent.left = newnode
   7.2 else
       7.2.1 parent.right = newnode
   7.3 end if
8. end if
9. newnode.left = NULL
10. newnode.right = NULL
11. newnode.color = Red
12. RB_insert_fixup(root, newnode)
13. stop

Algorithm: RB_insert_fixup(root, newnode)
1. while newnode.parent.color = Red do
   1.1 if newnode.parent = newnode.parent.parent.left then
       1.1.1 y = newnode.parent.parent.right
       1.1.2 if y.color = Red then
             1.1.2.1 newnode.parent.color = Black
             1.1.2.2 y.color = Black
             1.1.2.3 newnode.parent.parent.color = Red
             1.1.2.4 newnode = newnode.parent.parent
       1.1.3 else
             1.1.3.1 if newnode = newnode.parent.right then
                     1.1.3.1.1 newnode = newnode.parent
                     1.1.3.1.2 left_rotate(root, newnode)
             1.1.3.2 end if
             1.1.3.3 newnode.parent.color = Black
             1.1.3.4 newnode.parent.parent.color = Red
             1.1.3.5 right_rotate(root, newnode.parent.parent)
       1.1.4 end if
   1.2 else
       1.2.1 y = newnode.parent.parent.left
       1.2.2 if y.color = Red then
             1.2.2.1 newnode.parent.color = Black
             1.2.2.2 y.color = Black
             1.2.2.3 newnode.parent.parent.color = Red
             1.2.2.4 newnode = newnode.parent.parent
       1.2.3 else
             1.2.3.1 if newnode = newnode.parent.left then
                     1.2.3.1.1 newnode = newnode.parent
                     1.2.3.1.2 right_rotate(root, newnode)
             1.2.3.2 end if
             1.2.3.3 newnode.parent.color = Black
             1.2.3.4 newnode.parent.parent.color = Red
             1.2.3.5 left_rotate(root, newnode.parent.parent)
       1.2.4 end if
   1.3 end if
2. end while
3. root.color = Black
4. stop

Algorithm: RB_Delete(root, node)
Input : root - reference to the root of the red-black tree,
        node - reference to the node to be deleted.
Output: node is deleted and the red-black properties are restored.
Steps :
1. ptr = node
2. ptr_original_color = ptr.color
3. if node.lchild = NIL then
   3.1 ptr1 = node.rchild
   3.2 Transplant(root, node, node.rchild)
4. else if node.rchild = NIL then
   4.1 ptr1 = node.lchild
   4.2 Transplant(root, node, node.lchild)
5. else
   5.1 ptr = tree_minimum(node.rchild)
   5.2 ptr_original_color = ptr.color
   5.3 ptr1 = ptr.rchild
   5.4 if ptr.parent = node then
       5.4.1 ptr1.parent = ptr
   5.5 else
       5.5.1 Transplant(root, ptr, ptr.rchild)
       5.5.2 ptr.rchild = node.rchild
       5.5.3 ptr.rchild.parent = ptr
   5.6 end if
   5.7 Transplant(root, node, ptr)
   5.8 ptr.lchild = node.lchild
   5.9 ptr.lchild.parent = ptr
   5.10 ptr.color = node.color
6. end if
7. if ptr_original_color = Black then
   7.1 RB_delete_fixup(root, ptr1)
8. stop

Algorithm: RB_delete_fixup(root, x)
Input : root - root of the tree, x - node that has an extra black.
Output: red-black properties restored after deletion.
Steps :
1. while (x != root and x.color = Black) do
   1.1 if x = x.parent.lchild then
       1.1.1 w = x.parent.rchild
       1.1.2 if w.color = Red then
             1.1.2.1 w.color = Black
             1.1.2.2 x.parent.color = Red
             1.1.2.3 left_rotate(root, x.parent)
             1.1.2.4 w = x.parent.rchild
       1.1.3 end if
       1.1.4 if w.lchild.color = Black and w.rchild.color = Black then
             1.1.4.1 w.color = Red
             1.1.4.2 x = x.parent
       1.1.5 else
             1.1.5.1 if w.rchild.color = Black then
                     w.lchild.color = Black ; w.color = Red
                     right_rotate(root, w) ; w = x.parent.rchild
             1.1.5.2 w.color = x.parent.color
             1.1.5.3 x.parent.color = Black
             1.1.5.4 w.rchild.color = Black
             1.1.5.5 left_rotate(root, x.parent)
             1.1.5.6 x = root
       1.1.6 end if
   1.2 else
       1.2.1 symmetric cases with w = x.parent.lchild
   1.3 end if
2. end while
3. x.color = Black
4. stop

Algorithm: Transplant(root, u, v)
Input : root - root of the tree, u - node to be replaced, v - node replacing u.
Output: subtree rooted at u is replaced by subtree rooted at v.
Steps :
1. if u.parent = NIL then
   1.1 root = v
2. else if u = u.parent.lchild then
   2.1 u.parent.lchild = v
3. else
   3.1 u.parent.rchild = v
4. end if
5. v.parent = u.parent
6. stop
7.
