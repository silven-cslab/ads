Algorithm: Boyer-Moore(T, p)
Input : text T of n characters in which a pattern p of m characters is searched.
Output: -1 if p does not exist in T, else the starting index of p in T.
Steps :
1. for j = 0 to m-1 do
   1.1 delta[p[j]] = m - j - 1
2. end for
3. i = m - 1
4. while i < n do
   4.1 j = m - 1
   4.2 while j >= 0 and p[j] = T[i] do
       4.2.1 i = i - 1
       4.2.2 j = j - 1
   4.3 end while
   4.4 if j = -1 then
       4.4.1 return i + 1
   4.5 end if
   4.6 i = i + max(delta[T[i]], m - j)
5. end while
6. return -1
7. stop
8.
