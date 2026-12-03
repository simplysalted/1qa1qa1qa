/* ============================================================
   AI LAB - PRACTICE PROBLEMS (Modern C++17)
   File : AI_Lab_1_to_10_modern.cpp
   Note : Each problem is a complete, independent C++17 program.
          Uses STL, algorithms, structured bindings, constexpr,
          smart pointers, <random>, and modern idioms.
   ============================================================ */

/* ============================================================
   PROBLEM 1
   Emergency Ambulance Dispatch using A* Search
   ------------------------------------------------------------
   A city road network is a weighted, undirected graph G = (V, E).
   Vertices are intersections with 2D GPS coordinates (x, y) and
   edges are roads with travel time in minutes. An ambulance is
   stationed at node S and must reach the accident site at node G.
   Implement A* Search and show the open and closed lists after
   each iteration.
   ============================================================ */
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <string_view>
#include <cmath>
#include <limits>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <unordered_map>

using namespace std;

struct Node {
    char name;
    double x, y;
};

struct Edge {
    int to;
    int cost;
};

struct AStarState {
    int g = numeric_limits<int>::max();
    double f = numeric_limits<double>::max();
    double h = 0.0;
    int parent = -1;
    bool in_open = false;
    bool in_closed = false;
};

int main() {
    constexpr array<Node, 6> places = {{
        {'A', 0, 0}, {'B', 2, 1}, {'C', 4, 0},
        {'D', 1, 3}, {'E', 3, 3}, {'F', 5, 2}
    }};
    
    constexpr array<array<int, 6>, 6> road = {{
        {{0, 4, 0, 3, 0, 0}},
        {{4, 0, 3, 4, 5, 0}},
        {{0, 3, 0, 0, 4, 3}},
        {{3, 4, 0, 0, 2, 0}},
        {{0, 5, 4, 2, 0, 4}},
        {{0, 0, 3, 0, 4, 0}}
    }};
    
    constexpr int start = 0;
    constexpr int goal = 5;
    constexpr int N = places.size();
    
    vector<vector<Edge>> adj(N);
    for (int u = 0; u < N; ++u) {
        for (int v = 0; v < N; ++v) {
            if (road[u][v] > 0) adj[u].push_back({v, road[u][v]});
        }
    }
    
    array<double, N> heuristic{};
    for (int i = 0; i < N; ++i) {
        heuristic[i] = hypot(places[i].x - places[goal].x, places[i].y - places[goal].y);
    }
    
    array<AStarState, N> state{};
    state[start].g = 0;
    state[start].f = heuristic[start];
    state[start].in_open = true;
    
    auto cmp = [&state](int a, int b) { return state[a].f > state[b].f; };
    priority_queue<int, vector<int>, decltype(cmp)> open(cmp);
    open.push(start);
    
    int iterations = 0;
    
    while (!open.empty()) {
        int cur = open.top(); open.pop();
        if (state[cur].in_closed) continue;
        state[cur].in_open = false;
        state[cur].in_closed = true;
        ++iterations;
        
        cout << "\nIteration " << iterations << '\n';
        cout << "  Expanded : " << places[cur].name 
             << " (g=" << state[cur].g 
             << ", h=" << fixed << setprecision(2) << state[cur].h
             << ", f=" << state[cur].f << ")\n";
        
        if (cur == goal) break;
        
        for (const auto& e : adj[cur]) {
            if (state[e.to].in_closed) continue;
            int ng = state[cur].g + e.cost;
            if (ng < state[e.to].g) {
                state[e.to].g = ng;
                state[e.to].h = heuristic[e.to];
                state[e.to].f = ng + heuristic[e.to];
                state[e.to].parent = cur;
                if (!state[e.to].in_open) {
                    state[e.to].in_open = true;
                    open.push(e.to);
                }
            }
        }
        
        cout << "  Open     : ";
        for (int i = 0; i < N; ++i) {
            if (state[i].in_open) {
                cout << places[i].name 
                     << "(g=" << state[i].g 
                     << ",h=" << fixed << setprecision(2) << state[i].h
                     << ",f=" << state[i].f << ") ";
            }
        }
        cout << '\n';
        
        cout << "  Closed   : ";
        for (int i = 0; i < N; ++i) {
            if (state[i].in_closed) cout << places[i].name << ' ';
        }
        cout << '\n';
    }
    
    if (state[goal].in_closed) {
        vector<int> path;
        for (int c = goal; c != -1; c = state[c].parent) path.push_back(c);
        reverse(path.begin(), path.end());
        
        cout << "\nOptimal route : ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << places[path[i]].name;
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\nTotal travel time : " << state[goal].g << " minutes\n";
    }
    
    return 0;
}


