class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;

        // Group indices by connected component
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Sort characters in each group
        for (auto &g : groups) {
            vector<int>& idx = g.second;
            string temp = "";

            for (int i : idx)
                temp += s[i];

            sort(temp.begin(), temp.end());

            sort(idx.begin(), idx.end());

            for (int i = 0; i < idx.size(); i++)
                s[idx[i]] = temp[i];
        }

        return s;
    }
};