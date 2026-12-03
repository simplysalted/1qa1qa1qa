/* ============================================================
   AI LAB - PRACTICE PROBLEMS 21 TO 30
   File : AI_Lab_21_to_30.c
   Note : Every problem below is a complete, independent C
          program. Copy one problem (its header comment plus the
          code) into a new file and compile it directly.
   ============================================================ */

/* ============================================================
   PROBLEM 21
   Student Project Allocation using CSP Backtracking
   ------------------------------------------------------------
   A university needs to form student project groups based on
   students' skills and project requirements. Each project
   requires specific skills, and a student can participate in
   only one project. Develop a CSP-based project allocation
   system: projects are variables, eligible student groups are
   domains, and backtracking search finds a valid allocation.
   ============================================================ */
#include <cstdio>

#define NSTU 8
#define NPROJ 4
#define GROUP 2
#define MAXG 64

/* skill bits */
#define AI   1
#define ML   2
#define DB   4
#define SQL  8
#define WEB  16
#define UI   32

typedef struct {
    char name[4];
    int skills;
} Student;

typedef struct {
    char title[12];
    int need;
    int cand[MAXG * GROUP];
    int ncand;
} Project;

Student stu[NSTU] = {
    {"S1", AI | ML},
    {"S2", DB | SQL},
    {"S3", WEB | UI},
    {"S4", AI | DB},
    {"S5", ML | WEB},
    {"S6", UI | SQL},
    {"S7", AI | WEB},
    {"S8", DB | ML}
};

Project proj[NPROJ] = {
    {"Chatbot",   AI | ML, {0}, 0},
    {"Database",  DB | SQL, {0}, 0},
    {"Website",   WEB | UI, {0}, 0},
    {"Analytics", ML | DB, {0}, 0}
};

int chosen[NPROJ][GROUP];
int used[NSTU];
long nodes = 0;

void print_skills(int m)
{
    int first = 1;

    if (m & AI)  { printf("AI");  first = 0; }
    if (m & ML)  { printf("%sML",  first ? "" : ","); first = 0; }
    if (m & DB)  { printf("%sDB",  first ? "" : ","); first = 0; }
    if (m & SQL) { printf("%sSQL", first ? "" : ","); first = 0; }
    if (m & WEB) { printf("%sWEB", first ? "" : ","); first = 0; }
    if (m & UI)  { printf("%sUI",  first ? "" : ","); first = 0; }
}

/* A group is a valid domain value if the two students together
   cover every skill the project asks for. */
void build_domains(void)
{
    int p, i, j;

    for (p = 0; p < NPROJ; p++) {
        proj[p].ncand = 0;

        for (i = 0; i < NSTU; i++) {
            for (j = i + 1; j < NSTU; j++) {
                if (((stu[i].skills | stu[j].skills) & proj[p].need)
                    == proj[p].need) {
                    proj[p].cand[proj[p].ncand * GROUP] = i;
                    proj[p].cand[proj[p].ncand * GROUP + 1] = j;
                    proj[p].ncand++;
                }
            }
        }
    }
}

void print_group(int p, int g)
{
    int base = g * GROUP;

    printf("{%s, %s}", stu[proj[p].cand[base]].name,
           stu[proj[p].cand[base + 1]].name);
}

/* Backtracking search over projects. */
int solve(int p)
{
    int g, k, ok, idx;

    if (p == NPROJ)
        return 1;

    for (g = 0; g < proj[p].ncand; g++) {
        ok = 1;
        for (k = 0; k < GROUP; k++)
            if (used[proj[p].cand[g * GROUP + k]])
                ok = 0;

        if (!ok)
            continue;

        nodes++;
        printf("  Assign %-9s -> ", proj[p].title);
        print_group(p, g);
        printf("\n");

        for (k = 0; k < GROUP; k++) {
            idx = proj[p].cand[g * GROUP + k];
            chosen[p][k] = idx;
            used[idx] = 1;
        }

        if (solve(p + 1))
            return 1;

        for (k = 0; k < GROUP; k++)
            used[proj[p].cand[g * GROUP + k]] = 0;

        printf("  Backtrack from %s\n", proj[p].title);
    }

    return 0;
}

int main(void)
{
    int i, p, k, shown;

    build_domains();

    printf("CSP PROJECT ALLOCATION\n");
    printf("------------------------------------------\n");
    printf("Students and skills:\n");
    for (i = 0; i < NSTU; i++) {
        printf("  %s : ", stu[i].name);
        print_skills(stu[i].skills);
        printf("\n");
    }

    printf("\nProject requirements and domains:\n");
    for (p = 0; p < NPROJ; p++) {
        printf("  %-9s needs ", proj[p].title);
        print_skills(proj[p].need);
        printf("  (%d eligible groups)\n", proj[p].ncand);

        shown = proj[p].ncand < 5 ? proj[p].ncand : 5;
        printf("      ");
        for (i = 0; i < shown; i++) {
            print_group(p, i);
            printf(" ");
        }
        if (proj[p].ncand > shown)
            printf("... and %d more", proj[p].ncand - shown);
        printf("\n");
    }

    printf("\nBacktracking search:\n");
    if (solve(0)) {
        printf("\nValid allocation found after %ld assignments:\n", nodes);
        for (p = 0; p < NPROJ; p++) {
            printf("  %-9s -> ", proj[p].title);
            for (k = 0; k < GROUP; k++) {
                printf("%s", stu[chosen[p][k]].name);
                if (k < GROUP - 1)
                    printf(" + ");
            }
            printf("   (skills: ");
            print_skills(stu[chosen[p][0]].skills |
                         stu[chosen[p][1]].skills);
            printf(")\n");
        }
        printf("No student appears in more than one project.\n");
    } else {
        printf("\nNo valid allocation exists.\n");
    }

    return 0;
}










/* ============================================================
   PROBLEM 22
   N-Queens Problem using CSP Backtracking
   ------------------------------------------------------------
   Place N queens on an N x N chessboard so that no two queens
   attack each other. The problem is modelled as a CSP: one
   variable per row, the column of the queen as its value, and
   the constraints are no shared column and no shared diagonal.
   Backtracking search prints the board and counts all solutions.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define N 8
#define SHOW 3

int col[N];
int solutions = 0;
int shown = 0;

/* Check a queen in (row, c) against the queens already placed. */
int safe(int row, int c)
{
    int r;

    for (r = 0; r < row; r++) {
        if (col[r] == c)
            return 0;
        if (abs(col[r] - c) == row - r)
            return 0;
    }
    return 1;
}

