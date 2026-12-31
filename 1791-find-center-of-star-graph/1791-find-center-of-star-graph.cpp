// class Solution {
// public:
//     int findCenter(vector<vector<int>>& edges) {
//         unordered_map<int, int> degree;

//         for (vector<int> edge : edges) {
//             degree[edge[0]]++;
//             degree[edge[1]]++;
//         }

//         for (pair<int, int> nodes : degree) {
//             int node = nodes.first;
//             int nodeDegree = nodes.second;

//             if (nodeDegree == edges.size()) {
//                 return node;
//             }
//         }

//         return -1;
//     }
// };

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        // a node will only be present in one edge (a,b), and star node will be present in all edges. 
        vector <int> first = edges[0];
        vector <int> second = edges[1];

        if(first[0] == second[0] || first[0] == second[1]){
            return first[0];
        }
        return first[1];
    }
};