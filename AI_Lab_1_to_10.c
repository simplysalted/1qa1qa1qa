/* ============================================================
   AI LAB - PRACTICE PROBLEMS
   File : AI_Lab_1_to_10.c
   Note : Every problem below is a complete, independent C
          program. Copy one problem (its header comment plus the
          code) into a new file and compile it directly.
   ============================================================ */

/* ============================================================
   PROBLEM 1
   Emergency Ambulance Dispatch using Heuristic Search
   ------------------------------------------------------------
   A city road network is a weighted, undirected graph G = (V, E).
   Vertices are intersections with 2D GPS coordinates (x, y) and
   edges are roads with travel time in minutes. An ambulance is
   stationed at node S and must reach the accident site at node G.
   Implement A* Search and show the open and closed lists after
   each iteration.
   ============================================================ */
#include <stdio.h>
#include <math.h>

#define N 6
#define INF 99999

char place[N] = {'A', 'B', 'C', 'D', 'E', 'F'};
double px[N] = {0, 2, 4, 1, 3, 5};
double py[N] = {0, 1, 0, 3, 3, 2};

/* road[u][v] = travel time, 0 means no direct road */
int road[N][N] = {
    {0, 4, 0, 3, 0, 0},
    {4, 0, 3, 4, 5, 0},
    {0, 3, 0, 0, 4, 3},
    {3, 4, 0, 0, 2, 0},
    {0, 5, 4, 2, 0, 4},
    {0, 0, 3, 0, 4, 0}
};

int main(void)
{
    int g[N], parent[N], inOpen[N], inClosed[N];
    double f[N], h[N];
    int s = 0, goal = 5;
    int i, v, iter = 0;

    /* heuristic = straight line distance to the goal */
    for (i = 0; i < N; i++) {
        h[i] = sqrt((px[i] - px[goal]) * (px[i] - px[goal]) +
                    (py[i] - py[goal]) * (py[i] - py[goal]));
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
        inOpen[i] = 0;
        inClosed[i] = 0;
    }

    g[s] = 0;
    f[s] = h[s];
    inOpen[s] = 1;

    while (1) {
        int cur = -1;
        double best = INF;

        for (i = 0; i < N; i++)
            if (inOpen[i] && f[i] < best) {
                best = f[i];
                cur = i;
            }

        if (cur == -1) {
            printf("No path found.\n");
            break;
        }

        inOpen[cur] = 0;
        inClosed[cur] = 1;
        iter++;

        printf("\nIteration %d\n", iter);
        printf("  Expanded : %c (g=%d, h=%.2f, f=%.2f)\n",
               place[cur], g[cur], h[cur], f[cur]);

        if (cur != goal) {
            for (v = 0; v < N; v++) {
                if (road[cur][v] > 0 && !inClosed[v]) {
                    int ng = g[cur] + road[cur][v];
                    if (ng < g[v]) {
                        g[v] = ng;
                        f[v] = ng + h[v];
                        parent[v] = cur;
                        inOpen[v] = 1;
                    }
                }
            }
        }

        printf("  Open     : ");
        for (i = 0; i < N; i++)
            if (inOpen[i])
                printf("%c(g=%d,h=%.2f,f=%.2f) ", place[i], g[i], h[i], f[i]);
        printf("\n");

        printf("  Closed   : ");
        for (i = 0; i < N; i++)
            if (inClosed[i])
                printf("%c ", place[i]);
        printf("\n");

        if (cur == goal)
            break;
    }

    if (inClosed[goal]) {
        int path[N], len = 0, c = goal;

        while (c != -1) {
            path[len++] = c;
            c = parent[c];
        }

        printf("\nOptimal route : ");
        for (i = len - 1; i >= 0; i--) {
            printf("%c", place[path[i]]);
            if (i > 0)
                printf(" -> ");
        }
        printf("\nTotal travel time : %d minutes\n", g[goal]);
    }

    return 0;
}










/* ============================================================
   PROBLEM 2
   Connect-3 Game using Minimax
   ------------------------------------------------------------
   Connect-3 is a two-player deterministic, zero-sum, turn-based
   game played on a 4 x 4 vertical grid. Player 1 (MAX, 'X') and
   Player 2 (MIN, 'O') take turns dropping a piece into one of the
   4 columns. The piece falls to the lowest empty row. The first
   player to align 3 pieces horizontally, vertically or diagonally
   wins. If all 16 cells are filled with no winner, it is a draw.
   ============================================================ */
#include <stdio.h>
#include <limits.h>

#define ROWS 4
#define COLS 4
#define EMPTY '.'
#define HUMAN 'X'
#define AI 'O'
#define DEPTH 6

char board[ROWS][COLS];

void init_board(void)
{
    int r, c;

    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            board[r][c] = EMPTY;
}

void print_board(void)
{
    int r, c;

    printf("\n    1   2   3   4\n");
    for (r = 0; r < ROWS; r++) {
        printf("  +---+---+---+---+\n");
        printf("%d |", r + 1);
        for (c = 0; c < COLS; c++)
            printf(" %c |", board[r][c]);
        printf("\n");
    }
    printf("  +---+---+---+---+\n");
}

int can_play(int col)
{
    return col >= 0 && col < COLS && board[0][col] == EMPTY;
}