void print_board(void)
{
    int r, c;

    printf("      ");
    for (c = 0; c < N; c++)
        printf("%d ", c + 1);
    printf("\n");

    for (r = 0; r < N; r++) {
        printf("   %d  ", r + 1);
        for (c = 0; c < N; c++)
            printf("%c ", col[r] == c ? 'Q' : '.');
        printf("\n");
    }
}

void solve(int row)
{
    int c;

    if (row == N) {
        solutions++;
        if (shown < SHOW) {
            shown++;
            printf("\nSolution %d:\n", solutions);
            print_board();
        }
        return;
    }

    for (c = 0; c < N; c++) {
        if (safe(row, c)) {
            col[row] = c;
            solve(row + 1);
        }
    }
}

int main(void)
{
    int i;

    for (i = 0; i < N; i++)
        col[i] = -1;

    printf("N-QUEENS AS A CSP (N = %d)\n", N);
    printf("------------------------------------------\n");
    printf("Variables  : rows 1..%d\n", N);
    printf("Domain     : columns 1..%d\n", N);
    printf("Constraints: no two queens share a column or a diagonal\n");
    printf("Method     : backtracking search\n");

    solve(0);

    printf("\nTotal solutions found: %d\n", solutions);
    if (shown < solutions)
        printf("(first %d solutions shown above)\n", shown);

    return 0;
}










/* ============================================================
   PROBLEM 23
   Delivery Route Optimization using a Genetic Algorithm
   ------------------------------------------------------------
   A logistics company must deliver packages to 10 customer
   locations from a central warehouse. The vehicle visits every
   customer exactly once and returns to the warehouse, and the
   total travelling distance must be minimized. Each chromosome
   is a permutation of customers. The GA uses random population,
   distance-based fitness, tournament selection, order crossover,
   swap mutation and elitism.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define NC 10
#define NODES 11
#define POP 40
#define GENS 120
#define ELITE 2

int cx[NODES] = {50, 10, 25, 70, 85, 20, 60, 90, 45, 15, 75};
int cy[NODES] = {50, 20, 75, 15, 60, 90, 35, 80, 10, 55, 95};

double dist[NODES][NODES];

typedef struct {
    int tour[NC];
    double cost;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

void build_dist(void)
{
    int i, j;
    double dx, dy;

    for (i = 0; i < NODES; i++) {
        for (j = 0; j < NODES; j++) {
            dx = cx[i] - cx[j];
            dy = cy[i] - cy[j];
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }
}

/* Route: warehouse(0) -> customers in chromosome order -> 0 */
double tour_cost(const int *t)
{
    double s = dist[0][t[0]];
    int i;

    for (i = 0; i < NC - 1; i++)
        s += dist[t[i]][t[i + 1]];
    s += dist[t[NC - 1]][0];

    return s;
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].cost > tmp.cost) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_cost(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].cost;
    return s / POP;
}

/* Tournament selection: best of three random individuals. */
int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].cost < pop[best].cost)
            best = r;
    }
    return best;
}

/* Order crossover (OX) for permutations. */
void order_crossover(const int *a, const int *b, int *child)
{
    int used[NC + 1];
    int c1, c2, t, i, j, val;

    for (i = 0; i <= NC; i++)
        used[i] = 0;
    for (i = 0; i < NC; i++)
        child[i] = -1;

    c1 = rand() % NC;
    c2 = rand() % NC;
    if (c1 > c2) {
        t = c1;
        c1 = c2;
        c2 = t;
    }

    for (i = c1; i <= c2; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    j = (c2 + 1) % NC;
    for (i = 0; i < NC; i++) {
        val = b[(c2 + 1 + i) % NC];
        if (!used[val]) {
            child[j] = val;
            used[val] = 1;
            j = (j + 1) % NC;
        }
    }
}

/* Swap mutation. */
void mutate(int *t)
{
    int i, a, b, tmp;

    for (i = 0; i < NC; i++) {
        if ((rand() % 100) < 15) {
            a = rand() % NC;
            b = rand() % NC;
            tmp = t[a];
            t[a] = t[b];
            t[b] = tmp;
        }
    }
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NC];
    double initial_best, final_best;

    build_dist();
    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NC; j++)
            pop[i].tour[j] = j + 1;

        for (j = NC - 1; j > 0; j--) {
            int k = rand() % (j + 1);
            int t = pop[i].tour[j];
            pop[i].tour[j] = pop[i].tour[k];
            pop[i].tour[k] = t;
        }
        pop[i].cost = tour_cost(pop[i].tour);
    }

    sort_pop();
    initial_best = pop[0].cost;

    printf("GENETIC ALGORITHM - DELIVERY ROUTE (TSP)\n");
    printf("------------------------------------------\n");
    printf("Customers: %d   Population: %d   Generations: %d\n\n",
           NC, POP, GENS);

    printf("  Gen   Best distance   Average distance\n");
    printf("  ---   -------------   ----------------\n");
    printf("  %3d   %13.2f   %16.2f\n", 0, pop[0].cost, avg_cost());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            order_crossover(pop[p1].tour, pop[p2].tour, child);
            mutate(child);

            for (j = 0; j < NC; j++)
                next_pop[i].tour[j] = child[j];
            next_pop[i].cost = tour_cost(next_pop[i].tour);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %13.2f   %16.2f\n",
                   gen, pop[0].cost, avg_cost());
    }

    final_best = pop[0].cost;

    printf("\nBest route : Warehouse");
    for (i = 0; i < NC; i++)
        printf(" -> C%d", pop[0].tour[i]);
    printf(" -> Warehouse\n");
    printf("Total distance : %.2f\n", final_best);
    printf("Initial best   : %.2f\n", initial_best);
    printf("Improvement    : %.2f%%\n",
           (initial_best - final_best) / initial_best * 100.0);

    return 0;
}










