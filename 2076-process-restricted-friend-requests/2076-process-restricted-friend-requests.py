class Solution:
    def friendRequests(self, n, restrictions, requests):

        parent = list(range(n))
        rank = [0] * n

        def find(x):
            if parent[x] != x:
                parent[x] = find(parent[x])
            return parent[x]

        def union(x, y):
            px = find(x)
            py = find(y)

            if px == py:
                return

            if rank[px] < rank[py]:
                parent[px] = py
            elif rank[px] > rank[py]:
                parent[py] = px
            else:
                parent[py] = px
                rank[px] += 1

        ans = []

        for u, v in requests:

            pu = find(u)
            pv = find(v)

            if pu == pv:
                ans.append(True)
                continue

            can_merge = True

            for a, b in restrictions:

                pa = find(a)
                pb = find(b)

                if (pu == pa and pv == pb) or \
                   (pu == pb and pv == pa):
                    can_merge = False
                    break

            if can_merge:
                union(u, v)
                ans.append(True)
            else:
                ans.append(False)

        return ans