int drop(int col, char piece)
{
    int r;

    for (r = ROWS - 1; r >= 0; r--) {
        if (board[r][col] == EMPTY) {
            board[r][col] = piece;
            return r;
        }
    }
    return -1;
}

int board_full(void)
{
    int c;

    for (c = 0; c < COLS; c++)
        if (board[0][c] == EMPTY)
            return 0;
    return 1;
}

int check_win(char p)
{
    int r, c;

    /* horizontal */
    for (r = 0; r < ROWS; r++)
        for (c = 0; c <= COLS - 3; c++)
            if (board[r][c] == p && board[r][c + 1] == p &&
                board[r][c + 2] == p)
                return 1;

    /* vertical */
    for (r = 0; r <= ROWS - 3; r++)
        for (c = 0; c < COLS; c++)
            if (board[r][c] == p && board[r + 1][c] == p &&
                board[r + 2][c] == p)
                return 1;

    /* diagonal down-right */
    for (r = 0; r <= ROWS - 3; r++)
        for (c = 0; c <= COLS - 3; c++)
            if (board[r][c] == p && board[r + 1][c + 1] == p &&
                board[r + 2][c + 2] == p)
                return 1;

    /* diagonal up-right */
    for (r = 2; r < ROWS; r++)
        for (c = 0; c <= COLS - 3; c++)
            if (board[r][c] == p && board[r - 1][c + 1] == p &&
                board[r - 2][c + 2] == p)
                return 1;

    return 0;
}

/* Give a score to one line of three cells. */
void score_line(char a, char b, char c, int *score)
{
    int o = 0, x = 0;

    if (a == AI) o++;
    if (b == AI) o++;
    if (c == AI) o++;
    if (a == HUMAN) x++;
    if (b == HUMAN) x++;
    if (c == HUMAN) x++;

    if (o > 0 && x > 0)
        return;                     /* mixed line, useless for both */

    if (o == 3) *score += 100;
    else if (o == 2) *score += 5;
    else if (o == 1) *score += 1;

    if (x == 3) *score -= 100;
    else if (x == 2) *score -= 5;
    else if (x == 1) *score -= 1;
}

/* Evaluation from the point of view of the AI ('O'). */
int evaluate(void)
{
    int score = 0, r, c;

    for (r = 0; r < ROWS; r++)
        for (c = 0; c <= COLS - 3; c++)
            score_line(board[r][c], board[r][c + 1], board[r][c + 2], &score);

    for (r = 0; r <= ROWS - 3; r++)
        for (c = 0; c < COLS; c++)
            score_line(board[r][c], board[r + 1][c], board[r + 2][c], &score);

    for (r = 0; r <= ROWS - 3; r++)
        for (c = 0; c <= COLS - 3; c++)
            score_line(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], &score);

    for (r = 2; r < ROWS; r++)
        for (c = 0; c <= COLS - 3; c++)
            score_line(board[r][c], board[r - 1][c + 1], board[r - 2][c + 2], &score);

    return score;
}

int minimax(int depth, int maximizing, int alpha, int beta)
{
    int col, row, value;

    if (check_win(AI))
        return 1000 + depth;
    if (check_win(HUMAN))
        return -1000 - depth;
    if (board_full())
        return 0;
    if (depth == 0)
        return evaluate();

    if (maximizing) {
        int best = INT_MIN;

        for (col = 0; col < COLS; col++) {
            if (!can_play(col))
                continue;
            row = drop(col, HUMAN);
            value = minimax(depth - 1, 0, alpha, beta);
            board[row][col] = EMPTY;

            if (value > best)
                best = value;
            if (best > alpha)
                alpha = best;
            if (beta <= alpha)
                break;
        }
        return best;
    } else {
        int best = INT_MAX;

        for (col = 0; col < COLS; col++) {
            if (!can_play(col))
                continue;
            row = drop(col, AI);
            value = minimax(depth - 1, 1, alpha, beta);
            board[row][col] = EMPTY;

            if (value < best)
                best = value;
            if (best < beta)
                beta = best;
            if (beta <= alpha)
                break;
        }
        return best;
    }
}

int ai_move(void)
{
    int col, row, value;
    int best_col = -1, best = INT_MAX;

    for (col = 0; col < COLS; col++) {
        if (!can_play(col))
            continue;
        row = drop(col, AI);
        value = minimax(DEPTH - 1, 1, INT_MIN, INT_MAX);
        board[row][col] = EMPTY;

        if (value < best) {
            best = value;
            best_col = col;
        }
    }
    return best_col;
}

int main(void)
{
    int turn = 0, col, over = 0;

    init_board();
    printf("CONNECT-3 (4 x 4)\n");
    printf("You are X, the computer is O.\n");

    while (!over) {
        print_board();

        if (turn % 2 == 0) {
            do {
                printf("Your move (column 1-4): ");
                if (scanf("%d", &col) != 1) {
                    printf("\nInput ended.\n");
                    return 0;
                }
            } while (col < 1 || col > 4 || !can_play(col - 1));

            drop(col - 1, HUMAN);
            if (check_win(HUMAN)) {
                print_board();
                printf("\nYou win!\n");
                over = 1;
            }
        } else {
            col = ai_move();
            drop(col, AI);
            printf("Computer plays column %d\n", col + 1);
            if (check_win(AI)) {
                print_board();
                printf("\nComputer wins!\n");
                over = 1;
            }
        }

        if (!over && board_full()) {
            print_board();
            printf("\nIt is a draw.\n");
            over = 1;
        }
        turn++;
    }

    return 0;
}










