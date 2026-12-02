
class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int x = find(a);
        int y = find(b);

        if (x != y) {
            parent[x] = y;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Join connected indices
        for (auto p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<char>> mp;

        // Store characters according to their groups
        for (int i = 0; i < n; i++) {
            mp[find(i)].push_back(s[i]);
        }

        // Sort characters in each group
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end(), greater<char>());
        }

        // Put smallest character at the smallest index
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = mp[root].back();
            mp[root].pop_back();
        }

        return s;
    }
};