/* ============================================================
   PROBLEM 24
   Employee Task Assignment using a Genetic Algorithm
   ------------------------------------------------------------
   An IT company has 8 employees and 8 software development
   tasks. Each employee has a different skill level and each
   task has a specific skill requirement. Assign exactly one task
   to each employee so that overall productivity is maximized.
   A chromosome is a permutation in which gene i is the task
   given to employee i, so every task is assigned exactly once.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NE 8
#define POP 40
#define GENS 100
#define ELITE 2

/* productivity[employee][task] */
int prod[NE][NE] = {
    {62, 71, 45, 88, 53, 67, 79, 58},
    {81, 54, 66, 72, 90, 48, 63, 77},
    {47, 83, 92, 55, 61, 74, 50, 69},
    {73, 60, 58, 79, 44, 85, 68, 51},
    {56, 68, 77, 63, 82, 59, 91, 45},
    {88, 49, 64, 71, 57, 93, 52, 66},
    {65, 76, 51, 84, 69, 62, 74, 89},
    {52, 87, 70, 59, 75, 66, 83, 61}
};

typedef struct {
    int task[NE];
    int score;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

int assignment_score(const int *t)
{
    int s = 0, i;

    for (i = 0; i < NE; i++)
        s += prod[i][t[i]];
    return s;
}

/* Sort in decreasing score order (best first). */
void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].score < tmp.score) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_score(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].score;
    return s / POP;
}

/* Tournament selection: best of three (higher score wins). */
int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].score > pop[best].score)
            best = r;
    }
    return best;
}

/* Order crossover keeps the chromosome a valid permutation. */
void order_crossover(const int *a, const int *b, int *child)
{
    int used[NE];
    int c1, c2, t, i, j, val;

    for (i = 0; i < NE; i++) {
        used[i] = 0;
        child[i] = -1;
    }

    c1 = rand() % NE;
    c2 = rand() % NE;
    if (c1 > c2) {
        t = c1;
        c1 = c2;
        c2 = t;
    }

    for (i = c1; i <= c2; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    j = (c2 + 1) % NE;
    for (i = 0; i < NE; i++) {
        val = b[(c2 + 1 + i) % NE];
        if (!used[val]) {
            child[j] = val;
            used[val] = 1;
            j = (j + 1) % NE;
        }
    }
}

void mutate(int *t)
{
    int i, a, b, tmp;

    for (i = 0; i < NE; i++) {
        if ((rand() % 100) < 15) {
            a = rand() % NE;
            b = rand() % NE;
            tmp = t[a];
            t[a] = t[b];
            t[b] = tmp;
        }
    }
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NE];
    int initial_best, final_best;

    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NE; j++)
            pop[i].task[j] = j;

        for (j = NE - 1; j > 0; j--) {
            int k = rand() % (j + 1);
            int t = pop[i].task[j];
            pop[i].task[j] = pop[i].task[k];
            pop[i].task[k] = t;
        }
        pop[i].score = assignment_score(pop[i].task);
    }

    sort_pop();
    initial_best = pop[0].score;

    printf("GENETIC ALGORITHM - EMPLOYEE TASK ASSIGNMENT\n");
    printf("------------------------------------------\n");
    printf("Employees: %d   Tasks: %d   Population: %d\n\n",
           NE, NE, POP);

    printf("  Gen   Best score   Average score\n");
    printf("  ---   ----------   -------------\n");
    printf("  %3d   %10d   %13.2f\n", 0, pop[0].score, avg_score());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            order_crossover(pop[p1].task, pop[p2].task, child);
            mutate(child);

            for (j = 0; j < NE; j++)
                next_pop[i].task[j] = child[j];
            next_pop[i].score = assignment_score(next_pop[i].task);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %10d   %13.2f\n",
                   gen, pop[0].score, avg_score());
    }

    final_best = pop[0].score;

    printf("\nOptimal employee-task allocation:\n");
    printf("  Employee   Task   Productivity\n");
    for (i = 0; i < NE; i++)
        printf("  E%-8d T%-4d %10d\n",
               i + 1, pop[0].task[i] + 1, prod[i][pop[0].task[i]]);

    printf("\nTotal productivity : %d\n", final_best);
    printf("Initial best       : %d\n", initial_best);
    printf("Improvement        : %.2f%%\n",
           (final_best - initial_best) * 100.0 / initial_best);

    return 0;
}










/* ============================================================
   PROBLEM 25
   Examination Timetable Optimization using a Genetic Algorithm
   ------------------------------------------------------------
   A university schedules 10 subjects across 5 days with 3 time
   slots per day. Some subjects share students and cannot be held
   at the same time. A chromosome stores the slot of every
   subject. The fitness function heavily penalizes conflicts and
   lightly penalizes crowded slots. Tournament selection,
   uniform crossover, mutation and elitism drive the search.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define NS 10
#define DAYS 5
#define SLOTS 3
#define TOT (DAYS * SLOTS)
#define POP 50
#define GENS 120
#define ELITE 2

const char *subject[NS] = {
    "AI", "CN", "DBMS", "OS", "ML",
    "SE", "DSA", "COA", "Math", "Ethics"
};

/* Pairs of subjects that share students. */
int cpairs[][2] = {
    {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 5}, {4, 6},
    {5, 7}, {6, 8}, {7, 9}, {8, 9}, {0, 5}, {1, 6},
    {2, 7}, {3, 8}, {4, 9}, {0, 9}, {2, 5}, {1, 7}
};
#define NPAIR ((int)(sizeof(cpairs) / sizeof(cpairs[0])))

int conflict[NS][NS];

typedef struct {
    int slot[NS];
    int fitness;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

void build_conflicts(void)
{
    int i;

    for (i = 0; i < NS; i++) {
        int j;
        for (j = 0; j < NS; j++)
            conflict[i][j] = 0;
    }

    for (i = 0; i < NPAIR; i++) {
        conflict[cpairs[i][0]][cpairs[i][1]] = 1;
        conflict[cpairs[i][1]][cpairs[i][0]] = 1;
    }
}

/* Fitness: 500 minus conflict, crowding and empty-day penalties. */
int fitness_of(const int *s)
{
    int cnt[TOT];
    int daycnt[DAYS];
    int i, j, conf = 0, crowd = 0, empty = 0, penalty;

    for (i = 0; i < TOT; i++)
        cnt[i] = 0;
    for (i = 0; i < DAYS; i++)
        daycnt[i] = 0;

    for (i = 0; i < NS; i++) {
        cnt[s[i]]++;
        daycnt[s[i] / SLOTS]++;
    }

    for (i = 0; i < NS; i++)
        for (j = i + 1; j < NS; j++)
            if (conflict[i][j] && s[i] == s[j])
                conf++;

    for (i = 0; i < TOT; i++)
        if (cnt[i] > 1)
            crowd += (cnt[i] - 1) * (cnt[i] - 1);

    for (i = 0; i < DAYS; i++)
        if (daycnt[i] == 0)
            empty++;

    penalty = conf * 100 + crowd * 2 + empty * 10;
    return 500 - penalty;
}

int count_conflicts(const int *s)
{
    int i, j, conf = 0;

    for (i = 0; i < NS; i++)
        for (j = i + 1; j < NS; j++)
            if (conflict[i][j] && s[i] == s[j])
                conf++;
    return conf;
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].fitness < tmp.fitness) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_fitness(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].fitness;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].fitness > pop[best].fitness)
            best = r;
    }
    return best;
}