/* ============================================================
   PROBLEM 3
   Campus Evacuation Route Finder using BFS and DFS
   ------------------------------------------------------------
   A university campus has several buildings connected through
   corridors. Due to a fire emergency, students must be evacuated
   from a particular building to a designated safe assembly point.
   Represent the campus as an undirected graph, implement BFS and
   DFS, display the sequence of buildings visited, compare the
   paths and identify which algorithm gives the shortest path in
   terms of number of edges.
   ============================================================ */
#include <stdio.h>

#define N 8

char *building[N] = {
    "Library", "Admin Block", "Canteen", "Hostel",
    "Computer Lab", "Play Ground", "Main Gate", "Assembly Point"
};

int adj[N][N] = {
    {0, 1, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 1, 0, 0, 0},
    {1, 0, 0, 1, 0, 1, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0},
    {0, 1, 0, 0, 0, 0, 1, 0},
    {0, 0, 1, 1, 0, 0, 0, 1},
    {0, 0, 0, 0, 1, 0, 0, 1},
    {0, 0, 0, 0, 0, 1, 1, 0}
};

int visited[N], parent[N], order[N], count;

void print_order(void)
{
    int i;

    for (i = 0; i < count; i++) {
        printf("%s", building[order[i]]);
        if (i < count - 1)
            printf(" -> ");
    }
    printf("\n");
}

void print_path(int goal)
{
    int path[N], len = 0, c = goal, i;

    while (c != -1) {
        path[len++] = c;
        c = parent[c];
    }

    printf("  Path: ");
    for (i = len - 1; i >= 0; i--) {
        printf("%s", building[path[i]]);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n  Edges in path: %d\n", len - 1);
}

void bfs(int start, int goal)
{
    int queue[N], front = 0, rear = 0, i, u;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        u = queue[front++];
        order[count++] = u;

        for (i = 0; i < N; i++) {
            if (adj[u][i] && !visited[i]) {
                visited[i] = 1;
                parent[i] = u;
                queue[rear++] = i;
            }
        }
    }

    printf("BFS traversal order:\n  ");
    print_order();
    print_path(goal);
}

void dfs_visit(int u)
{
    int i;

    visited[u] = 1;
    order[count++] = u;

    for (i = 0; i < N; i++) {
        if (adj[u][i] && !visited[i]) {
            parent[i] = u;
            dfs_visit(i);
        }
    }
}

void dfs(int start, int goal)
{
    int i;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    dfs_visit(start);

    printf("DFS traversal order:\n  ");
    print_order();
    print_path(goal);
}

int main(void)
{
    printf("CAMPUS EVACUATION\n");
    printf("From: Library  To: Assembly Point\n");
    printf("------------------------------------------\n\n");

    bfs(0, 7);
    printf("\n");
    dfs(0, 7);

    printf("\nComparison:\n");
    printf("  BFS explores level by level, so its path has the\n");
    printf("  fewest edges (shortest in terms of corridors).\n");
    printf("  DFS goes deep first and may return a longer route.\n");

    return 0;
}










/* ============================================================
   PROBLEM 4
   Hospital Medicine Delivery Robot using BFS and DFS
   ------------------------------------------------------------
   A delivery robot moves medicines from the pharmacy to a
   patient's room. The hospital has wards, corridors, lifts and
   reception areas. Model the locations as graph nodes, implement
   BFS and DFS, display the visited locations and the final route,
   and compare the number of nodes explored by both algorithms.
   ============================================================ */
#include <stdio.h>

#define N 9

char *place[N] = {
    "Pharmacy", "Reception", "Corridor A", "Lift", "Ward 1",
    "Ward 2", "Corridor B", "ICU", "Patient Room"
};

int adj[N][N] = {
    {0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 1, 1, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 1, 0, 0, 0, 1, 0, 0},
    {0, 0, 1, 0, 0, 0, 0, 1, 0},
    {0, 0, 0, 1, 1, 0, 0, 1, 1},
    {0, 0, 0, 0, 0, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 0}
};

int visited[N], parent[N], order[N], count;

void print_path(int goal)
{
    int path[N], len = 0, c = goal, i;

    while (c != -1) {
        path[len++] = c;
        c = parent[c];
    }

    printf("  Route: ");
    for (i = len - 1; i >= 0; i--) {
        printf("%s", place[path[i]]);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n  Number of locations on route: %d\n", len);
}

int bfs(int start, int goal)
{
    int queue[N], front = 0, rear = 0, i, u, explored = 0;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        u = queue[front++];
        order[count++] = u;
        explored++;

        if (u == goal)
            break;

        for (i = 0; i < N; i++) {
            if (adj[u][i] && !visited[i]) {
                visited[i] = 1;
                parent[i] = u;
                queue[rear++] = i;
            }
        }
    }

    printf("BFS visited: ");
    for (i = 0; i < count; i++) {
        printf("%s", place[order[i]]);
        if (i < count - 1)
            printf(" -> ");
    }
    printf("\n");
    print_path(goal);
    printf("  Nodes explored by BFS: %d\n", explored);
    return explored;
}

