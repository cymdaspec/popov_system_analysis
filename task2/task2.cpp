#include <string>
#include <vector>
#include <sstream>
#include <set>
#include <map>
#include <cmath>
#include <iostream>

using namespace std;

vector<double> task(const string s, const string e)
{
    string row;
    stringstream input(s);

    vector<int> left_nodes;
    vector<int> right_nodes;

    while (getline(input, row)) {
        if (row.empty()) {
            continue;
        }

        stringstream row_stream(row);
        string x;
        string y;

        getline(row_stream, x, ',');
        getline(row_stream, y, ',');

        left_nodes.push_back(stoi(x));
        right_nodes.push_back(stoi(y));
    }

    //Мн-во вершин
    set<int> vertex_set;
    for (int i = 0; i < left_nodes.size(); i++) {
        vertex_set.insert(left_nodes[i]);
        vertex_set.insert(right_nodes[i]);
    }

    int n = vertex_set.size();

    if (n == 0) {
        return vector<double>{0.0, 0.0};
    }

    map<int, int> position;
    int idx = 0;
    for (set<int>::iterator it = vertex_set.begin(); it != vertex_set.end(); it++) {
        position[*it] = idx;
        idx++;
    }

    //R1
    vector<vector<bool>> direct;
    direct.resize(n);
    for (int i = 0; i < n; i++) {
        direct[i].resize(n, false);
    }

    for (int i = 0; i < left_nodes.size(); i++) {
        int a = position[left_nodes[i]];
        int b = position[right_nodes[i]];
        direct[a][b] = true;
    }

    //Кол-во связей
    int link_count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (direct[i][j]) {
                link_count++;
            }
        }
    }

    if (link_count == 0) {
        return vector<double>{0.0, 0.0};
    }

    //Энтропия
    double probability = 1.0 / link_count;
    double entropy = -link_count * (probability * log2(probability));
    double max_entropy = log2(n * n);

    double norm_value = 0.0;
    if (max_entropy != 0.0) {
        norm_value = entropy / max_entropy;
    }

    //Округление
    entropy = round(entropy * 10.0) / 10.0;
    norm_value = round(norm_value * 10.0) / 10.0;

    vector<double> result;
    result.push_back(entropy);
    result.push_back(norm_value);

    return result;
}

int main() {
    string csv_str = "1,2\n1,3\n3,4\n3,5\n5,6\n6,7";
    string root = "1";

    vector<double> result = task(csv_str, root);
    cout << result[0] << " " << result[1] << endl;

    return 0;
}
