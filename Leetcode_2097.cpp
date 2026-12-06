
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // Step 1: Build adjacency list - Graph
        unordered_map<int, vector<int>> adj;

        // Step 2: Build indegree and outdegree
        unordered_map<int, int> indegree, outdegree;

        for (auto& edge : pairs) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        // Step 3: Find starting node of Eulerian Path
        int start = pairs[0][0];

        for (auto& it : adj) {
            int node = it.first;

            if (outdegree[node] - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Step 4: Hierholzer's Algorithm
        vector<int> st;
        vector<int> path;

        st.push_back(start);

        while (!st.empty()) {
            int node = st.back();

            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();

                st.push_back(next);
            }
            else {
                path.push_back(node);
                st.pop_back();
            }
        }

        // Step 5: Reverse the path
        reverse(path.begin(), path.end());

        // Step 6: Convert path into pairs
        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};