int dfs_visit(int u, int goal)
{
    int i;

    visited[u] = 1;
    order[count++] = u;

    if (u == goal)
        return 1;

    for (i = 0; i < N; i++) {
        if (adj[u][i] && !visited[i]) {
            parent[i] = u;
            if (dfs_visit(i, goal))
                return 1;
        }
    }
    return 0;
}

int dfs(int start, int goal)
{
    int i, explored;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    dfs_visit(start, goal);
    explored = count;

    printf("DFS visited: ");
    for (i = 0; i < count; i++) {
        printf("%s", place[order[i]]);
        if (i < count - 1)
            printf(" -> ");
    }
    printf("\n");
    print_path(goal);
    printf("  Nodes explored by DFS: %d\n", explored);
    return explored;
}

int main(void)
{
    int b, d;

    printf("HOSPITAL MEDICINE DELIVERY ROBOT\n");
    printf("From: Pharmacy  To: Patient Room\n");
    printf("------------------------------------------\n\n");

    printf("--- BFS ---\n");
    b = bfs(0, 8);

    printf("\n--- DFS ---\n");
    d = dfs(0, 8);

    printf("\nComparison:\n");
    printf("  BFS explored %d nodes, DFS explored %d nodes.\n", b, d);
    printf("  BFS gives the route with the fewest locations.\n");
    printf("  DFS may reach the room through a longer corridor.\n");

    return 0;
}










/* ============================================================
   PROBLEM 5
   Water Supply Network Connectivity using DFS and BFS
   ------------------------------------------------------------
   A municipal water supply network has interconnected junctions.
   Determine whether water can reach a residential area from the
   main reservoir. Represent junctions and pipelines as a graph,
   check whether a path exists, display the path and visited
   junctions, and identify the unreachable junctions.
   ============================================================ */
#include <stdio.h>

#define N 9

char *junction[N] = {
    "Reservoir", "Junction A", "Junction B", "Junction C",
    "Junction D", "Junction E", "Junction F", "Residential Area",
    "Hill Colony"
};

