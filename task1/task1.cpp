#include <string>
#include <vector>
#include <sstream>
#include <set>
#include <map>
#include <iostream>

using namespace std;

vector<vector<vector<bool>>> main(const string s, const string e)
{
    string line;
    stringstream stream(s);
    vector<pair<int, int>> pairs;

    while (getline(stream, line)) {
        if (line.empty()) continue;
        stringstream linestream(line);
        string a, b;
        getline(linestream, a, ',');
        getline(linestream, b, ',');
        pairs.push_back(pair<int, int>(stoi(a), stoi(b)));
    }

    set<int> nodes_set;
    for (int i = 0; i < pairs.size(); i++) {
        nodes_set.insert(pairs[i].first);
        nodes_set.insert(pairs[i].second);
    }

    vector<int> nodes;
    for (set<int>::iterator it = nodes_set.begin(); it != nodes_set.end(); it++) {
        nodes.push_back(*it);
    }

    int n = nodes.size();

    map<int, int> index;
    for (int i = 0; i < n; i++) {
        index[nodes[i]] = i;
    }

    vector<vector<int>> children;
    children.resize(n);

    for (int i = 0; i < pairs.size(); i++) {
        int u = index[pairs[i].first];
        int v = index[pairs[i].second];
        children[u].push_back(v);
    }

    //R1 u->v
    vector<vector<bool>> r1;
    r1.resize(n);
    for (int i = 0; i < n; i++) {
        r1[i].resize(n, false);
    }

    for (int i = 0; i < pairs.size(); i++) {
        int u = index[pairs[i].first];
        int v = index[pairs[i].second];
        r1[u][v] = true;
    }

    //R3 ïîòîìêè
    vector<vector<bool>> r3;
    r3.resize(n);
    for (int i = 0; i < n; i++) {
        r3[i].resize(n, false);
    }

    for (int start = 0; start < n; start++) {
        vector<int> stack;
        stack.push_back(start);

        while (stack.size() > 0) {
            int u = stack.back();
            stack.pop_back();

            for (int i = 0; i < children[u].size(); i++) {
                int v = children[u][i];
                if (!r3[start][v]) {
                    r3[start][v] = true;
                    stack.push_back(v);
                }
            }
        }
    }

    vector<vector<int>> parents;
    parents.resize(n);

    for (int i = 0; i < pairs.size(); i++) {
        int u = index[pairs[i].first];
        int v = index[pairs[i].second];
        parents[v].push_back(u);
    }


    //R4 ïðåäêè
    vector<vector<bool>> r4;
    r4.resize(n);
    for (int i = 0; i < n; i++) {
        r4[i].resize(n, false);
    }

    for (int start = 0; start < n; start++) {
        vector<int> stack;
        stack.push_back(start);

        while (stack.size() > 0) {
            int u = stack.back();
            stack.pop_back();

            for (int i = 0; i < parents[u].size(); i++) {
                int p = parents[u][i];
                if (!r4[start][p]) {
                    r4[start][p] = true;
                    stack.push_back(p);
                }
            }
        }
    }

    //R2 îáðàòíûå
    vector<vector<bool>> r2;
    r2.resize(n);
    for (int i = 0; i < n; i++) {
        r2[i].resize(n, false);
    }

    for (int i = 0; i < pairs.size(); i++) {
        int u = index[pairs[i].first];
        int v = index[pairs[i].second];
        r2[v][u] = true;
    }

    //R5 ñàìè íà ñåáÿ
    vector<vector<bool>> r5;
    r5.resize(n);
    for (int i = 0; i < n; i++) {
        r5[i].resize(n, false);
        r5[i][i] = true;
    }

    vector<vector<vector<bool>>> result;
    result.push_back(r1);
    result.push_back(r2);
    result.push_back(r3);
    result.push_back(r4);
    result.push_back(r5);

    return result;
}

int main_demo() {

    string str = "1,2\n1,3\n3,4\n3,5\n5,6\n6,7";
    string root = "4";

    vector<vector<vector<bool>>> mats = main(str, root);

    for (int k = 0; k < mats.size(); k++) {
        cout << "Matrix " << k + 1 << ":\n";
        for (int i = 0; i < mats[k].size(); i++) {
            for (int j = 0; j < mats[k][i].size(); j++) {
                cout << (mats[k][i][j] ? 1 : 0) << " ";
            }
            cout << "\n";
        }
        cout << "\n\n";
    }
    return 0;
}
