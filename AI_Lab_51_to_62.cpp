/* ============================================================
   AI LAB - PRACTICE PROBLEMS
   File : AI_Lab_51_to_62.c
   Note : Every problem below is a complete, independent C
          program. Copy one problem (its header comment plus the
          code) into a new file and compile it directly.
   ============================================================ */

/* ============================================================
   PROBLEM 51
   Job Scheduling using Ant Colony Optimization
   ------------------------------------------------------------
   A manufacturing company has five machines and ten production
   jobs. Each job requires processing on a specific machine and
   has a processing time. Some jobs must wait for a predecessor.
   Develop an ACO-based scheduling system that finds a job
   sequence with minimum total production time (makespan).
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define NJ 10
#define NM 5
#define ANTS 15
#define ITER 60
#define ALPHA 1.0
#define BETA 2.0
#define EVAP 0.85
#define Q 100.0

const char *jobName[NJ] = {
    "J1", "J2", "J3", "J4", "J5", "J6", "J7", "J8", "J9", "J10"
};

int machine[NJ] = {0, 1, 2, 3, 4, 0, 1, 2, 3, 4};
int ptime[NJ]   = {4, 3, 5, 2, 6, 3, 4, 2, 5, 3};
int prereq[NJ]  = {-1, -1, 0, 1, 2, -1, 3, 5, 6, 7};

/* pheromone[previous + 1][next], row 0 means "no previous job" */
double pher[NJ + 1][NJ];

int build_schedule(int order[], int start[], int finish[])
{
    int ready[NM] = {0};
    int i, j, m, s, makespan = 0;

    for (i = 0; i < NJ; i++) {
        j = order[i];
        m = machine[j];
        s = 0;

        if (prereq[j] >= 0 && finish[prereq[j]] > s)
            s = finish[prereq[j]];
        if (ready[m] > s)
            s = ready[m];

        start[j] = s;
        finish[j] = s + ptime[j];
        ready[m] = finish[j];

        if (finish[j] > makespan)
            makespan = finish[j];
    }
    return makespan;
}

void construct(int order[])
{
    int done[NJ] = {0};
    int count = 0, i, k, prev = -1;
    double prob[NJ], sum, r;

    while (count < NJ) {
        sum = 0.0;
        k = -1;

        for (i = 0; i < NJ; i++) {
            prob[i] = 0.0;
            if (done[i])
                continue;
            if (prereq[i] >= 0 && !done[prereq[i]])
                continue;

            prob[i] = pow(pher[prev + 1][i], ALPHA) *
                      pow(1.0 / ptime[i], BETA);
            sum += prob[i];
        }

        r = (double)rand() / RAND_MAX * sum;

        for (i = 0; i < NJ; i++) {
            if (prob[i] <= 0.0)
                continue;
            k = i;
            r -= prob[i];
            if (r <= 0.0)
                break;
        }

        order[count++] = k;
        done[k] = 1;
        prev = k;
    }
}

int main(void)
{
    int order[NJ], bestOrder[NJ];
    int start[NJ], finish[NJ];
    double deposit[NJ + 1][NJ];
    int i, j, it, a;
    int bestMakespan = 100000;

    srand(1);

    for (i = 0; i <= NJ; i++)
        for (j = 0; j < NJ; j++)
            pher[i][j] = 1.0;

    for (it = 0; it < ITER; it++) {
        for (i = 0; i <= NJ; i++)
            for (j = 0; j < NJ; j++)
                deposit[i][j] = 0.0;

        for (a = 0; a < ANTS; a++) {
            int ms, prev = -1;

            construct(order);
            ms = build_schedule(order, start, finish);

            if (ms < bestMakespan) {
                bestMakespan = ms;
                for (i = 0; i < NJ; i++)
                    bestOrder[i] = order[i];
            }

            for (i = 0; i < NJ; i++) {
                deposit[prev + 1][order[i]] += Q / ms;
                prev = order[i];
            }
        }

        for (i = 0; i <= NJ; i++)
            for (j = 0; j < NJ; j++)
                pher[i][j] = EVAP * pher[i][j] + deposit[i][j] / ANTS;

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best makespan = %d\n",
                   it + 1, bestMakespan);
    }

    build_schedule(bestOrder, start, finish);

    printf("\nBest job sequence : ");
    for (i = 0; i < NJ; i++)
        printf("%s ", jobName[bestOrder[i]]);
    printf("\nMinimum production time (makespan) : %d\n\n", bestMakespan);

    printf("Job   Machine   Start   Finish\n");
    printf("--------------------------------\n");
    for (i = 0; i < NJ; i++)
        printf("%-5s %-9d %-7d %-7d\n",
               jobName[i], machine[i], start[i], finish[i]);

    return 0;
}