/* Uniform crossover: each slot comes from one parent. */
void crossover(const int *a, const int *b, int *child)
{
    int i;

    for (i = 0; i < NS; i++)
        child[i] = (rand() % 2) ? a[i] : b[i];
}

void mutate(int *s)
{
    int i;

    for (i = 0; i < NS; i++)
        if ((rand() % 100) < 8)
            s[i] = rand() % TOT;
}

void print_timetable(const int *s)
{
    int d, t, i, slot;
    char cell[12];

    printf("  %-6s %-12s %-12s %-12s\n",
           "Day", "Slot 1", "Slot 2", "Slot 3");
    printf("  ------ ------------ ------------ ------------\n");

    for (d = 0; d < DAYS; d++) {
        printf("  Day %d  ", d + 1);
        for (t = 0; t < SLOTS; t++) {
            slot = d * SLOTS + t;
            strcpy(cell, "--");
            for (i = 0; i < NS; i++) {
                if (s[i] == slot) {
                    strcpy(cell, subject[i]);
                    break;
                }
            }
            printf("%-12s ", cell);
        }
        printf("\n");
    }
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NS];
    int initial_best, final_best, conf;

    build_conflicts();
    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NS; j++)
            pop[i].slot[j] = rand() % TOT;
        pop[i].fitness = fitness_of(pop[i].slot);
    }

    sort_pop();
    initial_best = pop[0].fitness;

    printf("GENETIC ALGORITHM - EXAMINATION TIMETABLE\n");
    printf("------------------------------------------\n");
    printf("Subjects: %d   Days: %d   Slots per day: %d\n",
           NS, DAYS, SLOTS);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    printf("  Gen   Best fitness   Average fitness\n");
    printf("  ---   ------------   ---------------\n");
    printf("  %3d   %12d   %15.2f\n", 0, pop[0].fitness, avg_fitness());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            crossover(pop[p1].slot, pop[p2].slot, child);
            mutate(child);

            for (j = 0; j < NS; j++)
                next_pop[i].slot[j] = child[j];
            next_pop[i].fitness = fitness_of(next_pop[i].slot);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %12d   %15.2f\n",
                   gen, pop[0].fitness, avg_fitness());
    }

    final_best = pop[0].fitness;
    conf = count_conflicts(pop[0].slot);

    printf("\nOptimized timetable:\n");
    print_timetable(pop[0].slot);

    printf("\nFitness score      : %d\n", final_best);
    printf("Conflicts remaining: %d\n", conf);
    printf("Initial best       : %d\n", initial_best);
    if (conf == 0)
        printf("Status: conflict-free timetable found.\n");
    else
        printf("Status: minimum-conflict timetable found.\n");

    return 0;
}










/* ============================================================
   PROBLEM 26
   Electric Vehicle Delivery Routing using a Genetic Algorithm
   ------------------------------------------------------------
   A delivery company operates 10 electric vehicles for 30
   customers. Each vehicle has limited battery capacity and each
   customer needs a different amount of energy. A chromosome is a
   permutation of customers; it is split into routes whenever the
   load limit is reached. Fitness is the total energy consumed,
   including a penalty when a route exceeds the battery limit.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define NCUST 30
#define NVEH 10
#define POP 40
#define GENS 120
#define ELITE 2
#define CAP 12.0
#define BATT 100.0
#define RATE 0.2
#define TRIP 5.0

int cx[NCUST + 1], cy[NCUST + 1];
int demand[NCUST + 1];
double dist[NCUST + 1][NCUST + 1];

typedef struct {
    int perm[NCUST];
    double energy;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

int last_vehicles = 0;

void build_data(void)
{
    int i, j;
    double dx, dy;

    cx[0] = 50;
    cy[0] = 50;

    for (i = 1; i <= NCUST; i++) {
        cx[i] = (i * 37 + 13) % 100;
        cy[i] = (i * 53 + 29) % 100;
        demand[i] = 1 + (i * 7) % 3;
    }

    for (i = 0; i <= NCUST; i++) {
        for (j = 0; j <= NCUST; j++) {
            dx = cx[i] - cx[j];
            dy = cy[i] - cy[j];
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }
}

/* Split the permutation into vehicle routes and total the energy. */
double evaluate(const int *perm, int show)
{
    int route[NVEH][NCUST];
    int rsize[NVEH];
    double ren[NVEH], rload[NVEH];
    int v, i, k, c, cur;
    double load, route_d, energy, trip;

    for (v = 0; v < NVEH; v++) {
        rsize[v] = 0;
        ren[v] = 0.0;
        rload[v] = 0.0;
    }

    v = 0;
    cur = 0;
    load = 0.0;
    route_d = 0.0;
    energy = 0.0;

    for (i = 0; i < NCUST; i++) {
        c = perm[i];

        if (load + demand[c] > CAP && rsize[v] > 0) {
            trip = (route_d + dist[cur][0]) * RATE + TRIP;
            ren[v] = trip;
            rload[v] = load;
            if (trip > BATT)
                energy += (trip - BATT) * 10.0;
            energy += trip;

            v++;
            if (v >= NVEH) {
                if (show)
                    printf("  Infeasible: more than %d vehicles needed.\n",
                           NVEH);
                return 1e9;
            }

            load = 0.0;
            cur = 0;
            route_d = 0.0;
        }

        route[v][rsize[v]] = c;
        rsize[v]++;
        route_d += dist[cur][c];
        cur = c;
        load += demand[c];
    }

    trip = (route_d + dist[cur][0]) * RATE + TRIP;
    ren[v] = trip;
    rload[v] = load;
    if (trip > BATT)
        energy += (trip - BATT) * 10.0;
    energy += trip;

    if (show) {
        for (i = 0; i <= v; i++) {
            printf("  Vehicle %2d: Depot", i + 1);
            for (k = 0; k < rsize[i]; k++)
                printf(" -> C%d", route[i][k]);
            printf(" -> Depot   load %4.1f/%4.1f   energy %6.2f\n",
                   rload[i], CAP, ren[i]);
        }
    }

    last_vehicles = v + 1;
    return energy;
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].energy > tmp.energy) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_energy(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].energy;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].energy < pop[best].energy)
            best = r;
    }
    return best;
}

