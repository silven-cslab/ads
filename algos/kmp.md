Algorithm: KMP(T, p)
1. h = failfunction(p)
2. i = 0
3. j = 0
4. while i < n do
   4.1 if p[j] = T[i] then
       4.1.1 if j = m - 1 then
             4.1.1.1 return i - j
       4.1.2 end if
       4.1.3 i = i + 1
       4.1.4 j = j + 1
   4.2 else if j > 0 then
       4.2.1 j = h[j-1]
   4.3 else
       4.3.1 i = i + 1
   4.4 end if
5. end while
6. return -1
7. stop

Algorithm: failfunction(p)
1. i = 1
2. j = 0
3. h[0] = 0
4. while i < m do
   4.1 if p[j] = p[i] then
       4.1.1 h[i] = j + 1
       4.1.2 i = i + 1
       4.1.3 j = j + 1
   4.2 else if j > 0 then
       4.2.1 j = h[j-1]
   4.3 else
       4.3.1 h[i] = 0
       4.3.2 i = i + 1
   4.4 end if
5. end while
6. stop
7.