/* ============================================================
   PROBLEM 52
   Warehouse Pathfinding using Ant Colony Optimization
   ------------------------------------------------------------
   An automated robot operates in a warehouse represented as a
   2D grid. 1 represents an obstacle and 0 a free cell. The robot
   must move from S to G using only up, down, left and right
   moves. Develop an ACO-based pathfinding system that finds the
   shortest collision-free path and displays it on the grid.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define R 8
#define C 8
#define ANTS 20
#define ITER 40
#define ALPHA 1.0
#define BETA 2.0
#define EVAP 0.9
#define Q 100.0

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

double pher[R][C];
int bestPath[R * C][2];
int bestLen = 100000;

void run_ant(void)
{
    int vis[R][C] = {0};
    int path[R * C][2];
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int len = 1, r = 0, c = 0, found = 0;

    vis[0][0] = 1;
    path[0][0] = 0;
    path[0][1] = 0;

    while (len < R * C) {
        double prob[4], sum = 0.0, x;
        int k, t, nr, nc, choices = 0;

        if (r == R - 1 && c == C - 1) {
            found = 1;
            break;
        }

        for (k = 0; k < 4; k++) {
            prob[k] = 0.0;
            nr = r + dr[k];
            nc = c + dc[k];

            if (nr < 0 || nr >= R || nc < 0 || nc >= C)
                continue;
            if (grid[nr][nc] == 1 || vis[nr][nc])
                continue;

            {
                int dist = abs(nr - (R - 1)) + abs(nc - (C - 1));
                prob[k] = pow(pher[nr][nc], ALPHA) *
                          pow(1.0 / (1.0 + dist), BETA);
            }
            sum += prob[k];
            choices++;
        }

        if (choices == 0)
            break;

        x = (double)rand() / RAND_MAX * sum;
        k = -1;
        for (t = 0; t < 4; t++) {
            if (prob[t] <= 0.0)
                continue;
            k = t;
            x -= prob[t];
            if (x <= 0.0)
                break;
        }

        r += dr[k];
        c += dc[k];
        vis[r][c] = 1;
        path[len][0] = r;
        path[len][1] = c;
        len++;
    }

    if (found) {
        int i;

        if (len < bestLen) {
            bestLen = len;
            for (i = 0; i < len; i++) {
                bestPath[i][0] = path[i][0];
                bestPath[i][1] = path[i][1];
            }
        }
        for (i = 0; i < len; i++)
            pher[path[i][0]][path[i][1]] += Q / len;
    }
}

int main(void)
{
    int r, c, i, it;
    char show[R][C];

    srand(1);

    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++)
            pher[r][c] = 0.1;

    for (it = 0; it < ITER; it++) {
        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                pher[r][c] *= EVAP;

        for (i = 0; i < ANTS; i++)
            run_ant();

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best path length = %d\n",
                   it + 1, bestLen);
    }

    printf("\nShortest path found : %d steps\n", bestLen - 1);

    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++)
            show[r][c] = grid[r][c] ? '#' : '.';

    for (i = 0; i < bestLen; i++)
        show[bestPath[i][0]][bestPath[i][1]] = '*';

    show[0][0] = 'S';
    show[R - 1][C - 1] = 'G';

    printf("Warehouse grid (S=start, G=goal, #=obstacle, *=path):\n");
    for (r = 0; r < R; r++) {
        for (c = 0; c < C; c++)
            printf("%c ", show[r][c]);
        printf("\n");
    }

    return 0;
}










/* ============================================================
   PROBLEM 53
   Electric Vehicle Route Planning using ACO
   ------------------------------------------------------------
   An electric vehicle must travel from its starting location to
   a destination through a city with multiple charging stations.
   The vehicle has limited battery capacity. Develop an ACO-based
   route planning system that minimises travelling distance while
   ensuring the battery never runs out.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define N 6
#define ANTS 20
#define ITER 40
#define ALPHA 1.0
#define BETA 2.0
#define EVAP 0.9
#define Q 10.0
#define BATTERY 100

const char *place[N] = {
    "Start", "Station A", "Station B", "Station C",
    "Station D", "Destination"
};

int dist[N][N] = {
    {0, 30, 45, 60, 90, 0},
    {30, 0, 25, 0, 40, 80},
    {45, 25, 0, 20, 35, 70},
    {60, 0, 20, 0, 30, 50},
    {90, 40, 35, 30, 0, 40},
    {0, 80, 70, 50, 40, 0}
};

double pher[N][N];
double deposit[N][N];
int bestRoute[N];
int bestLen = 0;
int bestCost = 1000000;

void run_ant(void)
{
    int vis[N] = {0};
    int route[N];
    int len = 1, cur = 0, battery = BATTERY, cost = 0, ok = 0;

    vis[0] = 1;
    route[0] = 0;

    while (len < N) {
        double prob[N], sum = 0.0, x;
        int v, k = -1;

        if (cur == N - 1) {
            ok = 1;
            break;
        }

        for (v = 0; v < N; v++) {
            prob[v] = 0.0;
            if (vis[v] || dist[cur][v] == 0)
                continue;
            if (dist[cur][v] > battery)
                continue;

            prob[v] = pow(pher[cur][v], ALPHA) *
                      pow(1.0 / dist[cur][v], BETA);
            sum += prob[v];
        }

        if (sum <= 0.0)
            break;

        x = (double)rand() / RAND_MAX * sum;
        for (v = 0; v < N; v++) {
            if (prob[v] <= 0.0)
                continue;
            k = v;
            x -= prob[v];
            if (x <= 0.0)
                break;
        }

        cost += dist[cur][k];
        battery -= dist[cur][k];

        if (k >= 1 && k <= 4)          /* charging station */
            battery = BATTERY;

        route[len++] = k;
        vis[k] = 1;
        cur = k;
    }

    if (ok) {
        int i;

        if (cost < bestCost) {
            bestCost = cost;
            bestLen = len;
            for (i = 0; i < len; i++)
                bestRoute[i] = route[i];
        }

        for (i = 0; i + 1 < len; i++) {
            deposit[route[i]][route[i + 1]] += Q / cost;
            deposit[route[i + 1]][route[i]] += Q / cost;
        }
    }
}