void order_crossover(const int *a, const int *b, int *child)
{
    int used[NCUST + 1];
    int c1, c2, t, i, j, val;

    for (i = 0; i <= NCUST; i++)
        used[i] = 0;
    for (i = 0; i < NCUST; i++)
        child[i] = -1;

    c1 = rand() % NCUST;
    c2 = rand() % NCUST;
    if (c1 > c2) {
        t = c1;
        c1 = c2;
        c2 = t;
    }

    for (i = c1; i <= c2; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    j = (c2 + 1) % NCUST;
    for (i = 0; i < NCUST; i++) {
        val = b[(c2 + 1 + i) % NCUST];
        if (!used[val]) {
            child[j] = val;
            used[val] = 1;
            j = (j + 1) % NCUST;
        }
    }
}

void mutate(int *t)
{
    int i, a, b, tmp;

    for (i = 0; i < NCUST; i++) {
        if ((rand() % 100) < 12) {
            a = rand() % NCUST;
            b = rand() % NCUST;
            tmp = t[a];
            t[a] = t[b];
            t[b] = tmp;
        }
    }
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NCUST];
    int total_demand = 0;
    double initial_best, final_best;

    build_data();
    srand(1);

    for (i = 1; i <= NCUST; i++)
        total_demand += demand[i];

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NCUST; j++)
            pop[i].perm[j] = j + 1;

        for (j = NCUST - 1; j > 0; j--) {
            int k = rand() % (j + 1);
            int t = pop[i].perm[j];
            pop[i].perm[j] = pop[i].perm[k];
            pop[i].perm[k] = t;
        }
        pop[i].energy = evaluate(pop[i].perm, 0);
    }

    sort_pop();
    initial_best = pop[0].energy;

    printf("GENETIC ALGORITHM - ELECTRIC VEHICLE DELIVERY\n");
    printf("------------------------------------------\n");
    printf("Customers: %d   Vehicles: %d\n", NCUST, NVEH);
    printf("Total demand: %d   Vehicle capacity: %.0f\n",
           total_demand, CAP);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    printf("  Gen   Best energy   Average energy\n");
    printf("  ---   -----------   --------------\n");
    printf("  %3d   %11.2f   %14.2f\n", 0, pop[0].energy, avg_energy());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            order_crossover(pop[p1].perm, pop[p2].perm, child);
            mutate(child);

            for (j = 0; j < NCUST; j++)
                next_pop[i].perm[j] = child[j];
            next_pop[i].energy = evaluate(next_pop[i].perm, 0);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %11.2f   %14.2f\n",
                   gen, pop[0].energy, avg_energy());
    }

    final_best = pop[0].energy;

    printf("\nOptimized delivery routes:\n");
    evaluate(pop[0].perm, 1);

    printf("\nVehicles used            : %d of %d\n",
           last_vehicles, NVEH);
    printf("Total energy consumption : %.2f\n", final_best);
    printf("Initial best energy      : %.2f\n", initial_best);
    printf("Energy saved             : %.2f%%\n",
           (initial_best - final_best) / initial_best * 100.0);

    return 0;
}










/* ============================================================
   PROBLEM 27
   Production Scheduling (Job Shop) using a Genetic Algorithm
   ------------------------------------------------------------
   A manufacturing company produces five products on three
   machines. Every product needs a fixed sequence of operations,
   and a machine can process only one operation at a time. A
   chromosome is an operation-based sequence of job numbers, each
   appearing six times. Decoding it gives a valid schedule; the
   GA minimizes the makespan (total production time).
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NJ 5
#define NM 3
#define NOPS 6
#define GENES (NJ * NOPS)
#define POP 40
#define GENS 120
#define ELITE 2

/* machine used by operation op of job j */
int opm[NJ][NOPS] = {
    {0, 1, 2, 0, 1, 2},
    {1, 0, 2, 1, 0, 2},
    {2, 1, 0, 2, 1, 0},
    {0, 2, 1, 0, 2, 1},
    {1, 2, 0, 1, 2, 0}
};

/* processing time of operation op of job j */
int opt[NJ][NOPS] = {
    {5, 2, 1, 3, 1, 2},
    {2, 6, 1, 2, 1, 1},
    {4, 1, 1, 4, 1, 1},
    {6, 1, 2, 1, 1, 1},
    {1, 5, 1, 1, 1, 1}
};

typedef struct {
    int gene[GENES];
    int ms;
} Indiv;

typedef struct {
    int job, op, start, end;
} OpRec;

Indiv pop[POP];
Indiv next_pop[POP];

int makespan(const int *g, int show)
{
    int next[NJ];
    int mfree[NM];
    int jend[NJ];
    OpRec rec[GENES];
    int i, j, op, m, start, end, ms = 0, n = 0;

    for (i = 0; i < NJ; i++) {
        next[i] = 0;
        jend[i] = 0;
    }
    for (m = 0; m < NM; m++)
        mfree[m] = 0;

    for (i = 0; i < GENES; i++) {
        j = g[i];
        op = next[j]++;
        m = opm[j][op];
        start = mfree[m] > jend[j] ? mfree[m] : jend[j];
        end = start + opt[j][op];

        mfree[m] = end;
        jend[j] = end;

        rec[n].job = j;
        rec[n].op = op;
        rec[n].start = start;
        rec[n].end = end;
        n++;
    }

    for (m = 0; m < NM; m++)
        if (mfree[m] > ms)
            ms = mfree[m];

    if (show) {
        printf("  Machine schedules (product-op [start-end]):\n");
        for (m = 0; m < NM; m++) {
            printf("  Machine %d:\n", m + 1);
            for (i = 0; i < n; i++) {
                if (opm[rec[i].job][rec[i].op] == m)
                    printf("    P%d-O%d [%2d-%2d]\n", rec[i].job + 1,
                           rec[i].op + 1, rec[i].start, rec[i].end);
            }
        }
    }

    return ms;
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].ms > tmp.ms) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_ms(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].ms;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].ms < pop[best].ms)
            best = r;
    }
    return best;
}

/* Job-based order crossover: prefix from a, rest from b while
   keeping three copies of every job. */