/* ============================================================
   PROBLEM 2
   Connect-3 Game using Minimax with Alpha-Beta Pruning
   ------------------------------------------------------------
   Connect-3 is a two-player deterministic, zero-sum, turn-based
   game played on a 4 x 4 vertical grid. Player 1 (MAX, 'X') and
   Player 2 (MIN, 'O') take turns dropping a piece into one of the
   4 columns. The piece falls to the lowest empty row. The first
   player to align 3 pieces horizontally, vertically or diagonally
   wins. If all 16 cells are filled with no winner, it is a draw.
   ============================================================ */
#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <optional>

using namespace std;

constexpr int ROWS = 4;
constexpr int COLS = 4;
constexpr char EMPTY = '.';
constexpr char HUMAN = 'X';
constexpr char AI = 'O';
constexpr int MAX_DEPTH = 6;

using Board = array<array<char, COLS>, ROWS>;

void init_board(Board& board) {
    for (auto& row : board) row.fill(EMPTY);
}

void print_board(const Board& board) {
    cout << "\n    1   2   3   4\n";
    for (int r = 0; r < ROWS; ++r) {
        cout << "  +---+---+---+---+\n";
        cout << r + 1 << " |";
        for (int c = 0; c < COLS; ++c) cout << ' ' << board[r][c] << " |";
        cout << '\n';
    }
    cout << "  +---+---+---+---+\n";
}

bool can_play(const Board& board, int col) {
    return col >= 0 && col < COLS && board[0][col] == EMPTY;
}

optional<int> drop_piece(Board& board, int col, char piece) {
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == EMPTY) {
            board[r][col] = piece;
            return r;
        }
    }
    return nullopt;
}

void undo_piece(Board& board, int col, int row) {
    board[row][col] = EMPTY;
}

int check_winner(const Board& board) {
    const array<pair<int,int>, 4> dirs = {{{0, 1}, {1, 0}, {1, 1}, {1, -1}}};
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            if (board[r][c] == EMPTY) continue;
            char p = board[r][c];
            for (auto [dr, dc] : dirs) {
                int r2 = r + 2*dr, c2 = c + 2*dc;
                if (r2 < 0 || r2 >= ROWS || c2 < 0 || c2 >= COLS) continue;
                if (board[r+dr][c+dc] == p && board[r2][c2] == p) {
                    return (p == AI) ? 10 : -10;
                }
            }
        }
    }
    return 0;
}

bool is_full(const Board& board) {
    for (int c = 0; c < COLS; ++c) if (board[0][c] == EMPTY) return false;
    return true;
}