int main(void)
{
    int i, j, it;
    const char *chargers[N] = {"", "Station A", "Station B", "Station C", "Station D", ""};

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            pher[i][j] = 0.1;

    for (it = 0; it < ITER; it++) {
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                deposit[i][j] = 0.0;

        for (i = 0; i < ANTS; i++)
            run_ant();

        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                pher[i][j] = EVAP * pher[i][j] + deposit[i][j] / ANTS;

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best distance = %d\n",
                   it + 1, bestCost);
    }

    printf("\nBest route : ");
    for (i = 0; i < bestLen; i++) {
        printf("%s", place[bestRoute[i]]);
        if (i < bestLen - 1)
            printf(" -> ");
    }
    printf("\nTotal distance : %d km\n", bestCost);

    printf("Charging stops : ");
    {
        int any = 0;
        for (i = 0; i < bestLen; i++) {
            if (bestRoute[i] >= 1 && bestRoute[i] <= 4) {
                printf("%s ", chargers[bestRoute[i]]);
                any = 1;
            }
        }
        if (!any)
            printf("None");
    }
    printf("\n");

    return 0;
}










/* ============================================================
   PROBLEM 54
   Water Distribution Network using Ant Colony Optimization
   ------------------------------------------------------------
   A municipality wants to connect a central reservoir to several
   residential areas. Every possible pipeline has a different
   installation cost. Develop an ACO-based system that finds a
   low-cost network connecting all required locations, i.e. a
   minimum-cost spanning tree.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define N 8
#define ANTS 20
#define ITER 40
#define ALPHA 1.0
#define BETA 2.0
#define EVAP 0.9
#define Q 10.0

const char *node[N] = {
    "Reservoir", "Area 1", "Area 2", "Area 3",
    "Area 4", "Area 5", "Area 6", "Area 7"
};

int cost[N][N] = {
    {0, 12, 18, 25, 30, 22, 35, 40},
    {12, 0, 15, 20, 28, 18, 30, 36},
    {18, 15, 0, 10, 22, 12, 24, 30},
    {25, 20, 10, 0, 14, 8, 18, 24},
    {30, 28, 22, 14, 0, 16, 10, 15},
    {22, 18, 12, 8, 16, 0, 12, 18},
    {35, 30, 24, 18, 10, 12, 0, 9},
    {40, 36, 30, 24, 15, 18, 9, 0}
};

double pher[N][N];
double deposit[N][N];
int bestEdges[N - 1][2];
int bestCost = 1000000;

void run_ant(void)
{
    int inTree[N] = {0};
    int edges[N - 1][2];
    int count = 0, total = 0;

    inTree[0] = 1;

    while (count < N - 1) {
        double prob[N][N], sum = 0.0, x;
        int u, v, au = -1, av = -1, chosen = 0;

        for (u = 0; u < N; u++)
            for (v = 0; v < N; v++)
                prob[u][v] = 0.0;

        for (u = 0; u < N; u++) {
            if (!inTree[u])
                continue;
            for (v = 0; v < N; v++) {
                if (inTree[v] || cost[u][v] == 0)
                    continue;

                prob[u][v] = pow(pher[u][v], ALPHA) *
                             pow(1.0 / cost[u][v], BETA);
                sum += prob[u][v];
            }
        }

        if (sum <= 0.0)
            return;

        x = (double)rand() / RAND_MAX * sum;

        for (u = 0; u < N && !chosen; u++) {
            for (v = 0; v < N; v++) {
                if (prob[u][v] <= 0.0)
                    continue;

                au = u;
                av = v;
                x -= prob[u][v];
                if (x <= 0.0) {
                    chosen = 1;
                    break;
                }
            }
        }

        if (au == -1)
            return;

        edges[count][0] = au;
        edges[count][1] = av;
        count++;
        inTree[av] = 1;
        total += cost[au][av];
    }

    if (total < bestCost) {
        int i;

        bestCost = total;
        for (i = 0; i < N - 1; i++) {
            bestEdges[i][0] = edges[i][0];
            bestEdges[i][1] = edges[i][1];
        }
    }

    {
        int i;
        for (i = 0; i < N - 1; i++) {
            deposit[edges[i][0]][edges[i][1]] += Q / total;
            deposit[edges[i][1]][edges[i][0]] += Q / total;
        }
    }
}

int main(void)
{
    int i, j, it;

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            pher[i][j] = 0.1;

    for (it = 0; it < ITER; it++) {
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                deposit[i][j] = 0.0;

        for (i = 0; i < ANTS; i++)
            run_ant();

        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                pher[i][j] = EVAP * pher[i][j] + deposit[i][j] / ANTS;

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best network cost = %d\n",
                   it + 1, bestCost);
    }

    printf("\nOptimised pipeline network:\n");
    for (i = 0; i < N - 1; i++)
        printf("  %s -- %s  (cost %d)\n",
               node[bestEdges[i][0]], node[bestEdges[i][1]],
               cost[bestEdges[i][0]][bestEdges[i][1]]);

    printf("Total installation cost : %d\n", bestCost);

    return 0;
}










/* ============================================================
   PROBLEM 55
   Feature Selection using Ant Colony Optimization
   ------------------------------------------------------------
   A machine learning dataset contains 20 features. Some are
   irrelevant or redundant. Develop an ACO-based feature selection
   system in which each ant builds a candidate feature subset.
   Fitness uses classification accuracy and the number of selected
   features. Compare performance using all features and the
   selected subset.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NF 20
#define ANTS 20
#define ITER 60

double weight[NF] = {
    0.95, 0.90, 0.85, 0.80, 0.75, 0.70, 0.65, 0.60, 0.55, 0.50,
    0.05, 0.05, 0.05, 0.05, 0.05, 0.05, 0.05, 0.05, 0.05, 0.05
};

double pher[NF];
double totalWeight = 0.0;

/* accuracy is based on the total importance of selected features */
double evaluate(int sel[], int *count, double *acc)
{
    int i, c = 0;
    double w = 0.0;

    for (i = 0; i < NF; i++) {
        if (sel[i]) {
            c++;
            w += weight[i];
        }
    }

    if (c == 0) {
        *count = 0;
        *acc = 0.0;
        return -1000000.0;
    }

    *count = c;
    *acc = 100.0 * w / totalWeight;

    /* penalty for using too many features */
    return *acc - 4.0 * c;
}