void job_crossover(const int *a, const int *b, int *child)
{
    int used[NJ];
    int cut, i, k;

    for (i = 0; i < NJ; i++)
        used[i] = 0;

    cut = 1 + rand() % (GENES - 1);

    for (i = 0; i < cut; i++) {
        child[i] = a[i];
        used[a[i]]++;
    }

    k = cut;
    for (i = 0; i < GENES && k < GENES; i++) {
        if (used[b[i]] < NOPS) {
            child[k++] = b[i];
            used[b[i]]++;
        }
    }
}

void mutate(int *g)
{
    int i, a, b, tmp;

    for (i = 0; i < GENES; i++) {
        if ((rand() % 100) < 10) {
            a = rand() % GENES;
            b = rand() % GENES;
            tmp = g[a];
            g[a] = g[b];
            g[b] = tmp;
        }
    }
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[GENES];
    int initial_best, final_best;

    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < GENES; j++)
            pop[i].gene[j] = j / NOPS;

        for (j = GENES - 1; j > 0; j--) {
            int k = rand() % (j + 1);
            int t = pop[i].gene[j];
            pop[i].gene[j] = pop[i].gene[k];
            pop[i].gene[k] = t;
        }
        pop[i].ms = makespan(pop[i].gene, 0);
    }

    sort_pop();
    initial_best = pop[0].ms;

    printf("GENETIC ALGORITHM - PRODUCTION SCHEDULING\n");
    printf("------------------------------------------\n");
    printf("Products: %d   Machines: %d   Operations per product: %d\n",
           NJ, NM, NOPS);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    printf("  Gen   Best makespan   Average makespan\n");
    printf("  ---   -------------   ----------------\n");
    printf("  %3d   %13d   %16.2f\n", 0, pop[0].ms, avg_ms());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            job_crossover(pop[p1].gene, pop[p2].gene, child);
            mutate(child);

            for (j = 0; j < GENES; j++)
                next_pop[i].gene[j] = child[j];
            next_pop[i].ms = makespan(next_pop[i].gene, 0);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %13d   %16.2f\n",
                   gen, pop[0].ms, avg_ms());
    }

    final_best = pop[0].ms;

    printf("\nOptimized production schedule:\n");
    makespan(pop[0].gene, 1);

    printf("\nMinimum makespan : %d time units\n", final_best);
    printf("Initial best     : %d time units\n", initial_best);
    printf("Improvement      : %.2f%%\n",
           (initial_best - final_best) * 100.0 / initial_best);

    return 0;
}










/* ============================================================
   PROBLEM 28
   Cloud Task Allocation using a Genetic Algorithm
   ------------------------------------------------------------
   A cloud provider has 10 virtual machines and 20 tasks, each
   with its own CPU and memory requirement. Tasks must be placed
   so that resource wastage and load imbalance are minimized and
   no VM is overloaded. A chromosome gives the VM of every task.
   Fitness rewards high, evenly spread utilization and punishes
   overloads.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NVM 10
#define NTASK 20
#define POP 40
#define GENS 100
#define ELITE 2
#define VCPU 60
#define VMEM 60

int tcpu[NTASK];
int tmem[NTASK];

typedef struct {
    int vm[NTASK];
    double fitness;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

void build_tasks(void)
{
    int i;

    for (i = 0; i < NTASK; i++) {
        tcpu[i] = 5 + (i * 7) % 16;
        tmem[i] = 4 + (i * 11) % 13;
    }
}

/* Fill usedc/usedm for a chromosome and return its fitness. */
double evaluate(const int *vm, int *usedc, int *usedm)
{
    double util[NVM];
    double penalty = 0.0, mean = 0.0;
    int i, v;

    for (v = 0; v < NVM; v++) {
        usedc[v] = 0;
        usedm[v] = 0;
    }

    for (i = 0; i < NTASK; i++) {
        usedc[vm[i]] += tcpu[i];
        usedm[vm[i]] += tmem[i];
    }

    for (v = 0; v < NVM; v++) {
        if (usedc[v] > VCPU)
            penalty += (usedc[v] - VCPU) * 5.0;
        if (usedm[v] > VMEM)
            penalty += (usedm[v] - VMEM) * 5.0;

        util[v] = 0.5 * usedc[v] / VCPU + 0.5 * usedm[v] / VMEM;
        mean += util[v];
    }
    mean /= NVM;

    for (v = 0; v < NVM; v++) {
        penalty += (util[v] - mean) * (util[v] - mean) * 10.0;
        penalty += (1.0 - util[v]) * (1.0 - util[v]);
    }

    return 1000.0 - penalty * 10.0;
}

void report(const char *label, const int *vm)
{
    int usedc[NVM], usedm[NVM];
    double cpu_u = 0.0, mem_u = 0.0, fit;
    int i, v, over = 0;

    fit = evaluate(vm, usedc, usedm);

    for (v = 0; v < NVM; v++) {
        cpu_u += usedc[v] / (double)VCPU;
        mem_u += usedm[v] / (double)VMEM;
        if (usedc[v] > VCPU || usedm[v] > VMEM)
            over++;
    }
    cpu_u = cpu_u * 100.0 / NVM;
    mem_u = mem_u * 100.0 / NVM;

    printf("%s\n", label);
    printf("  Fitness               : %.2f\n", fit);
    printf("  Average CPU utilization: %.2f%%\n", cpu_u);
    printf("  Average memory util.   : %.2f%%\n", mem_u);
    printf("  Overloaded VMs         : %d\n", over);

    for (v = 0; v < NVM; v++) {
        printf("    VM%-2d  CPU %2d/%d   MEM %2d/%d   tasks:",
               v + 1, usedc[v], VCPU, usedm[v], VMEM);
        for (i = 0; i < NTASK; i++)
            if (vm[i] == v)
                printf(" T%d", i + 1);
        printf("\n");
    }
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].fitness < tmp.fitness) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_fitness(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].fitness;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].fitness > pop[best].fitness)
            best = r;
    }
    return best;
}

void crossover(const int *a, const int *b, int *child)
{
    int i;

    for (i = 0; i < NTASK; i++)
        child[i] = (rand() % 2) ? a[i] : b[i];
}