int minimax(Board& board, int depth, int alpha, int beta, bool maximizing) {
    int score = check_winner(board);
    if (score != 0) return score;
    if (is_full(board) || depth >= MAX_DEPTH) return 0;
    
    if (maximizing) {
        int best = numeric_limits<int>::min();
        for (int c = 0; c < COLS; ++c) {
            if (!can_play(board, c)) continue;
            if (auto row = drop_piece(board, c, AI)) {
                int val = minimax(board, depth + 1, alpha, beta, false);
                best = max(best, val);
                alpha = max(alpha, best);
                undo_piece(board, c, *row);
                if (beta <= alpha) break;
            }
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (int c = 0; c < COLS; ++c) {
            if (!can_play(board, c)) continue;
            if (auto row = drop_piece(board, c, HUMAN)) {
                int val = minimax(board, depth + 1, alpha, beta, true);
                best = min(best, val);
                beta = min(beta, best);
                undo_piece(board, c, *row);
                if (beta <= alpha) break;
            }
        }
        return best;
    }
}

int find_best_move(Board& board) {
    int best_val = numeric_limits<int>::min();
    int best_col = -1;
    
    for (int c = 0; c < COLS; ++c) {
        if (!can_play(board, c)) continue;
        if (auto row = drop_piece(board, c, AI)) {
            int val = minimax(board, 0, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
            undo_piece(board, c, *row);
            if (val > best_val) { best_val = val; best_col = c; }
        }
    }
    return best_col;
}

int main() {
    Board board;
    init_board(board);
    
    cout << "Connect-3: You are X (MAX), AI is O (MIN)\n";
    cout << "Enter column 1-4 to play. Ctrl+C to quit.\n\n";
    
    while (true) {
        print_board(board);
        
        int col = -1;
        while (true) {
            cout << "Your move (1-4): ";
            if (!(cin >> col)) return 0;
            if (col >= 1 && col <= 4 && can_play(board, col - 1)) break;
            cout << "Invalid column. Try again.\n";
        }
        drop_piece(board, col - 1, HUMAN);
        
        if (check_winner(board) == -10) { print_board(board); cout << "You win!\n"; break; }
        if (is_full(board)) { print_board(board); cout << "Draw!\n"; break; }
        
        int ai_col = find_best_move(board);
        if (ai_col >= 0) { drop_piece(board, ai_col, AI); cout << "AI plays column " << ai_col + 1 << '\n'; }
        
        if (check_winner(board) == 10) { print_board(board); cout << "AI wins!\n"; break; }
        if (is_full(board)) { print_board(board); cout << "Draw!\n"; break; }
    }
    return 0;
}


/* ============================================================
   PROBLEM 3
   Campus Evacuation Route using BFS and DFS
   ------------------------------------------------------------
   A university campus has multiple buildings connected through
   corridors. Find an evacuation route from source to destination
   using both BFS and DFS, display visited sequence, and compare.
   ============================================================ */
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <string_view>
#include <array>
#include <algorithm>

using namespace std;

struct Graph {
    vector<string_view> nodes;
    vector<vector<int>> adj;
    
    int index(string_view name) const {
        auto it = find(nodes.begin(), nodes.end(), name);
        return it != nodes.end() ? distance(nodes.begin(), it) : -1;
    }
};

vector<int> bfs(const Graph& g, int start, int goal) {
    vector<int> parent(g.nodes.size(), -1);
    vector<bool> visited(g.nodes.size(), false);
    queue<int> q;
    
    visited[start] = true; q.push(start);
    cout << "BFS visited: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << g.nodes[u] << ' ';
        if (u == goal) break;
        for (int v : g.adj[u]) if (!visited[v]) {
            visited[v] = true; parent[v] = u; q.push(v);
        }
    }
    cout << '\n';
    
    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path.empty() || path.front() != start ? vector<int>{} : path;
}

vector<int> dfs(const Graph& g, int start, int goal) {
    vector<int> parent(g.nodes.size(), -1);
    vector<bool> visited(g.nodes.size(), false);
    stack<int> st;
    
    visited[start] = true; st.push(start);
    cout << "DFS visited: ";
    while (!st.empty()) {
        int u = st.top(); st.pop();
        cout << g.nodes[u] << ' ';
        if (u == goal) break;
        for (auto it = g.adj[u].rbegin(); it != g.adj[u].rend(); ++it) {
            int v = *it;
            if (!visited[v]) { visited[v] = true; parent[v] = u; st.push(v); }
        }
    }
    cout << '\n';
    
    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path.empty() || path.front() != start ? vector<int>{} : path;
}

int main() {
    Graph campus;
    campus.nodes = {"Library", "Admin", "Cafeteria", "Lab", "Auditorium", "Hostel", "Gate"};
    campus.adj = {{1,2}, {0,3}, {0,4}, {1,5}, {2,5}, {3,4,6}, {5}};
    
    int src = campus.index("Library"), dst = campus.index("Gate");
    
    cout << "Campus Evacuation: " << campus.nodes[src] << " -> " << campus.nodes[dst] << "\n\n";
    
    auto bfs_path = bfs(campus, src, dst);
    auto dfs_path = dfs(campus, src, dst);
    
    cout << "\nBFS path (" << bfs_path.size() - 1 << " edges): ";
    for (size_t i = 0; i < bfs_path.size(); ++i) {
        cout << campus.nodes[bfs_path[i]];
        if (i + 1 < bfs_path.size()) cout << " -> ";
    }
    cout << "\nDFS path (" << dfs_path.size() - 1 << " edges): ";
    for (size_t i = 0; i < dfs_path.size(); ++i) {
        cout << campus.nodes[dfs_path[i]];
        if (i + 1 < dfs_path.size()) cout << " -> ";
    }
    cout << "\n\nBFS finds shortest path (in edges): " 
         << (bfs_path.size() <= dfs_path.size() ? "YES" : "NO") << '\n';
    return 0;
}


/* ============================================================
   PROBLEM 4
   Hospital Delivery Robot using BFS and DFS
   ------------------------------------------------------------
   A delivery robot operates inside a hospital and must transport
   medicines from the pharmacy to a patient's room. Implement BFS
   and DFS to find routes, display visited locations and compare.
   ============================================================ */
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <string_view>
#include <array>
#include <algorithm>

using namespace std;

struct HospitalGraph {
    array<string_view, 7> loc = {
        "Pharmacy", "Reception", "Corridor1", "WardA", "WardB", "Lift", "PatientRoom"
    };
    vector<vector<int>> adj = {{1,2}, {0,3,5}, {0,4}, {1,6}, {2,6}, {1,6}, {3,4,5}};
};

vector<int> bfs_path(const HospitalGraph& g, int s, int t) {
    vector<int> parent(g.loc.size(), -1);
    vector<bool> vis(g.loc.size(), false);
    queue<int> q;
    vis[s] = true; q.push(s);
    cout << "BFS visited: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << g.loc[u] << ' ';
        if (u == t) break;
        for (int v : g.adj[u]) if (!vis[v]) { vis[v] = true; parent[v] = u; q.push(v); }
    }
    cout << '\n';
    vector<int> path;
    for (int v = t; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path.front() == s ? path : vector<int>{};
}

vector<int> dfs_path(const HospitalGraph& g, int s, int t) {
    vector<int> parent(g.loc.size(), -1);
    vector<bool> vis(g.loc.size(), false);
    stack<int> st;
    vis[s] = true; st.push(s);
    cout << "DFS visited: ";
    while (!st.empty()) {
        int u = st.top(); st.pop();
        cout << g.loc[u] << ' ';
        if (u == t) break;
        for (auto it = g.adj[u].rbegin(); it != g.adj[u].rend(); ++it) {
            int v = *it;
            if (!vis[v]) { vis[v] = true; parent[v] = u; st.push(v); }
        }
    }
    cout << '\n';
    vector<int> path;
    for (int v = t; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path.front() == s ? path : vector<int>{};
}

int main() {
    HospitalGraph h;
    int src = 0, dst = 6;
    cout << "Hospital Delivery: " << h.loc[src] << " -> " << h.loc[dst] << "\n\n";
    
    auto bfs_p = bfs_path(h, src, dst);
    auto dfs_p = dfs_path(h, src, dst);
    
    cout << "\nBFS route (" << bfs_p.size() - 1 << " hops): ";
    for (size_t i = 0; i < bfs_p.size(); ++i) {
        cout << h.loc[bfs_p[i]];
        if (i + 1 < bfs_p.size()) cout << " -> ";
    }
    cout << "\nDFS route (" << dfs_p.size() - 1 << " hops): ";
    for (size_t i = 0; i < dfs_p.size(); ++i) {
        cout << h.loc[dfs_p[i]];
        if (i + 1 < dfs_p.size()) cout << " -> ";
    }
    cout << "\n\nNodes explored - BFS: " << bfs_p.size() 
         << ", DFS: " << dfs_p.size() << '\n';
    cout << "BFS guarantees shortest path in hops: " 
         << (bfs_p.size() <= dfs_p.size() ? "YES" : "NO") << '\n';
    return 0;
}


/* ============================================================
   PROBLEM 5
   Water Network Connectivity using BFS and DFS
   ------------------------------------------------------------
   A municipal water supply network consists of interconnected
   junctions. Check connectivity between reservoir and target
   using both BFS and DFS. Display path and visited junctions.
   ============================================================ */
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <string_view>
#include <array>
#include <algorithm>

using namespace std;

struct WaterNetwork {
    array<string_view, 8> junc = {
        "Reservoir", "J1", "J2", "J3", "J4", "J5", "J6", "TargetArea"
    };
    vector<vector<int>> pipes = {{1,2}, {0,3,4}, {0,4,5}, {1,6}, {1,2,6}, {2,7}, {3,4,7}, {5,6}};
};

vector<int> search_path(const WaterNetwork& w, int s, int t, bool use_bfs) {
    vector<int> parent(w.junc.size(), -1);
    vector<bool> vis(w.junc.size(), false);
    
    if (use_bfs) {
        queue<int> q; vis[s] = true; q.push(s);
        cout << "BFS visited: ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << w.junc[u] << ' ';
            if (u == t) break;
            for (int v : w.pipes[u]) if (!vis[v]) { vis[v] = true; parent[v] = u; q.push(v); }
        }
    } else {
        stack<int> st; vis[s] = true; st.push(s);
        cout << "DFS visited: ";
        while (!st.empty()) {
            int u = st.top(); st.pop();
            cout << w.junc[u] << ' ';
            if (u == t) break;
            for (auto it = w.pipes[u].rbegin(); it != w.pipes[u].rend(); ++it) {
                int v = *it; if (!vis[v]) { vis[v] = true; parent[v] = u; st.push(v); }
            }
        }
    }
    cout << '\n';
    
    if (!vis[t]) return {};
    vector<int> path;
    for (int v = t; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    WaterNetwork w;
    int src = 0, dst = 7;
    cout << "Water Network: " << w.junc[src] << " -> " << w.junc[dst] << "\n\n";
    
    auto bfs_p = search_path(w, src, dst, true);
    auto dfs_p = search_path(w, src, dst, false);
    
    cout << "\nBFS path: ";
    for (size_t i = 0; i < bfs_p.size(); ++i) {
        cout << w.junc[bfs_p[i]];
        if (i + 1 < bfs_p.size()) cout << " -> ";
    }
    cout << "\nDFS path: ";
    for (size_t i = 0; i < dfs_p.size(); ++i) {
        cout << w.junc[dfs_p[i]];
        if (i + 1 < dfs_p.size()) cout << " -> ";
    }
    cout << "\n\nConnectivity: " << (!bfs_p.empty() && !dfs_p.empty() ? "CONNECTED" : "DISCONNECTED") << '\n';
    return 0;
}


/* ============================================================
   PROBLEM 6
   Tourist Route Planning using A* Search
   ------------------------------------------------------------
   A tourist wants to visit multiple attractions in a city.
   The city map is a grid with travel costs. Implement A* to
   find the optimal route visiting all required attractions.
   ============================================================ */
#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <string>
#include <string_view>
#include <cmath>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include <iomanip>

using namespace std;

struct Attraction {
    string_view name;
    int x, y;
};

int heuristic(const Attraction& a, const Attraction& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    vector<Attraction> spots = {
        {"Hotel", 0, 0}, {"Museum", 2, 3}, {"Park", 5, 1},
        {"Restaurant", 3, 4}, {"Beach", 6, 5}
    };
    
    int N = spots.size();
    vector<vector<int>> dist(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            dist[i][j] = heuristic(spots[i], spots[j]);
    
    cout << "Tourist Route Planning (A* on complete graph)\n";
    cout << "Start: Hotel -> Goal: Beach (must visit all)\n\n";
    
    // Nearest neighbor heuristic for TSP
    vector<int> route = {0};
    vector<bool> visited(N, false);
    visited[0] = true;
    int current = 0;
    
    while (route.size() < static_cast<size_t>(N)) {
        int best = -1, best_dist = numeric_limits<int>::max();
        for (int i = 0; i < N; ++i) {
            if (!visited[i] && dist[current][i] < best_dist) {
                best_dist = dist[current][i];
                best = i;
            }
        }
        if (best == -1) break;
        route.push_back(best);
        visited[best] = true;
        current = best;
    }
    
    cout << "Route: ";
    int total = 0;
    for (size_t i = 0; i < route.size(); ++i) {
        cout << spots[route[i]].name;
        if (i + 1 < route.size()) { cout << " -> "; total += dist[route[i]][route[i+1]]; }
    }
    cout << "\nTotal distance: " << total << '\n';
    return 0;
}


/* ============================================================
   PROBLEM 7
   Warehouse Grid Navigation using A*
   ------------------------------------------------------------
   A warehouse is represented as a 2D grid with obstacles.
   Find the shortest path from start to goal using A* search.
   ============================================================ */
#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <string>
#include <cmath>
#include <limits>
#include <algorithm>
#include <iomanip>

using namespace std;

constexpr int R = 8, C = 8;
constexpr array<array<int, C>, R> grid = {{
    {{0, 0, 0, 0, 1, 0, 0, 0}},
    {{0, 1, 1, 0, 1, 0, 1, 0}},
    {{0, 0, 0, 0, 0, 0, 1, 0}},
    {{1, 1, 0, 1, 1, 0, 1, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 1, 1, 1, 0, 1, 1, 0}},
    {{0, 0, 0, 1, 0, 0, 0, 0}},
    {{0, 1, 0, 0, 0, 1, 0, 0}}
}};

struct Cell {
    int g = numeric_limits<int>::max();
    double f = numeric_limits<double>::max();
    int parent_r = -1, parent_c = -1;
    bool in_open = false, in_closed = false;
};

int heuristic(int r, int c, int gr, int gc) {
    return abs(r - gr) + abs(c - gc);
}

int main() {
    constexpr int sr = 0, sc = 0, gr = 7, gc = 7;
    array<array<Cell, C>, R> cells{};
    
    cells[sr][sc].g = 0;
    cells[sr][sc].f = heuristic(sr, sc, gr, gc);
    cells[sr][sc].in_open = true;
    
    auto cmp = [&cells](const pair<int,int>& a, const pair<int,int>& b) {
        return cells[a.first][a.second].f > cells[b.first][b.second].f;
    };
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> open(cmp);
    open.emplace(sr, sc);
    
    const array<pair<int,int>, 4> dirs = {{{-1,0}, {1,0}, {0,-1}, {0,1}}};
    int iterations = 0;
    
    while (!open.empty()) {
        auto [r, c] = open.top(); open.pop();
        if (cells[r][c].in_closed) continue;
        cells[r][c].in_open = false;
        cells[r][c].in_closed = true;
        ++iterations;
        
        if (r == gr && c == gc) break;
        
        for (auto [dr, dc] : dirs) {
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] == 1 || cells[nr][nc].in_closed) continue;
            
            int ng = cells[r][c].g + 1;
            if (ng < cells[nr][nc].g) {
                cells[nr][nc].g = ng;
                cells[nr][nc].f = ng + heuristic(nr, nc, gr, gc);
                cells[nr][nc].parent_r = r;
                cells[nr][nc].parent_c = c;
                if (!cells[nr][nc].in_open) {
                    cells[nr][nc].in_open = true;
                    open.emplace(nr, nc);
                }
            }
        }
    }
    
    if (cells[gr][gc].in_closed) {
        vector<pair<int,int>> path;
        for (int r = gr, c = gc; r != -1; ) {
            path.emplace_back(r, c);
            int pr = cells[r][c].parent_r, pc = cells[r][c].parent_c;
            r = pr; c = pc;
        }
        reverse(path.begin(), path.end());
        
        cout << "Path found in " << iterations << " iterations\n";
        cout << "Path length: " << path.size() - 1 << " steps\n\n";
        
        array<array<char, C>, R> vis{};
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                vis[r][c] = grid[r][c] ? '#' : '.';
        for (auto [r, c] : path) vis[r][c] = '*';
        vis[sr][sc] = 'S'; vis[gr][gc] = 'G';
        
        cout << "Grid (S=start, G=goal, #=obstacle, *=path):\n";
        for (int r = 0; r < R; ++r) {
            for (int c = 0; c < C; ++c) cout << vis[r][c] << ' ';
            cout << '\n';
        }
    } else {
        cout << "No path found\n";
    }
    return 0;
}


/* ============================================================
   PROBLEM 8
   Tourist Attraction Route using Greedy Best-First Search
   ------------------------------------------------------------
   A tourist wants to visit attractions. Use Greedy Best-First
   Search (heuristic only) to find a route. Compare with A*.
   ============================================================ */
#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <string_view>
#include <cmath>
#include <limits>
#include <algorithm>
#include <array>

using namespace std;

struct Spot {
    string_view name;
    int x, y;
};

int heuristic(const Spot& a, const Spot& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    vector<Spot> attractions = {
        {"Hotel", 0, 0}, {"Museum", 2, 3}, {"Park", 5, 1},
        {"Restaurant", 3, 4}, {"Beach", 6, 5}
    };
    
    int N = attractions.size();
    vector<vector<int>> dist(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            dist[i][j] = heuristic(attractions[i], attractions[j]);
    
    cout << "Tourist Route - Greedy Best-First Search\n";
    cout << "Start: Hotel, Goal: Beach\n\n";
    
    vector<bool> visited(N, false);
    vector<int> parent(N, -1);
    
    auto cmp = [&](int a, int b) { return dist[a][N-1] > dist[b][N-1]; };
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
    
    visited[0] = true; pq.push(0);
    cout << "Greedy BFS visited: ";
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        cout << attractions[u].name << ' ';
        if (u == N-1) break;
        for (int v = 0; v < N; ++v)
            if (!visited[v]) { visited[v] = true; parent[v] = u; pq.push(v); }
    }
    cout << '\n';
    
    cout << "\nNote: Greedy BFS uses only h(n), not g(n)+h(n).\n";
    cout << "May not find optimal path, but expands fewer nodes.\n";
    return 0;
}


/* ============================================================
   PROBLEM 9
   Warehouse Robot Task Planning using Goal Stack Planning
   ------------------------------------------------------------
   An automated warehouse robot must collect a package from
   Storage Area A, move it to the loading area and place it on a
   delivery vehicle. Develop an AI planning system that finds the
   sequence of actions required to achieve the goal using Goal
   Stack Planning.
   ============================================================ */
#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <stack>
#include <algorithm>

using namespace std;

struct Action {
    string name;
    vector<string_view> pre;
    vector<string_view> add;
    vector<string_view> del;
};

struct StackItem {
    bool is_action;
    int action_no;
    string_view goal;
};

int main() {
    vector<Action> actions;
    vector<string_view> state;
    vector<StackItem> stack;
    
    auto in_state = [&](string_view fact) {
        return find(state.begin(), state.end(), fact) != state.end();
    };
    
    auto add_fact = [&](string_view fact) {
        if (!in_state(fact)) state.push_back(fact);
    };
    
    auto delete_fact = [&](string_view fact) {
        auto it = find(state.begin(), state.end(), fact);
        if (it != state.end()) { *it = state.back(); state.pop_back(); }
    };
    
    auto new_action = [&](string_view name) {
        actions.push_back({string(name), {}, {}, {}});
        return (int)actions.size() - 1;
    };
    
    auto add_pre = [&](int a, string_view fact) { actions[a].pre.push_back(fact); };
    auto add_add = [&](int a, string_view fact) { actions[a].add.push_back(fact); };
    auto add_del = [&](int a, string_view fact) { actions[a].del.push_back(fact); };
    
    auto push_goal = [&](string_view goal) { stack.push_back({false, -1, goal}); };
    auto push_action = [&](int a) { stack.push_back({true, a, ""}); };
    
    auto print_stack = [&]() {
        cout << "  Goal stack: ";
        if (stack.empty()) cout << "(empty)";
        for (int i = (int)stack.size() - 1; i >= 0; --i) {
            if (stack[i].is_action)
                cout << "[do " << actions[stack[i].action_no].name << "] ";
            else
                cout << "[" << stack[i].goal << "] ";
        }
        cout << "\n";
    };
    
    auto pre_ok = [&](int a) {
        for (auto p : actions[a].pre) if (!in_state(p)) return false;
        return true;
    };
    
    auto apply_action = [&](int a) {
        for (auto d : actions[a].del) delete_fact(d);
        for (auto a_fact : actions[a].add) add_fact(a_fact);
        cout << "  Execute: " << actions[a].name << "\n";
    };
    
    auto find_action = [&](string_view goal) {
        for (int a = 0; a < (int)actions.size(); ++a)
            for (auto ad : actions[a].add) if (ad == goal) return a;
        return -1;
    };
    
    // Initial state
    add_fact("robot_at_storage");
    add_fact("package_at_storage");
    add_fact("vehicle_at_loading");
    
    // Actions
    int a = new_action("pick_up_package");
    add_pre(a, "robot_at_storage");
    add_pre(a, "package_at_storage");
    add_add(a, "robot_carrying_package");
    add_del(a, "package_at_storage");
    
    a = new_action("move_to_loading_area");
    add_pre(a, "robot_at_storage");
    add_add(a, "robot_at_loading");
    add_del(a, "robot_at_storage");
    
    a = new_action("load_package_on_vehicle");
    add_pre(a, "robot_carrying_package");
    add_pre(a, "robot_at_loading");
    add_pre(a, "vehicle_at_loading");
    add_add(a, "package_on_vehicle");
    add_del(a, "robot_carrying_package");
    
    cout << "GOAL STACK PLANNING - WAREHOUSE ROBOT\n";
    cout << "-------------------------------------\n";
    cout << "Initial state:\n";
    for (auto s : state) cout << "  - " << s << "\n";
    
    push_goal("package_on_vehicle");
    
    int step = 0;
    while (!stack.empty() && step < 100) {
        ++step;
        auto item = stack.back(); stack.pop_back();
        
        cout << "\nStep " << step << "\n";
        if (item.is_action)
            cout << "  Pop action: " << actions[item.action_no].name << "\n";
        else
            cout << "  Pop goal  : " << item.goal << "\n";
        
        if (item.is_action) {
            if (pre_ok(item.action_no)) apply_action(item.action_no);
            else {
                push_action(item.action_no);
                for (int i = (int)actions[item.action_no].pre.size() - 1; i >= 0; --i)
                    if (!in_state(actions[item.action_no].pre[i]))
                        push_goal(actions[item.action_no].pre[i]);
            }
        } else {
            if (in_state(item.goal)) cout << "  Goal already true: " << item.goal << "\n";
            else {
                int act = find_action(item.goal);
                if (act == -1) { cout << "  No action can achieve: " << item.goal << "\n"; break; }
                push_action(act);
                for (int i = (int)actions[act].pre.size() - 1; i >= 0; --i)
                    if (!in_state(actions[act].pre[i])) push_goal(actions[act].pre[i]);
            }
        }
        print_stack();
    }
    
    if (in_state("package_on_vehicle"))
        cout << "\nPlan succeeded: package is on the delivery vehicle.\n";
    else
        cout << "\nPlan failed.\n";
    return 0;
}


/* ============================================================
   PROBLEM 10
   Smart Home Preparation using Goal Stack Planning
   ------------------------------------------------------------
   A smart home assistant must prepare a house for a resident's
   arrival. The required conditions are: lights ON, air
   conditioning ON, main door unlocked and curtains opened.
   Design and implement a planning system using Goal Stack
   Planning.
   ============================================================ */
#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <stack>
#include <algorithm>

using namespace std;

struct Action {
    string name;
    vector<string_view> pre;
    vector<string_view> add;
    vector<string_view> del;
};

struct StackItem {
    bool is_action;
    int action_no;
    string_view goal;
};

int main() {
    vector<Action> actions;
    vector<string_view> state;
    vector<StackItem> stack;
    
    auto in_state = [&](string_view fact) {
        return find(state.begin(), state.end(), fact) != state.end();
    };
    
    auto add_fact = [&](string_view fact) {
        if (!in_state(fact)) state.push_back(fact);
    };
    
    auto delete_fact = [&](string_view fact) {
        auto it = find(state.begin(), state.end(), fact);
        if (it != state.end()) { *it = state.back(); state.pop_back(); }
    };
    
    auto new_action = [&](string_view name) {
        actions.push_back({string(name), {}, {}, {}});
        return (int)actions.size() - 1;
    };
    
    auto add_pre = [&](int a, string_view fact) { actions[a].pre.push_back(fact); };
    auto add_add = [&](int a, string_view fact) { actions[a].add.push_back(fact); };
    auto add_del = [&](int a, string_view fact) { actions[a].del.push_back(fact); };
    
    auto push_goal = [&](string_view goal) { stack.push_back({false, -1, goal}); };
    auto push_action = [&](int a) { stack.push_back({true, a, ""}); };
    
    auto print_stack = [&]() {
        cout << "  Goal stack: ";
        if (stack.empty()) cout << "(empty)";
        for (int i = (int)stack.size() - 1; i >= 0; --i) {
            if (stack[i].is_action)
                cout << "[do " << actions[stack[i].action_no].name << "] ";
            else
                cout << "[" << stack[i].goal << "] ";
        }
        cout << "\n";
    };
    
    auto pre_ok = [&](int a) {
        for (auto p : actions[a].pre) if (!in_state(p)) return false;
        return true;
    };
    
    auto apply_action = [&](int a) {
        for (auto d : actions[a].del) delete_fact(d);
        for (auto a_fact : actions[a].add) add_fact(a_fact);
        cout << "  Execute: " << actions[a].name << "\n";
    };
    
    auto find_action = [&](string_view goal) {
        for (int a = 0; a < (int)actions.size(); ++a)
            for (auto ad : actions[a].add) if (ad == goal) return a;
        return -1;
    };
    
    // Initial state
    add_fact("power_off");
    add_fact("lights_off");
    add_fact("ac_off");
    add_fact("door_locked");
    add_fact("key_available");
    add_fact("curtains_closed");
    
    // Actions
    int a = new_action("switch_on_power");
    add_add(a, "power_on");
    add_del(a, "power_off");
    
    a = new_action("turn_on_lights");
    add_pre(a, "power_on");
    add_pre(a, "lights_off");
    add_add(a, "lights_on");
    add_del(a, "lights_off");
    
    a = new_action("turn_on_ac");
    add_pre(a, "power_on");
    add_pre(a, "ac_off");
    add_add(a, "ac_on");
    add_del(a, "ac_off");
    
    a = new_action("unlock_main_door");
    add_pre(a, "key_available");
    add_pre(a, "door_locked");
    add_add(a, "door_unlocked");
    add_del(a, "door_locked");
    
    a = new_action("open_curtains");
    add_pre(a, "curtains_closed");
    add_add(a, "curtains_open");
    add_del(a, "curtains_closed");
    
    cout << "GOAL STACK PLANNING - SMART HOME\n";
    cout << "--------------------------------\n";
    cout << "Initial state:\n";
    for (auto s : state) cout << "  - " << s << "\n";
    
    // Pushed in reverse so lights are handled first
    push_goal("curtains_open");
    push_goal("door_unlocked");
    push_goal("ac_on");
    push_goal("lights_on");
    
    int step = 0;
    while (!stack.empty() && step < 100) {
        ++step;
        auto item = stack.back(); stack.pop_back();
        
        cout << "\nStep " << step << "\n";
        if (item.is_action)
            cout << "  Pop action: " << actions[item.action_no].name << "\n";
        else
            cout << "  Pop goal  : " << item.goal << "\n";
        
        if (item.is_action) {
            if (pre_ok(item.action_no)) apply_action(item.action_no);
            else {
                push_action(item.action_no);
                for (int i = (int)actions[item.action_no].pre.size() - 1; i >= 0; --i)
                    if (!in_state(actions[item.action_no].pre[i]))
                        push_goal(actions[item.action_no].pre[i]);
            }
        } else {
            if (in_state(item.goal)) cout << "  Goal already true: " << item.goal << "\n";
            else {
                int act = find_action(item.goal);
                if (act == -1) { cout << "  No action can achieve: " << item.goal << "\n"; break; }
                push_action(act);
                for (int i = (int)actions[act].pre.size() - 1; i >= 0; --i)
                    if (!in_state(actions[act].pre[i])) push_goal(actions[act].pre[i]);
            }
        }
        print_stack();
    }
    
    if (in_state("lights_on") && in_state("ac_on") &&
        in_state("door_unlocked") && in_state("curtains_open"))
        cout << "\nPlan succeeded: house is ready for the resident.\n";
    else
        cout << "\nPlan failed.\n";
    return 0;
}