int main(void)
{
    int bestSel[NF] = {0}, sel[NF];
    int bestCount = 0, bestAcc = 0;
    double bestFit = -1000000.0;
    int i, it, a;

    srand(1);

    for (i = 0; i < NF; i++) {
        pher[i] = 0.5;
        totalWeight += weight[i];
    }

    for (it = 0; it < ITER; it++) {
        double deposit[NF];

        for (i = 0; i < NF; i++)
            deposit[i] = 0.0;

        for (a = 0; a < ANTS; a++) {
            int count, any = 0;
            double acc, fit;

            for (i = 0; i < NF; i++) {
                double p = pher[i] * (0.25 + 0.75 * weight[i]);
                sel[i] = ((double)rand() / RAND_MAX < p);
                any += sel[i];
            }

            if (!any)
                sel[rand() % NF] = 1;

            fit = evaluate(sel, &count, &acc);

            if (fit > bestFit) {
                bestFit = fit;
                bestCount = count;
                bestAcc = (int)(acc + 0.5);
                for (i = 0; i < NF; i++)
                    bestSel[i] = sel[i];
            }

            for (i = 0; i < NF; i++)
                if (sel[i] && fit > 0.0)
                    deposit[i] += fit / 50.0;
        }

        for (i = 0; i < NF; i++) {
            pher[i] = 0.9 * pher[i] + deposit[i] / ANTS;
            if (pher[i] < 0.05)
                pher[i] = 0.05;
            if (pher[i] > 0.95)
                pher[i] = 0.95;
        }

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best fitness = %.2f\n",
                   it + 1, bestFit);
    }

    printf("\nSelected feature subset : ");
    for (i = 0; i < NF; i++)
        if (bestSel[i])
            printf("F%d ", i + 1);
    printf("\nFeatures selected : %d\n", bestCount);
    printf("Accuracy with selected features : %d%%\n", bestAcc);
    printf("Fitness of best subset : %.2f\n", bestFit);
    printf("\nComparison:\n");
    printf("  All 20 features : accuracy = 100%%, fitness = %.2f\n",
           100.0 - 4.0 * NF);
    printf("  Selected subset : accuracy = %d%%, fitness = %.2f\n",
           bestAcc, bestFit);

    return 0;
}