int pipe[N][N] = {
    {0, 1, 1, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 1, 1, 0, 0, 0, 0},
    {0, 1, 1, 0, 0, 1, 0, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0, 0},
    {0, 0, 0, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int visited[N], parent[N], order[N], count;

void print_path(int goal)
{
    int path[N], len = 0, c = goal, i;

    if (!visited[goal]) {
        printf("  No path exists.\n");
        return;
    }

    while (c != -1) {
        path[len++] = c;
        c = parent[c];
    }

    printf("  Path: ");
    for (i = len - 1; i >= 0; i--) {
        printf("%s", junction[path[i]]);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n  Pipes used: %d\n", len - 1);
}

void print_unreachable(void)
{
    int i, found = 0;

    printf("  Unreachable junctions: ");
    for (i = 0; i < N; i++) {
        if (!visited[i]) {
            printf("%s ", junction[i]);
            found = 1;
        }
    }
    if (!found)
        printf("None");
    printf("\n");
}

void bfs(int start, int goal)
{
    int queue[N], front = 0, rear = 0, i, u;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        u = queue[front++];
        order[count++] = u;

        for (i = 0; i < N; i++) {
            if (pipe[u][i] && !visited[i]) {
                visited[i] = 1;
                parent[i] = u;
                queue[rear++] = i;
            }
        }
    }

    printf("BFS visited junctions:\n  ");
    for (i = 0; i < count; i++) {
        printf("%s", junction[order[i]]);
        if (i < count - 1)
            printf(" -> ");
    }
    printf("\n");
    print_path(goal);
    print_unreachable();
}

void dfs_visit(int u)
{
    int i;

    visited[u] = 1;
    order[count++] = u;

    for (i = 0; i < N; i++) {
        if (pipe[u][i] && !visited[i]) {
            parent[i] = u;
            dfs_visit(i);
        }
    }
}

void dfs(int start, int goal)
{
    int i;

    for (i = 0; i < N; i++) {
        visited[i] = 0;
        parent[i] = -1;
    }

    count = 0;
    dfs_visit(start);

    printf("DFS visited junctions:\n  ");
    for (i = 0; i < count; i++) {
        printf("%s", junction[order[i]]);
        if (i < count - 1)
            printf(" -> ");
    }
    printf("\n");
    print_path(goal);
    print_unreachable();
}

int main(void)
{
    printf("WATER SUPPLY NETWORK\n");
    printf("Source: Reservoir  Target: Residential Area\n");
    printf("------------------------------------------\n\n");

    printf("--- BFS ---\n");
    bfs(0, 7);

    printf("\n--- DFS ---\n");
    dfs(0, 7);

    printf("\nConclusion:\n");
    printf("  A path exists from the reservoir to the residential\n");
    printf("  area. Hill Colony is not connected to the network.\n");

    return 0;
}










/* ============================================================
   PROBLEM 6
   Smart City Navigation using A* Search
   ------------------------------------------------------------
   A smart city navigation system must find the optimal route
   between a source and a destination. Roads have travel distance
   and every location has an estimated straight-line distance to
   the destination. Implement A* search and show the open and
   closed lists after each iteration.
   ============================================================ */
#include <stdio.h>
#include <math.h>

#define N 7
#define INF 99999

char *city[N] = {
    "Hotel", "Museum", "City Park", "Market",
    "Beach", "Stadium", "Airport"
};

double cx[N] = {0, 2, 3, 5, 6, 8, 10};
double cy[N] = {0, 3, 1, 4, 1, 3, 2};

/* road[u][v] = distance in km, 0 means no road */
int road[N][N] = {
    {0, 5, 4, 0, 0, 0, 0},
    {5, 0, 3, 4, 0, 0, 0},
    {4, 3, 0, 3, 4, 0, 0},
    {0, 4, 3, 0, 3, 5, 0},
    {0, 0, 4, 3, 0, 4, 6},
    {0, 0, 0, 5, 4, 0, 4},
    {0, 0, 0, 0, 6, 4, 0}
};

int main(void)
{
    int g[N], parent[N], inOpen[N], inClosed[N];
    double f[N], h[N];
    int s = 0, goal = 6;
    int i, v, iter = 0;

    for (i = 0; i < N; i++) {
        h[i] = sqrt((cx[i] - cx[goal]) * (cx[i] - cx[goal]) +
                    (cy[i] - cy[goal]) * (cy[i] - cy[goal]));
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
        inOpen[i] = 0;
        inClosed[i] = 0;
    }

    g[s] = 0;
    f[s] = h[s];
    inOpen[s] = 1;

    while (1) {
        int cur = -1;
        double best = INF;

        for (i = 0; i < N; i++)
            if (inOpen[i] && f[i] < best) {
                best = f[i];
                cur = i;
            }

        if (cur == -1) {
            printf("No route found.\n");
            break;
        }

        inOpen[cur] = 0;
        inClosed[cur] = 1;
        iter++;

        printf("\nIteration %d\n", iter);
        printf("  Expanded : %s (g=%d, h=%.2f, f=%.2f)\n",
               city[cur], g[cur], h[cur], f[cur]);

        if (cur != goal) {
            for (v = 0; v < N; v++) {
                if (road[cur][v] > 0 && !inClosed[v]) {
                    int ng = g[cur] + road[cur][v];
                    if (ng < g[v]) {
                        g[v] = ng;
                        f[v] = ng + h[v];
                        parent[v] = cur;
                        inOpen[v] = 1;
                    }
                }
            }
        }

        printf("  Open     : ");
        for (i = 0; i < N; i++)
            if (inOpen[i])
                printf("%s(g=%d,h=%.2f,f=%.2f) ", city[i], g[i], h[i], f[i]);
        printf("\n");

        printf("  Closed   : ");
        for (i = 0; i < N; i++)
            if (inClosed[i])
                printf("%s ", city[i]);
        printf("\n");

        if (cur == goal)
            break;
    }

    if (inClosed[goal]) {
        int path[N], len = 0, c = goal;

        while (c != -1) {
            path[len++] = c;
            c = parent[c];
        }

        printf("\nOptimal route : ");
        for (i = len - 1; i >= 0; i--) {
            printf("%s", city[path[i]]);
            if (i > 0)
                printf(" -> ");
        }
        printf("\nTotal distance : %d km\n", g[goal]);
    }

    return 0;
}










/* ============================================================
   PROBLEM 7
   Warehouse Robot Navigation using A* Search
   ------------------------------------------------------------
   An autonomous robot in a warehouse must move from its starting
   position to a target storage location while avoiding obstacles.
   The warehouse is an 8 x 8 grid where 1 is an obstacle and 0 is
   a free cell. Implement A* search to find the shortest
   collision-free path, display the grid with the path and show
   the open and closed lists after each iteration.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

#define R 8
#define C 8
#define INF 99999

int grid[R][C] = {
    {0, 0, 0, 0, 1, 0, 0, 0},
    {0, 1, 1, 0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 1, 0},
    {1, 1, 0, 1, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1, 0, 0}
};

int g[R][C], f[R][C], pr[R][C], pc[R][C];
int inOpen[R][C], inClosed[R][C];

int h(int r, int c, int gr, int gc)
{
    return abs(r - gr) + abs(c - gc);
}

int main(void)
{
    int sr = 0, sc = 0, gr = 7, gc = 7;
    int r, c, k, iter = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    char show[R][C];

    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++) {
            g[r][c] = INF;
            f[r][c] = INF;
            pr[r][c] = -1;
            pc[r][c] = -1;
            inOpen[r][c] = 0;
            inClosed[r][c] = 0;
        }

    g[sr][sc] = 0;
    f[sr][sc] = h(sr, sc, gr, gc);
    inOpen[sr][sc] = 1;

    while (1) {
        int cr = -1, cc = -1, best = INF;

        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                if (inOpen[r][c] && f[r][c] < best) {
                    best = f[r][c];
                    cr = r;
                    cc = c;
                }

        if (cr == -1) {
            printf("No path found.\n");
            break;
        }

        inOpen[cr][cc] = 0;
        inClosed[cr][cc] = 1;
        iter++;

        printf("\nIteration %d: expand (%d,%d) g=%d h=%d f=%d\n",
               iter, cr, cc, g[cr][cc], h(cr, cc, gr, gc), f[cr][cc]);

        if (!(cr == gr && cc == gc)) {
            for (k = 0; k < 4; k++) {
                int nr = cr + dr[k];
                int nc = cc + dc[k];

                if (nr < 0 || nr >= R || nc < 0 || nc >= C)
                    continue;
                if (grid[nr][nc] == 1 || inClosed[nr][nc])
                    continue;

                if (g[cr][cc] + 1 < g[nr][nc]) {
                    g[nr][nc] = g[cr][cc] + 1;
                    f[nr][nc] = g[nr][nc] + h(nr, nc, gr, gc);
                    pr[nr][nc] = cr;
                    pc[nr][nc] = cc;
                    inOpen[nr][nc] = 1;
                }
            }
        }

        printf("  Open   : ");
        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                if (inOpen[r][c])
                    printf("(%d,%d)f=%d ", r, c, f[r][c]);
        printf("\n  Closed : ");
        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                if (inClosed[r][c])
                    printf("(%d,%d) ", r, c);
        printf("\n");

        if (cr == gr && cc == gc)
            break;
    }

    if (inClosed[gr][gc]) {
        int r2 = gr, c2 = gc, tr, tc;

        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                show[r][c] = grid[r][c] ? '#' : '.';

        while (r2 != -1 && c2 != -1) {
            show[r2][c2] = '*';
            tr = pr[r2][c2];
            tc = pc[r2][c2];
            r2 = tr;
            c2 = tc;
        }
        show[sr][sc] = 'S';
        show[gr][gc] = 'G';

        printf("\nShortest path length: %d steps\n", g[gr][gc]);
        printf("Warehouse grid (S=start, G=goal, #=obstacle, *=path):\n");
        for (r = 0; r < R; r++) {
            for (c = 0; c < C; c++)
                printf("%c ", show[r][c]);
            printf("\n");
        }
    }

    return 0;
}










/* ============================================================
   PROBLEM 8
   Tourist Route Recommendation using Greedy Best First Search
   ------------------------------------------------------------
   A tourist wants to visit a destination in a city from their
   hotel. The city contains multiple tourist locations connected
   by roads with different distances. Develop a route
   recommendation system using Greedy Best First Search.
   ============================================================ */
#include <stdio.h>
#include <math.h>

#define N 7
#define INF 99999

char *spot[N] = {
    "Hotel", "Museum", "City Park", "Market",
    "Beach", "Stadium", "Airport"
};

double x[N] = {0, 2, 3, 5, 6, 8, 10};
double y[N] = {0, 3, 1, 4, 1, 3, 2};

int road[N][N] = {
    {0, 5, 4, 0, 0, 0, 0},
    {5, 0, 3, 4, 0, 0, 0},
    {4, 3, 0, 3, 4, 0, 0},
    {0, 4, 3, 0, 3, 5, 0},
    {0, 0, 4, 3, 0, 4, 6},
    {0, 0, 0, 5, 4, 0, 4},
    {0, 0, 0, 0, 6, 4, 0}
};

int main(void)
{
    int inOpen[N], inClosed[N], parent[N], g[N];
    double h[N];
    int start = 0, goal = 6;
    int i, v, step = 0;

    for (i = 0; i < N; i++) {
        h[i] = sqrt((x[i] - x[goal]) * (x[i] - x[goal]) +
                    (y[i] - y[goal]) * (y[i] - y[goal]));
        inOpen[i] = 0;
        inClosed[i] = 0;
        parent[i] = -1;
        g[i] = INF;
    }

    inOpen[start] = 1;
    g[start] = 0;

    while (1) {
        int u = -1;
        double best = 1e9;

        for (i = 0; i < N; i++)
            if (inOpen[i] && h[i] < best) {
                best = h[i];
                u = i;
            }

        if (u == -1) {
            printf("No route found.\n");
            break;
        }

        inOpen[u] = 0;
        inClosed[u] = 1;
        step++;

        printf("\nStep %d: expand %s (h=%.2f, distance so far=%d)\n",
               step, spot[u], h[u], g[u]);

        printf("  Open   : ");
        for (i = 0; i < N; i++)
            if (inOpen[i])
                printf("%s(h=%.2f) ", spot[i], h[i]);
        printf("\n  Closed : ");
        for (i = 0; i < N; i++)
            if (inClosed[i])
                printf("%s ", spot[i]);
        printf("\n");

        if (u == goal)
            break;

        for (v = 0; v < N; v++) {
            if (road[u][v] > 0 && !inClosed[v] && !inOpen[v]) {
                inOpen[v] = 1;
                parent[v] = u;
                g[v] = g[u] + road[u][v];
            }
        }
    }

    if (inClosed[goal]) {
        int path[N], len = 0, c = goal;

        while (c != -1) {
            path[len++] = c;
            c = parent[c];
        }

        printf("\nRecommended route : ");
        for (i = len - 1; i >= 0; i--) {
            printf("%s", spot[path[i]]);
            if (i > 0)
                printf(" -> ");
        }
        printf("\nTotal distance : %d km\n", g[goal]);
    }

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
#include <stdio.h>
#include <string.h>

#define MAX_STATE 16
#define MAX_FACT  4
#define MAX_ACT   8
#define MAX_STACK 64

typedef struct {
    char name[40];
    char pre[MAX_FACT][40];
    int npre;
    char add[MAX_FACT][40];
    int nadd;
    char del[MAX_FACT][40];
    int ndel;
} Action;

typedef struct {
    int is_action;          /* 1 = action, 0 = goal */
    int action_no;
    char goal[40];
} StackItem;

Action actions[MAX_ACT];
int action_count = 0;

char state[MAX_STATE][40];
int state_count = 0;

StackItem stack[MAX_STACK];
int top = 0;

int in_state(const char *fact)
{
    int i;

    for (i = 0; i < state_count; i++)
        if (strcmp(state[i], fact) == 0)
            return 1;
    return 0;
}

void add_fact(const char *fact)
{
    if (!in_state(fact)) {
        strcpy(state[state_count], fact);
        state_count++;
    }
}

void delete_fact(const char *fact)
{
    int i;

    for (i = 0; i < state_count; i++) {
        if (strcmp(state[i], fact) == 0) {
            strcpy(state[i], state[state_count - 1]);
            state_count--;
            return;
        }
    }
}

int new_action(const char *name)
{
    strcpy(actions[action_count].name, name);
    actions[action_count].npre = 0;
    actions[action_count].nadd = 0;
    actions[action_count].ndel = 0;
    return action_count++;
}

void add_pre(int a, const char *fact)
{
    strcpy(actions[a].pre[actions[a].npre], fact);
    actions[a].npre++;
}

void add_add(int a, const char *fact)
{
    strcpy(actions[a].add[actions[a].nadd], fact);
    actions[a].nadd++;
}

void add_del(int a, const char *fact)
{
    strcpy(actions[a].del[actions[a].ndel], fact);
    actions[a].ndel++;
}

void push_goal(const char *goal)
{
    stack[top].is_action = 0;
    stack[top].action_no = -1;
    strcpy(stack[top].goal, goal);
    top++;
}

void push_action(int a)
{
    stack[top].is_action = 1;
    stack[top].action_no = a;
    strcpy(stack[top].goal, "");
    top++;
}

void print_stack(void)
{
    int i;

    printf("  Goal stack: ");
    if (top == 0)
        printf("(empty)");
    for (i = top - 1; i >= 0; i--) {
        if (stack[i].is_action)
            printf("[do %s] ", actions[stack[i].action_no].name);
        else
            printf("[%s] ", stack[i].goal);
    }
    printf("\n");
}

int pre_ok(int a)
{
    int i;

    for (i = 0; i < actions[a].npre; i++)
        if (!in_state(actions[a].pre[i]))
            return 0;
    return 1;
}

void apply_action(int a)
{
    int i;

    for (i = 0; i < actions[a].ndel; i++)
        delete_fact(actions[a].del[i]);
    for (i = 0; i < actions[a].nadd; i++)
        add_fact(actions[a].add[i]);

    printf("  Execute: %s\n", actions[a].name);
}

int find_action(const char *goal)
{
    int a, i;

    for (a = 0; a < action_count; a++)
        for (i = 0; i < actions[a].nadd; i++)
            if (strcmp(actions[a].add[i], goal) == 0)
                return a;
    return -1;
}

int main(void)
{
    int i, a, step = 0;
    StackItem item;

    add_fact("robot_at_storage");
    add_fact("package_at_storage");
    add_fact("vehicle_at_loading");

    a = new_action("pick_up_package");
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

    printf("GOAL STACK PLANNING - WAREHOUSE ROBOT\n");
    printf("-------------------------------------\n");
    printf("Initial state:\n");
    for (i = 0; i < state_count; i++)
        printf("  - %s\n", state[i]);

    push_goal("package_on_vehicle");

    while (top > 0 && step < 100) {
        step++;
        item = stack[--top];

        printf("\nStep %d\n", step);
        if (item.is_action)
            printf("  Pop action: %s\n", actions[item.action_no].name);
        else
            printf("  Pop goal  : %s\n", item.goal);

        if (item.is_action) {
            if (pre_ok(item.action_no)) {
                apply_action(item.action_no);
            } else {
                push_action(item.action_no);
                for (i = actions[item.action_no].npre - 1; i >= 0; i--)
                    if (!in_state(actions[item.action_no].pre[i]))
                        push_goal(actions[item.action_no].pre[i]);
            }
        } else {
            if (in_state(item.goal)) {
                printf("  Goal already true: %s\n", item.goal);
            } else {
                a = find_action(item.goal);
                if (a == -1) {
                    printf("  No action can achieve: %s\n", item.goal);
                    break;
                }
                push_action(a);
                for (i = actions[a].npre - 1; i >= 0; i--)
                    if (!in_state(actions[a].pre[i]))
                        push_goal(actions[a].pre[i]);
            }
        }

        print_stack();
    }

    if (in_state("package_on_vehicle"))
        printf("\nPlan succeeded: package is on the delivery vehicle.\n");
    else
        printf("\nPlan failed.\n");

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
#include <stdio.h>
#include <string.h>

#define MAX_STATE 16
#define MAX_FACT  4
#define MAX_ACT   8
#define MAX_STACK 64

typedef struct {
    char name[40];
    char pre[MAX_FACT][40];
    int npre;
    char add[MAX_FACT][40];
    int nadd;
    char del[MAX_FACT][40];
    int ndel;
} Action;

typedef struct {
    int is_action;
    int action_no;
    char goal[40];
} StackItem;

Action actions[MAX_ACT];
int action_count = 0;

char state[MAX_STATE][40];
int state_count = 0;

StackItem stack[MAX_STACK];
int top = 0;

int in_state(const char *fact)
{
    int i;

    for (i = 0; i < state_count; i++)
        if (strcmp(state[i], fact) == 0)
            return 1;
    return 0;
}

void add_fact(const char *fact)
{
    if (!in_state(fact)) {
        strcpy(state[state_count], fact);
        state_count++;
    }
}

void delete_fact(const char *fact)
{
    int i;

    for (i = 0; i < state_count; i++) {
        if (strcmp(state[i], fact) == 0) {
            strcpy(state[i], state[state_count - 1]);
            state_count--;
            return;
        }
    }
}

int new_action(const char *name)
{
    strcpy(actions[action_count].name, name);
    actions[action_count].npre = 0;
    actions[action_count].nadd = 0;
    actions[action_count].ndel = 0;
    return action_count++;
}

void add_pre(int a, const char *fact)
{
    strcpy(actions[a].pre[actions[a].npre], fact);
    actions[a].npre++;
}

void add_add(int a, const char *fact)
{
    strcpy(actions[a].add[actions[a].nadd], fact);
    actions[a].nadd++;
}

void add_del(int a, const char *fact)
{
    strcpy(actions[a].del[actions[a].ndel], fact);
    actions[a].ndel++;
}

void push_goal(const char *goal)
{
    stack[top].is_action = 0;
    stack[top].action_no = -1;
    strcpy(stack[top].goal, goal);
    top++;
}

void push_action(int a)
{
    stack[top].is_action = 1;
    stack[top].action_no = a;
    strcpy(stack[top].goal, "");
    top++;
}

void print_stack(void)
{
    int i;

    printf("  Goal stack: ");
    if (top == 0)
        printf("(empty)");
    for (i = top - 1; i >= 0; i--) {
        if (stack[i].is_action)
            printf("[do %s] ", actions[stack[i].action_no].name);
        else
            printf("[%s] ", stack[i].goal);
    }
    printf("\n");
}

int pre_ok(int a)
{
    int i;

    for (i = 0; i < actions[a].npre; i++)
        if (!in_state(actions[a].pre[i]))
            return 0;
    return 1;
}

void apply_action(int a)
{
    int i;

    for (i = 0; i < actions[a].ndel; i++)
        delete_fact(actions[a].del[i]);
    for (i = 0; i < actions[a].nadd; i++)
        add_fact(actions[a].add[i]);

    printf("  Execute: %s\n", actions[a].name);
}

int find_action(const char *goal)
{
    int a, i;

    for (a = 0; a < action_count; a++)
        for (i = 0; i < actions[a].nadd; i++)
            if (strcmp(actions[a].add[i], goal) == 0)
                return a;
    return -1;
}

int main(void)
{
    int i, a, step = 0;
    StackItem item;

    add_fact("power_off");
    add_fact("lights_off");
    add_fact("ac_off");
    add_fact("door_locked");
    add_fact("key_available");
    add_fact("curtains_closed");

    a = new_action("switch_on_power");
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

    printf("GOAL STACK PLANNING - SMART HOME\n");
    printf("--------------------------------\n");
    printf("Initial state:\n");
    for (i = 0; i < state_count; i++)
        printf("  - %s\n", state[i]);

    /* pushed in reverse so lights are handled first */
    push_goal("curtains_open");
    push_goal("door_unlocked");
    push_goal("ac_on");
    push_goal("lights_on");

    while (top > 0 && step < 100) {
        step++;
        item = stack[--top];

        printf("\nStep %d\n", step);
        if (item.is_action)
            printf("  Pop action: %s\n", actions[item.action_no].name);
        else
            printf("  Pop goal  : %s\n", item.goal);

        if (item.is_action) {
            if (pre_ok(item.action_no)) {
                apply_action(item.action_no);
            } else {
                push_action(item.action_no);
                for (i = actions[item.action_no].npre - 1; i >= 0; i--)
                    if (!in_state(actions[item.action_no].pre[i]))
                        push_goal(actions[item.action_no].pre[i]);
            }
        } else {
            if (in_state(item.goal)) {
                printf("  Goal already true: %s\n", item.goal);
            } else {
                a = find_action(item.goal);
                if (a == -1) {
                    printf("  No action can achieve: %s\n", item.goal);
                    break;
                }
                push_action(a);
                for (i = actions[a].npre - 1; i >= 0; i--)
                    if (!in_state(actions[a].pre[i]))
                        push_goal(actions[a].pre[i]);
            }
        }

        print_stack();
    }

    if (in_state("lights_on") && in_state("ac_on") &&
        in_state("door_unlocked") && in_state("curtains_open"))
        printf("\nPlan succeeded: house is ready for the resident.\n");
    else
        printf("\nPlan failed.\n");

    return 0;
}