void mutate(int *vm)
{
    int i;

    for (i = 0; i < NTASK; i++)
        if ((rand() % 100) < 10)
            vm[i] = rand() % NVM;
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NTASK];
    int usedc[NVM], usedm[NVM];
    int initial_vm[NTASK];
    double initial_best, final_best;

    build_tasks();
    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NTASK; j++)
            pop[i].vm[j] = rand() % NVM;
        pop[i].fitness = evaluate(pop[i].vm, usedc, usedm);
    }

    sort_pop();
    initial_best = pop[0].fitness;
    for (j = 0; j < NTASK; j++)
        initial_vm[j] = pop[0].vm[j];

    printf("GENETIC ALGORITHM - CLOUD TASK ALLOCATION\n");
    printf("------------------------------------------\n");
    printf("Virtual machines: %d   Tasks: %d\n", NVM, NTASK);
    printf("VM capacity: %d CPU, %d memory\n", VCPU, VMEM);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    printf("  Gen   Best fitness   Average fitness\n");
    printf("  ---   ------------   ---------------\n");
    printf("  %3d   %12.2f   %15.2f\n", 0, pop[0].fitness, avg_fitness());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            crossover(pop[p1].vm, pop[p2].vm, child);
            mutate(child);

            for (j = 0; j < NTASK; j++)
                next_pop[i].vm[j] = child[j];
            next_pop[i].fitness = evaluate(next_pop[i].vm, usedc, usedm);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %12.2f   %15.2f\n",
                   gen, pop[0].fitness, avg_fitness());
    }

    final_best = pop[0].fitness;

    printf("\n--- Before optimization (best random allocation) ---\n");
    report("Initial allocation", initial_vm);

    printf("\n--- After optimization ---\n");
    report("Optimized allocation", pop[0].vm);

    printf("\nFitness improvement : %.2f -> %.2f\n",
           initial_best, final_best);

    return 0;
}










/* ============================================================
   PROBLEM 29
   Traffic Signal Timing Optimization using a Genetic Algorithm
   ------------------------------------------------------------
   A city has four interconnected traffic signals. Each signal
   serves a direction with a different traffic volume. The green
   duration of every signal must stay between 15 and 75 seconds.
   A chromosome stores the four green times. Fitness is the
   volume-weighted average vehicle waiting time from Webster's
   delay formula, which the GA minimizes.
   ============================================================ */
#include <cstdio>
#include <cstdlib>

#define NSIG 4
#define POP 40
#define GENS 100
#define ELITE 2
#define GMIN 15
#define GMAX 75

/* arrival rates in vehicles per minute */
double q[NSIG] = {10.0, 7.0, 12.0, 5.0};
double sat = 60.0;      /* saturation flow, vehicles per minute */
int lost = 3;           /* lost time per signal, seconds */

typedef struct {
    int g[NSIG];
    double wait;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

/* Webster uniform delay, averaged over the four approaches. */
double avg_wait(const int *g)
{
    double cycle = 0.0, total = 0.0, wsum = 0.0;
    double x, ratio, d;
    int i;

    for (i = 0; i < NSIG; i++)
        cycle += g[i] + lost;

    for (i = 0; i < NSIG; i++) {
        x = q[i] * cycle / (sat * g[i]);
        if (x > 0.95)
            x = 0.95;
        if (x < 0.0)
            x = 0.0;

        ratio = 1.0 - (double)g[i] / cycle;
        d = 0.5 * cycle * ratio * ratio / (1.0 - x);

        total += q[i] * d;
        wsum += q[i];
    }

    return total / wsum;
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].wait > tmp.wait) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_of_pop(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].wait;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].wait < pop[best].wait)
            best = r;
    }
    return best;
}

void crossover(const int *a, const int *b, int *child)
{
    int i;

    for (i = 0; i < NSIG; i++)
        child[i] = (rand() % 2) ? a[i] : b[i];
}

void mutate(int *g)
{
    int i, delta;

    for (i = 0; i < NSIG; i++) {
        if ((rand() % 100) < 20) {
            delta = rand() % 11 - 5;
            g[i] += delta;
            if (g[i] < GMIN)
                g[i] = GMIN;
            if (g[i] > GMAX)
                g[i] = GMAX;
        }
    }
}

void print_timings(const char *label, const int *g)
{
    int i;

    printf("%s\n", label);
    printf("  Signal :");
    for (i = 0; i < NSIG; i++)
        printf("   S%d", i + 1);
    printf("\n  Green  :");
    for (i = 0; i < NSIG; i++)
        printf("  %2ds", g[i]);
    printf("\n  Cycle  : %d s\n", g[0] + g[1] + g[2] + g[3] + 4 * lost);
    printf("  Avg wait: %.2f s\n", avg_wait(g));
}

int main(void)
{
    int gen, i, j, p1, p2;
    int child[NSIG];
    int equal[NSIG] = {30, 30, 30, 30};
    double initial_best, final_best;

    srand(1);

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NSIG; j++)
            pop[i].g[j] = GMIN + rand() % (GMAX - GMIN + 1);
        pop[i].wait = avg_wait(pop[i].g);
    }

    sort_pop();
    initial_best = pop[0].wait;

    printf("GENETIC ALGORITHM - TRAFFIC SIGNAL TIMING\n");
    printf("------------------------------------------\n");
    printf("Signals: %d   Green range: %d-%d s\n", NSIG, GMIN, GMAX);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    print_timings("Initial equal timing:", equal);
    printf("\n");

    printf("  Gen   Best avg wait   Average wait\n");
    printf("  ---   -------------   ------------\n");
    printf("  %3d   %13.2f   %12.2f\n", 0, pop[0].wait, avg_of_pop());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            crossover(pop[p1].g, pop[p2].g, child);
            mutate(child);

            for (j = 0; j < NSIG; j++)
                next_pop[i].g[j] = child[j];
            next_pop[i].wait = avg_wait(next_pop[i].g);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %13.2f   %12.2f\n",
                   gen, pop[0].wait, avg_of_pop());
    }

    final_best = pop[0].wait;

    printf("\n");
    print_timings("Optimized timing:", pop[0].g);

    printf("\nWaiting time reduction : %.2f s (%.2f%%)\n",
           avg_wait(equal) - final_best,
           (avg_wait(equal) - final_best) / avg_wait(equal) * 100.0);
    printf("Initial best from random population : %.2f s\n", initial_best);

    return 0;
}










/* ============================================================
   PROBLEM 30
   Economic Load Dispatch using a Genetic Algorithm
   ------------------------------------------------------------
   A power company runs five generators with different capacities
   and quadratic cost curves. The total output must equal a demand
   of 600 MW while staying inside every generator's limits. A
   chromosome stores the five outputs; a repair step restores the
   demand balance. The GA minimizes the total generation cost.
   ============================================================ */
