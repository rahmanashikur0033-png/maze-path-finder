// Maze path finder: linked-list STACK (DFS) with validated user input
// Allowed input characters only:  *  open   #  wall   s  start (once)   e  end (once)
// Path is drawn with '+'
#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Node {
    int r, c;
    int dir;
    Node* next;
    Node(int r, int c) : r(r), c(c), dir(0), next(nullptr) {}
};

class Stack {
    Node* topNode = nullptr;
    int count = 0;
public:
    void push(int r, int c) {
        Node* n = new Node(r, c);
        n->next = topNode;
        topNode = n;
        count++;
    }
    void pop() {
        if (!topNode) return;
        Node* t = topNode;
        topNode = topNode->next;
        delete t;
        count--;
    }
    Node* top() const { return topNode; }
    bool empty() const { return topNode == nullptr; }
    int size() const { return count; }
    ~Stack() { while (!empty()) pop(); }
};

bool solve(const vector<string>& maze, Stack& path) {
    int R = maze.size(), C = maze[0].size();
    int sr = -1, sc = -1;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            if (maze[i][j] == 's') { sr = i; sc = j; }

    vector<vector<bool>> seen(R, vector<bool>(C, false));
    const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

    path.push(sr, sc);
    seen[sr][sc] = true;

    while (!path.empty()) {
        Node* cur = path.top();
        if (maze[cur->r][cur->c] == 'e') return true;

        bool moved = false;
        while (cur->dir < 4) {
            int d = cur->dir++;
            int nr = cur->r + dr[d], nc = cur->c + dc[d];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
            if (maze[nr][nc] == '#' || seen[nr][nc]) continue;
            seen[nr][nc] = true;
            path.push(nr, nc);
            moved = true;
            break;
        }
        if (!moved) path.pop();
    }
    return false;
}

bool readInt(const string& prompt, int& out) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) return false;      // EOF
        try {
            size_t used;
            int v = stoi(line, &used);
            if (used == line.size() && v >= 1 && v <= 100) { out = v; return true; }
        } catch (...) {}
        cout << "  Enter a whole number from 1 to 100.\n";
    }
}

// Reads one validated maze. Returns false only if input ends (EOF).
bool readMaze(vector<string>& maze) {
    int R, C;
    if (!readInt("Rows: ", R) || !readInt("Columns: ", C)) return false;

    cout << "Enter " << R << " rows of " << C << " characters.\n"
         << "Allowed: * (open)  # (wall)  s (start, once)  e (end, once)\n";

    maze.clear();
    int sCount = 0, eCount = 0;

    while ((int)maze.size() < R) {
        cout << "Row " << maze.size() + 1 << ": ";
        string row;
        if (!getline(cin, row)) return false;
        if (!row.empty() && row.back() == '\r') row.pop_back();

        if ((int)row.size() != C) {
            cout << "  Row must be exactly " << C << " characters.\n";
            continue;
        }
        bool ok = true;
        int rs = 0, re = 0;
        for (char ch : row) {
            if (ch == 's') rs++;
            else if (ch == 'e') re++;
            else if (ch != '*' && ch != '#') {
                cout << "  Invalid character '" << ch << "'. Use only * # s e.\n";
                ok = false;
                break;
            }
        }
        if (!ok) continue;
        if (sCount + rs > 1) { cout << "  Only one 's' allowed in the whole maze.\n"; continue; }
        if (eCount + re > 1) { cout << "  Only one 'e' allowed in the whole maze.\n"; continue; }

        sCount += rs;
        eCount += re;
        maze.push_back(row);
    }

    if (sCount != 1 || eCount != 1) {
        cout << "The maze needs exactly one 's' and exactly one 'e'. Enter it again.\n\n";
        maze.clear();
        return readMaze(maze);
    }
    return true;
}

int main() {
    vector<string> maze;
    if (!readMaze(maze)) { cout << "\nInput ended.\n"; return 1; }

    Stack path;
    if (!solve(maze, path)) { cout << "\nNo path found.\n"; return 0; }

    int steps = path.size() - 1;

    Stack rev;
    while (!path.empty()) {
        rev.push(path.top()->r, path.top()->c);
        path.pop();
    }

    string route;
    vector<string> out = maze;
    for (Node* n = rev.top(); n; n = n->next) {
        if (out[n->r][n->c] == '*') out[n->r][n->c] = '+';
        route += "(" + to_string(n->r) + "," + to_string(n->c) + ")";
        if (n->next) route += " -> ";
    }

    cout << "\nSolved maze (+ = path):\n";
    for (auto& row : out) cout << row << "\n";
    cout << "\nSteps: " << steps << "\nPath: " << route << "\n";
}