/* ============================================================
   PROBLEM 56
   Image Segmentation using Ant Colony Optimization
   ------------------------------------------------------------
   A medical imaging application must segment an image into
   regions based on pixel intensity. Develop an ACO-based system
   that finds two optimal intensity thresholds. Fitness uses the
   between-class variance (Otsu criterion). Show the thresholds
   and the resulting intensity classes.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define BINS 256
#define ANTS 20
#define ITER 40
#define EVAP 0.9
#define Q 1.0

int hist[BINS];
double cumCnt[BINS], cumVal[BINS];
double totalPx = 0.0, totalVal = 0.0, meanAll = 0.0;

double pher1[BINS], pher2[BINS];
int bestT1 = 0, bestT2 = 0;
double bestVar = -1.0;

double variance(int t1, int t2)
{
    double c0 = cumCnt[t1];
    double v0 = cumVal[t1];
    double c1 = cumCnt[t2] - cumCnt[t1];
    double v1 = cumVal[t2] - cumVal[t1];
    double c2 = totalPx - cumCnt[t2];
    double v2 = totalVal - cumVal[t2];

    double w0 = c0 / totalPx;
    double w1 = c1 / totalPx;
    double w2 = c2 / totalPx;

    double m0 = (c0 > 0) ? v0 / c0 : 0.0;
    double m1 = (c1 > 0) ? v1 / c1 : 0.0;
    double m2 = (c2 > 0) ? v2 / c2 : 0.0;

    return w0 * (m0 - meanAll) * (m0 - meanAll) +
           w1 * (m1 - meanAll) * (m1 - meanAll) +
           w2 * (m2 - meanAll) * (m2 - meanAll);
}

int choose_value(double p[], int lo, int hi)
{
    double sum = 0.0, x;
    int t, k = lo;

    for (t = lo; t <= hi; t++)
        sum += p[t];

    if (sum <= 0.0)
        return lo;

    x = (double)rand() / RAND_MAX * sum;

    for (t = lo; t <= hi; t++) {
        k = t;
        x -= p[t];
        if (x <= 0.0)
            break;
    }
    return k;
}

int main(void)
{
    int v, it, a;

    srand(1);

    /* build a synthetic image histogram with three intensity regions */
    for (v = 0; v < BINS; v++) {
        double val = 1200.0 * exp(-((v - 60.0) * (v - 60.0)) / (2.0 * 15 * 15))
                   + 1800.0 * exp(-((v - 130.0) * (v - 130.0)) / (2.0 * 18 * 18))
                   + 900.0 * exp(-((v - 200.0) * (v - 200.0)) / (2.0 * 12 * 12));

        hist[v] = (int)(val + 0.5);
    }

    for (v = 0; v < BINS; v++) {
        cumCnt[v] = hist[v] + (v > 0 ? cumCnt[v - 1] : 0.0);
        cumVal[v] = v * hist[v] + (v > 0 ? cumVal[v - 1] : 0.0);
        pher1[v] = 1.0;
        pher2[v] = 1.0;
    }

    totalPx = cumCnt[BINS - 1];
    totalVal = cumVal[BINS - 1];
    meanAll = totalVal / totalPx;

    for (it = 0; it < ITER; it++) {
        for (v = 0; v < BINS; v++) {
            pher1[v] *= EVAP;
            pher2[v] *= EVAP;
        }

        for (a = 0; a < ANTS; a++) {
            int t1 = choose_value(pher1, 10, 120);
            int t2 = choose_value(pher2, t1 + 10, 245);
            double var = variance(t1, t2);

            if (var > bestVar) {
                bestVar = var;
                bestT1 = t1;
                bestT2 = t2;
            }

            pher1[t1] += Q * (var + 1.0) / 1000.0;
            pher2[t2] += Q * (var + 1.0) / 1000.0;
        }

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best between-class variance = %.2f\n",
                   it + 1, bestVar);
    }

    printf("\nOptimal thresholds : T1 = %d, T2 = %d\n", bestT1, bestT2);

    {
        double c0 = cumCnt[bestT1];
        double c1 = cumCnt[bestT2] - cumCnt[bestT1];
        double c2 = totalPx - cumCnt[bestT2];
        double m0 = c0 > 0 ? cumVal[bestT1] / c0 : 0.0;
        double m1 = c1 > 0 ? (cumVal[bestT2] - cumVal[bestT1]) / c1 : 0.0;
        double m2 = c2 > 0 ? (totalVal - cumVal[bestT2]) / c2 : 0.0;

        printf("\nSegmented intensity regions:\n");
        printf("  Region 1 : 0   - %-3d  pixels = %.0f  mean = %.2f\n",
               bestT1, c0, m0);
        printf("  Region 2 : %-3d - %-3d  pixels = %.0f  mean = %.2f\n",
               bestT1 + 1, bestT2, c1, m1);
        printf("  Region 3 : %-3d - 255  pixels = %.0f  mean = %.2f\n",
               bestT2 + 1, c2, m2);
        printf("  Between-class variance = %.2f\n", bestVar);
    }

    return 0;
}










