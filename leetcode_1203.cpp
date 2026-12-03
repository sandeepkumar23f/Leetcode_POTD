
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
        vector<int>& indegree,int n) {
        queue<int> q;

        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int next : adj[node]) {
                indegree[next]--;

                if(indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if(ans.size() != n) return {};

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                if(group[prev] == group[i]) {

                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;

                } else {

                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of groups
        vector<int> groupOrder =
            topoSort(groupAdj, groupIndegree, m);

        if(groupOrder.empty()) return {};

        // Topological sort of items
        vector<int> itemOrder =
            topoSort(itemAdj, itemIndegree, n);

        if(itemOrder.empty()) return {};

        // Store sorted items group-wise
        vector<vector<int>> buckets(m);

        for(int item : itemOrder) {
            buckets[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> ans;

        for(int g : groupOrder) {
            for(int item : buckets[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
