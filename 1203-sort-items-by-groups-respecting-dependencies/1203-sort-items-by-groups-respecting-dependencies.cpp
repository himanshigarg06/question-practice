
class Solution {
public:

    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for(int i = 0; i < indegree.size(); i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int x : adj[node]) {
                indegree[x]--;

                if(indegree[x] == 0) {
                    q.push(x);
                }
            }
        }

        if(ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign new groups to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create graphs
        vector<vector<int>> adj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> indegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build graphs
        for(int i = 0; i < n; i++) {

            for(int x : beforeItems[i]) {

                adj[x].push_back(i);
                indegree[i]++;

                if(group[x] != group[i]) {
                    groupAdj[group[x]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort
        vector<int> itemOrder = topo(adj, indegree);
        vector<int> groupOrder = topo(groupAdj, groupIndegree);

        if(itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        // Step 5: Store items group-wise
        vector<vector<int>> items(m);

        for(int x : itemOrder) {
            items[group[x]].push_back(x);
        }

        // Step 6: Build final answer
        vector<int> ans;

        for(int g : groupOrder) {
            for(int x : items[g]) {
                ans.push_back(x);
            }
        }

        return ans;
    }
};