/* ============================================================
   PROBLEM 57
   Communication Tower Placement using ACO
   ------------------------------------------------------------
   A telecom company wants to install communication towers to
   provide maximum geographical coverage at minimum installation
   cost. Possible tower locations are nodes with a coverage area
   and an installation cost. Develop an ACO-based placement
   system and report the selected towers and coverage percentage.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NC 8
#define CELLS 20
#define ANTS 20
#define ITER 40
#define EVAP 0.9

const char *tower[NC] = {"T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8"};
int cost[NC] = {12, 10, 15, 11, 14, 9, 13, 16};
int cover[NC];
double pher[NC];

int bestSel[NC];
double bestFit = -1000000.0;
int bestCovered = 0, bestCost = 0;

int count_bits(int mask)
{
    int c = 0;

    while (mask) {
        c += mask & 1;
        mask >>= 1;
    }
    return c;
}

double evaluate(int sel[], int *covered, int *costSum)
{
    int i, mask = 0, c = 0;

    for (i = 0; i < NC; i++) {
        if (sel[i]) {
            mask |= cover[i];
            c += cost[i];
        }
    }

    *covered = count_bits(mask);
    *costSum = c;

    return 100.0 * (*covered) / CELLS - 0.6 * c;
}

int main(void)
{
    int i, k, it, a;

    srand(1);

    for (i = 0; i < NC; i++) {
        cover[i] = 0;
        for (k = 0; k < 6; k++) {
            int cell = (i * 3 + k) % CELLS;
            cover[i] |= (1 << cell);
        }
        pher[i] = 0.5;
    }

    for (it = 0; it < ITER; it++) {
        double deposit[NC];

        for (i = 0; i < NC; i++)
            deposit[i] = 0.0;

        for (a = 0; a < ANTS; a++) {
            int sel[NC], any = 0, covered, cst;
            double fit;

            for (i = 0; i < NC; i++) {
                sel[i] = ((double)rand() / RAND_MAX < pher[i]);
                any += sel[i];
            }

            if (!any)
                sel[rand() % NC] = 1;

            fit = evaluate(sel, &covered, &cst);

            if (fit > bestFit) {
                bestFit = fit;
                bestCovered = covered;
                bestCost = cst;
                for (i = 0; i < NC; i++)
                    bestSel[i] = sel[i];
            }

            for (i = 0; i < NC; i++)
                if (sel[i] && fit > 0.0)
                    deposit[i] += fit / 100.0;
        }

        for (i = 0; i < NC; i++) {
            pher[i] = 0.9 * pher[i] + deposit[i] / ANTS;
            if (pher[i] < 0.05)
                pher[i] = 0.05;
            if (pher[i] > 0.95)
                pher[i] = 0.95;
        }

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best fitness = %.2f\n",
                   it + 1, bestFit);
    }

    printf("\nSelected tower locations : ");
    for (i = 0; i < NC; i++)
        if (bestSel[i])
            printf("%s ", tower[i]);

    printf("\nCovered cells : %d out of %d\n", bestCovered, CELLS);
    printf("Coverage : %.1f%%\n", 100.0 * bestCovered / CELLS);
    printf("Installation cost : %d\n", bestCost);
    printf("Fitness : %.2f\n", bestFit);

    return 0;
}










/* ============================================================
   PROBLEM 58
   Examination Timetable using Ant Colony Optimization
   ------------------------------------------------------------
   A university must schedule examinations for several subjects
   in available time slots. Some subjects share students, so they
   cannot be held at the same time. Develop an ACO-based timetable
   system that builds candidate timetables, penalises conflicts
   and produces a timetable with minimum conflicts.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define NS 8
#define NSLOT 4
#define ANTS 20
#define ITER 40
#define ALPHA 1.0
#define BETA 2.0
#define EVAP 0.9
#define Q 100.0

const char *subject[NS] = {
    "AI", "CN", "DBMS", "OS", "ML", "SE", "DSA", "COA"
};

int conflict[NS][NS];
double pher[NS][NSLOT];
int bestAssign[NS];
int bestConflicts = 1000000;

void run_ant(void)
{
    int assign[NS];
    int s, i, slot, conf = 0;

    for (s = 0; s < NS; s++) {
        double prob[NSLOT], sum = 0.0, x;
        int k = 0;

        for (slot = 0; slot < NSLOT; slot++) {
            int c = 0;

            for (i = 0; i < s; i++)
                if (assign[i] == slot && conflict[s][i])
                    c++;

            prob[slot] = pow(pher[s][slot], ALPHA) *
                         pow(1.0 / (1.0 + c), BETA);
            sum += prob[slot];
        }

        x = (double)rand() / RAND_MAX * sum;

        for (slot = 0; slot < NSLOT; slot++) {
            k = slot;
            x -= prob[slot];
            if (x <= 0.0)
                break;
        }

        assign[s] = k;
    }

    for (s = 0; s < NS; s++)
        for (i = s + 1; i < NS; i++)
            if (assign[s] == assign[i] && conflict[s][i])
                conf++;

    if (conf < bestConflicts) {
        bestConflicts = conf;
        for (s = 0; s < NS; s++)
            bestAssign[s] = assign[s];
    }

    for (s = 0; s < NS; s++)
        pher[s][assign[s]] += Q / (1.0 + conf);
}

int main(void)
{
    int pairs[9][2] = {
        {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 5},
        {4, 6}, {5, 7}, {6, 0}, {7, 2}
    };
    int i, j, s, slot, it;

    srand(1);

    for (i = 0; i < NS; i++)
        for (j = 0; j < NS; j++)
            conflict[i][j] = 0;

    for (i = 0; i < 9; i++) {
        int a = pairs[i][0];
        int b = pairs[i][1];
        conflict[a][b] = 1;
        conflict[b][a] = 1;
    }

    for (i = 0; i < NS; i++)
        for (j = 0; j < NSLOT; j++)
            pher[i][j] = 1.0;

    for (it = 0; it < ITER; it++) {
        for (i = 0; i < NS; i++)
            for (j = 0; j < NSLOT; j++)
                pher[i][j] *= EVAP;

        for (i = 0; i < ANTS; i++)
            run_ant();

        if ((it + 1) % 10 == 0)
            printf("Iteration %2d : best conflicts = %d\n",
                   it + 1, bestConflicts);
    }

    printf("\nOptimised examination timetable:\n");
    for (slot = 0; slot < NSLOT; slot++) {
        printf("  Slot %d : ", slot + 1);
        for (s = 0; s < NS; s++)
            if (bestAssign[s] == slot)
                printf("%s ", subject[s]);
        printf("\n");
    }

    printf("Conflicts remaining : %d\n", bestConflicts);
    printf("Fitness score : %d\n", 100 - 10 * bestConflicts);

    return 0;
}










/* ============================================================
   PROBLEM 59
   Robot Navigation on a 6 x 6 Grid using A* Search
   ------------------------------------------------------------
   A warehouse is represented as a 6 x 6 grid. 0 is a free cell,
   1 is an obstacle, S is the start and G is the goal. The robot
   can move up, down, left or right. Implement A* search to find
   a path from S to G and display it on the grid.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define R 6
#define C 6
#define INF 99999

int grid[R][C] = {
    {0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 0},
    {0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 0},
    {0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0}
};

int g[R][C], f[R][C], pr[R][C], pc[R][C];
int inOpen[R][C], inClosed[R][C];

int h(int r, int c, int gr, int gc)
{
    return abs(r - gr) + abs(c - gc);
}

int main(void)
{
    int sr = 0, sc = 0, gr = 5, gc = 5;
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

        printf("Iteration %2d : expand (%d,%d)  g=%d  h=%d  f=%d\n",
               iter, cr, cc, g[cr][cc],
               h(cr, cc, gr, gc), f[cr][cc]);

        if (cr == gr && cc == gc)
            break;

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

        printf("\nPath length : %d steps\n", g[gr][gc]);
        printf("Nodes expanded : %d\n\n", iter);

        printf("Grid (S=start, G=goal, #=obstacle, *=path):\n");
        for (r = 0; r < R; r++) {
            for (c = 0; c < C; c++)
                printf("%c ", show[r][c]);
            printf("\n");
        }
    }

    return 0;
}










/* ============================================================
   PROBLEM 60
   Robot Navigation on a 6 x 6 Grid using Best First Search
   ------------------------------------------------------------
   A warehouse is represented as a 6 x 6 grid. 0 is a free cell,
   1 is an obstacle, S is the start and G is the goal. The robot
   can move up, down, left or right. Implement Best First Search
   using the Manhattan distance to the goal and display the path.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define R 6
#define C 6
#define INF 99999

int grid[R][C] = {
    {0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 0},
    {0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 0},
    {0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0}
};

int parentR[R][C], parentC[R][C];
int inOpen[R][C], inClosed[R][C];
int heur[R][C];

int main(void)
{
    int sr = 0, sc = 0, gr = 5, gc = 5;
    int r, c, k, step = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    char show[R][C];

    for (r = 0; r < R; r++)
        for (c = 0; c < C; c++) {
            parentR[r][c] = -1;
            parentC[r][c] = -1;
            inOpen[r][c] = 0;
            inClosed[r][c] = 0;
            heur[r][c] = abs(r - gr) + abs(c - gc);
        }

    inOpen[sr][sc] = 1;

    while (1) {
        int cr = -1, cc = -1, best = INF;

        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                if (inOpen[r][c] && heur[r][c] < best) {
                    best = heur[r][c];
                    cr = r;
                    cc = c;
                }

        if (cr == -1) {
            printf("No path found.\n");
            break;
        }

        inOpen[cr][cc] = 0;
        inClosed[cr][cc] = 1;
        step++;

        printf("Step %2d : visit (%d,%d)  h=%d\n",
               step, cr, cc, heur[cr][cc]);

        if (cr == gr && cc == gc)
            break;

        for (k = 0; k < 4; k++) {
            int nr = cr + dr[k];
            int nc = cc + dc[k];

            if (nr < 0 || nr >= R || nc < 0 || nc >= C)
                continue;
            if (grid[nr][nc] == 1 || inClosed[nr][nc] || inOpen[nr][nc])
                continue;

            inOpen[nr][nc] = 1;
            parentR[nr][nc] = cr;
            parentC[nr][nc] = cc;
        }
    }

    if (inClosed[gr][gc]) {
        int r2 = gr, c2 = gc, tr, tc, len = 0;

        for (r = 0; r < R; r++)
            for (c = 0; c < C; c++)
                show[r][c] = grid[r][c] ? '#' : '.';

        while (r2 != -1 && c2 != -1) {
            show[r2][c2] = '*';
            len++;
            tr = parentR[r2][c2];
            tc = parentC[r2][c2];
            r2 = tr;
            c2 = tc;
        }

        show[sr][sc] = 'S';
        show[gr][gc] = 'G';

        printf("\nPath length : %d steps\n", len - 1);
        printf("Nodes visited : %d\n\n", step);

        printf("Grid (S=start, G=goal, #=obstacle, *=path):\n");
        for (r = 0; r < R; r++) {
            for (c = 0; c < C; c++)
                printf("%c ", show[r][c]);
            printf("\n");
        }
    }

    return 0;
}










/* ============================================================
   PROBLEM 61
   College Timetable Generation using Backtracking Search
   ------------------------------------------------------------
   A department must schedule five courses: AI (Faculty A, Group
   1), CN (Faculty B, Group 1), DBMS (Faculty A, Group 2), OS
   (Faculty C, Group 2) and ML (Faculty B, Group 3). There are
   four time slots and three classrooms. The same faculty member
   or student group cannot attend two courses simultaneously.
   Implement a search algorithm that generates a valid timetable.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define NC 5
#define NS 4
#define NR 3

const char *course[NC] = {"AI", "CN", "DBMS", "OS", "ML"};
const char *faculty[NC] = {
    "Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"
};
const char *group[NC] = {
    "Group 1", "Group 1", "Group 2", "Group 2", "Group 3"
};
const char *roomName[NR] = {"Room 101", "Room 102", "Room 103"};

int slot[NC], room[NC];
int nodes = 0;

int ok(int c, int s, int r)
{
    int i;

    for (i = 0; i < c; i++) {
        if (slot[i] != s)
            continue;
        if (strcmp(faculty[i], faculty[c]) == 0)
            return 0;
        if (strcmp(group[i], group[c]) == 0)
            return 0;
        if (room[i] == r)
            return 0;
    }
    return 1;
}

int solve(int c)
{
    int s, r;

    nodes++;

    if (c == NC)
        return 1;

    for (s = 0; s < NS; s++)
        for (r = 0; r < NR; r++)
            if (ok(c, s, r)) {
                slot[c] = s;
                room[c] = r;
                if (solve(c + 1))
                    return 1;
            }

    return 0;
}

int main(void)
{
    int i, j, clash = 0;

    if (solve(0)) {
        printf("Valid timetable found\n\n");
        printf("Course   Faculty     Group      Slot   Room\n");
        printf("------------------------------------------------\n");

        for (i = 0; i < NC; i++)
            printf("%-8s %-11s %-10s %-6d %s\n",
                   course[i], faculty[i], group[i],
                   slot[i] + 1, roomName[room[i]]);

        for (i = 0; i < NC; i++)
            for (j = i + 1; j < NC; j++)
                if (slot[i] == slot[j] &&
                    (strcmp(faculty[i], faculty[j]) == 0 ||
                     strcmp(group[i], group[j]) == 0 ||
                     room[i] == room[j]))
                    clash = 1;

        printf("\nSearch nodes explored : %d\n", nodes);
        printf("Constraint check : %s\n",
               clash ? "FAILED" : "all constraints satisfied");
    } else {
        printf("No valid timetable exists.\n");
    }

    return 0;
}










/* ============================================================
   PROBLEM 62
   College Timetable Generation using CSP
   ------------------------------------------------------------
   A department must schedule five courses: AI (Faculty A, Group
   1), CN (Faculty B, Group 1), DBMS (Faculty A, Group 2), OS
   (Faculty C, Group 2) and ML (Faculty B, Group 3). There are
   four time slots and three classrooms. The same faculty member
   or student group cannot attend two courses simultaneously.
   Implement a CSP with backtracking, MRV and forward checking.
   ============================================================ */