#include <cstdio>
#include <cstdlib>
#include <cmath>
using namespace std;

#define NG 5
#define POP 40
#define GENS 100
#define ELITE 2
#define DEMAND 600.0

double pmin[NG] = {50.0, 40.0, 60.0, 30.0, 45.0};
double pmax[NG] = {250.0, 180.0, 220.0, 140.0, 200.0};
double ca[NG] = {120.0, 90.0, 150.0, 70.0, 110.0};
double cb[NG] = {8.5, 9.2, 7.8, 10.1, 8.9};
double cc[NG] = {0.0045, 0.0060, 0.0038, 0.0082, 0.0051};

typedef struct {
    double p[NG];
    double cost;
} Indiv;

Indiv pop[POP];
Indiv next_pop[POP];

void clamp_all(double *p)
{
    int i;

    for (i = 0; i < NG; i++) {
        if (p[i] < pmin[i])
            p[i] = pmin[i];
        if (p[i] > pmax[i])
            p[i] = pmax[i];
    }
}

/* Push the outputs towards the demand while respecting limits. */
void repair(double *p)
{
    int i, iter;
    double sum, diff, room;

    clamp_all(p);

    for (iter = 0; iter < 60; iter++) {
        sum = 0.0;
        for (i = 0; i < NG; i++)
            sum += p[i];

        diff = DEMAND - sum;
        if (fabs(diff) < 0.01)
            break;

        room = 0.0;
        for (i = 0; i < NG; i++) {
            if (diff > 0)
                room += pmax[i] - p[i];
            else
                room += p[i] - pmin[i];
        }

        if (room < 1e-9)
            break;

        for (i = 0; i < NG; i++) {
            if (diff > 0)
                p[i] += diff * (pmax[i] - p[i]) / room;
            else
                p[i] += diff * (p[i] - pmin[i]) / room;
        }

        clamp_all(p);
    }
}

double total_cost(const double *p)
{
    double c = 0.0;
    int i;

    for (i = 0; i < NG; i++)
        c += ca[i] + cb[i] * p[i] + cc[i] * p[i] * p[i];
    return c;
}

double evaluate(const double *p)
{
    double sum = 0.0;
    int i;

    for (i = 0; i < NG; i++)
        sum += p[i];

    return total_cost(p) + 10000.0 * fabs(sum - DEMAND);
}

void sort_pop(void)
{
    int i, j;
    Indiv tmp;

    for (i = 1; i < POP; i++) {
        tmp = pop[i];
        j = i - 1;
        while (j >= 0 && pop[j].cost > tmp.cost) {
            pop[j + 1] = pop[j];
            j--;
        }
        pop[j + 1] = tmp;
    }
}

double avg_cost(void)
{
    double s = 0.0;
    int i;

    for (i = 0; i < POP; i++)
        s += pop[i].cost;
    return s / POP;
}

int tournament(void)
{
    int best = rand() % POP;
    int i, r;

    for (i = 0; i < 2; i++) {
        r = rand() % POP;
        if (pop[r].cost < pop[best].cost)
            best = r;
    }
    return best;
}

/* Blend crossover for real-valued genes. */
void crossover(const double *a, const double *b, double *child)
{
    int i;
    double alpha;

    for (i = 0; i < NG; i++) {
        alpha = (rand() % 1000) / 1000.0;
        child[i] = alpha * a[i] + (1.0 - alpha) * b[i];
    }
}

void mutate(double *p)
{
    int i;

    for (i = 0; i < NG; i++) {
        if ((rand() % 100) < 30)
            p[i] += (rand() % 4001 - 2000) / 100.0;
    }
    clamp_all(p);
}

void print_plan(const char *label, const double *p)
{
    int i;
    double sum = 0.0;

    printf("%s\n", label);
    printf("  Generator   Output (MW)   Cost\n");
    for (i = 0; i < NG; i++) {
        double c = ca[i] + cb[i] * p[i] + cc[i] * p[i] * p[i];
        printf("  G%-10d %11.2f   %8.2f\n", i + 1, p[i], c);
        sum += p[i];
    }
    printf("  Total       %11.2f   %8.2f\n", sum, total_cost(p));
}

int main(void)
{
    int gen, i, j, p1, p2;
    double child[NG];
    double equal[NG];
    double initial_best, final_best;

    srand(1);

    for (i = 0; i < NG; i++)
        equal[i] = DEMAND / NG;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < NG; j++)
            pop[i].p[j] = pmin[j] +
                          (rand() % 1000) / 1000.0 * (pmax[j] - pmin[j]);
        repair(pop[i].p);
        pop[i].cost = evaluate(pop[i].p);
    }

    sort_pop();
    initial_best = pop[0].cost;

    printf("GENETIC ALGORITHM - ECONOMIC LOAD DISPATCH\n");
    printf("------------------------------------------\n");
    printf("Generators: %d   Demand: %.0f MW\n", NG, DEMAND);
    printf("Population: %d   Generations: %d\n\n", POP, GENS);

    printf("  Gen   Best cost    Average cost\n");
    printf("  ---   ----------   ------------\n");
    printf("  %3d   %10.2f   %12.2f\n", 0, pop[0].cost, avg_cost());

    for (gen = 1; gen <= GENS; gen++) {
        sort_pop();

        for (i = 0; i < ELITE; i++)
            next_pop[i] = pop[i];

        for (i = ELITE; i < POP; i++) {
            p1 = tournament();
            p2 = tournament();

            crossover(pop[p1].p, pop[p2].p, child);
            mutate(child);
            repair(child);

            for (j = 0; j < NG; j++)
                next_pop[i].p[j] = child[j];
            next_pop[i].cost = evaluate(next_pop[i].p);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        sort_pop();

        if (gen % 10 == 0)
            printf("  %3d   %10.2f   %12.2f\n",
                   gen, pop[0].cost, avg_cost());
    }

    final_best = pop[0].cost;

    printf("\n");
    print_plan("Equal-split starting plan:", equal);
    printf("\n");
    print_plan("Optimized generation schedule:", pop[0].p);

    printf("\nMinimum generation cost : %.2f\n", final_best);
    printf("Cost with equal split   : %.2f\n", total_cost(equal));
    printf("Cost saving             : %.2f%%\n",
           (total_cost(equal) - final_best) / total_cost(equal) * 100.0);
    printf("Initial best cost       : %.2f\n", initial_best);

    return 0;
}