#include <cstdio>
#include <cstring>
using namespace std;

#define NC 5
#define NS 4
#define NR 3

const char *course[NC] = {"AI", "CN", "DBMS", "OS", "ML"};
const char *faculty[NC] = {
    "Faculty A", "Faculty B", "Faculty A", "Faculty C", "Faculty B"
};
const char *group[NC] = {
    "Group 1", "Group 1", "Group 2", "Group 2", "Group 3"
};
const char *roomName[NR] = {"Room 101", "Room 102", "Room 103"};

int assigned[NC];
int slot[NC], room[NC];
int nodes = 0;

int valid(int c, int s, int r)
{
    int i;

    for (i = 0; i < NC; i++) {
        if (!assigned[i] || i == c)
            continue;
        if (slot[i] != s)
            continue;
        if (strcmp(faculty[i], faculty[c]) == 0)
            return 0;
        if (strcmp(group[i], group[c]) == 0)
            return 0;
        if (room[i] == r)
            return 0;
    }
    return 1;
}

int count_values(int c)
{
    int s, r, cnt = 0;

    for (s = 0; s < NS; s++)
        for (r = 0; r < NR; r++)
            if (valid(c, s, r))
                cnt++;
    return cnt;
}

int forward_ok(void)
{
    int c;

    for (c = 0; c < NC; c++)
        if (!assigned[c] && count_values(c) == 0)
            return 0;
    return 1;
}

int solve(void)
{
    int c = -1, best = 1000;
    int i, s, r, v;

    nodes++;

    for (i = 0; i < NC; i++) {
        if (!assigned[i]) {
            v = count_values(i);
            if (v < best) {
                best = v;
                c = i;
            }
        }
    }

    if (c == -1)
        return 1;

    for (s = 0; s < NS; s++)
        for (r = 0; r < NR; r++) {
            if (!valid(c, s, r))
                continue;

            assigned[c] = 1;
            slot[c] = s;
            room[c] = r;

            if (forward_ok() && solve())
                return 1;

            assigned[c] = 0;
        }

    return 0;
}

int main(void)
{
    int i, j, clash = 0;

    for (i = 0; i < NC; i++)
        assigned[i] = 0;

    if (solve()) {
        printf("CSP solution found\n\n");
        printf("Course   Faculty     Group      Slot   Room\n");
        printf("------------------------------------------------\n");

        for (i = 0; i < NC; i++)
            printf("%-8s %-11s %-10s %-6d %s\n",
                   course[i], faculty[i], group[i],
                   slot[i] + 1, roomName[room[i]]);

        for (i = 0; i < NC; i++)
            for (j = i + 1; j < NC; j++)
                if (slot[i] == slot[j] &&
                    (strcmp(faculty[i], faculty[j]) == 0 ||
                     strcmp(group[i], group[j]) == 0 ||
                     room[i] == room[j]))
                    clash = 1;

        printf("\nSearch nodes explored : %d\n", nodes);
        printf("Constraint check : %s\n",
               clash ? "FAILED" : "all constraints satisfied");
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}
