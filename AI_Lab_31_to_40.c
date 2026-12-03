/* ============================================================
   PROBLEM 31
   Network Routing Optimization using a Genetic Algorithm
   ------------------------------------------------------------
   A communication network consists of 10 routers interconnected
   through multiple links. Each link has a different transmission
   cost, and the objective is to identify a low-cost path between
   a source and a destination. Implement a Genetic Algorithm that
   represents a candidate route as a chromosome, uses the total
   routing cost as fitness, keeps every route on valid connected
   links, applies selection, crossover and mutation, and reports
   the minimum-cost route.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define POP 40
#define GEN 100
#define MAXDEG 4

/* cost[u][v] = transmission cost of link u-v, 0 means no link */
int cost[N][N] = {
    {0, 4, 8, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 3, 6, 0, 0, 0, 0, 0, 0},
    {8, 3, 0, 2, 7, 0, 0, 0, 0, 0},
    {0, 6, 2, 0, 5, 4, 0, 0, 0, 0},
    {0, 0, 7, 5, 0, 6, 3, 0, 0, 0},
    {0, 0, 0, 4, 6, 0, 2, 7, 0, 0},
    {0, 0, 0, 0, 3, 2, 0, 4, 6, 0},
    {0, 0, 0, 0, 0, 7, 4, 0, 3, 5},
    {0, 0, 0, 0, 0, 0, 6, 3, 0, 2},
    {0, 0, 0, 0, 0, 0, 0, 5, 2, 0}
};

int deg[N];
int nb[N][MAXDEG];

/* A chromosome stores, for every router, which of its links to
   take next (an index into the neighbour list of that router).
   Following these choices from router 0 always walks along real
   links, so every decoded route uses valid connected links.     */
typedef struct {
    int gene[N];
    int total;
    int path[N];
    int len;
    int valid;
} Route;

Route pop[POP], next_pop[POP], best;

void build_neighbours(void)
{
    int i, j;

    for (i = 0; i < N; i++) {
        deg[i] = 0;
        for (j = 0; j < N; j++)
            if (cost[i][j] > 0)
                nb[i][deg[i]++] = j;
    }
}

void decode(Route *r)
{
    int seen[N];
    int cur = 0, steps = 0, i;

    for (i = 0; i < N; i++)
        seen[i] = 0;

    r->path[0] = 0;
    r->len = 1;
    r->total = 0;
    r->valid = 0;
    seen[0] = 1;

    while (steps < N) {
        int next;

        steps++;

        if (cur == N - 1) {         /* destination reached */
            r->valid = 1;
            return;
        }
        if (deg[cur] == 0)
            return;

        next = nb[cur][r->gene[cur] % deg[cur]];
        if (seen[next])             /* loop, route is rejected */
            return;

        seen[next] = 1;
        r->total += cost[cur][next];
        r->path[r->len++] = next;
        cur = next;
    }
}

/* Invalid routes still get a graded score so that longer valid
   prefixes are preferred during selection.                     */
int score(const Route *r)
{
    if (r->valid)
        return r->total;
    return r->total + 40 * (N - r->len);
}

void random_route(Route *r)
{
    int i;

    for (i = 0; i < N; i++)
        r->gene[i] = rand() % deg[i];
    decode(r);
}

int tournament(void)
{
    int i, pick, best_i = rand() % POP;

    for (i = 0; i < 2; i++) {
        pick = rand() % POP;
        if (score(&pop[pick]) < score(&pop[best_i]))
            best_i = pick;
    }
    return best_i;
}

void crossover(const Route *a, const Route *b, Route *child)
{
    int i;

    for (i = 0; i < N; i++)
        child->gene[i] = (rand() % 2) ? a->gene[i] : b->gene[i];
}

void mutate(Route *r)
{
    int i;

    for (i = 0; i < N; i++)
        if (rand() % 100 < 20)
            r->gene[i] = rand() % deg[i];
}

void print_route(const Route *r)
{
    int i;

    for (i = 0; i < r->len; i++) {
        printf("R%d", r->path[i]);
        if (i < r->len - 1)
            printf(" -> ");
    }
}

int main(void)
{
    int i, j, gen, best_i;

    srand(1);
    build_neighbours();

    printf("GENETIC ALGORITHM - NETWORK ROUTING\n");
    printf("-----------------------------------\n");
    printf("Routers : 10   Source : R0   Destination : R9\n");
    printf("Links (router-router : cost)\n  ");
    for (i = 0; i < N; i++)
        for (j = i + 1; j < N; j++)
            if (cost[i][j] > 0)
                printf("R%d-R%d:%d  ", i, j, cost[i][j]);
    printf("\n");
    printf("Population : %d   Generations : %d\n\n", POP, GEN);

    for (i = 0; i < POP; i++)
        random_route(&pop[i]);

    best = pop[0];
    for (i = 1; i < POP; i++)
        if (score(&pop[i]) < score(&best))
            best = pop[i];

    printf("Generation   Best cost   Valid route\n");
    printf("-------------------------------------\n");
    printf("%10d   %9d   %s\n", 0, score(&best),
           best.valid ? "yes" : "no (partial)");

    for (gen = 1; gen <= GEN; gen++) {
        next_pop[0] = best;         /* elitism keeps the best route */

        for (i = 1; i < POP; i++) {
            int p1 = tournament();
            int p2 = tournament();

            crossover(&pop[p1], &pop[p2], &next_pop[i]);
            mutate(&next_pop[i]);
            decode(&next_pop[i]);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        best_i = 0;
        for (i = 1; i < POP; i++)
            if (score(&pop[i]) < score(&pop[best_i]))
                best_i = i;
        if (score(&pop[best_i]) < score(&best))
            best = pop[best_i];

        if (gen % 10 == 0 || gen == 1)
            printf("%10d   %9d   %s\n", gen, score(&best),
                   best.valid ? "yes" : "no (partial)");
    }

    printf("\nOptimized route : ");
    print_route(&best);
    printf("\nTotal routing cost : %d\n", best.total);
    printf("Links used : %d\n", best.len - 1);

    return 0;
}










/* ============================================================
   PROBLEM 32
   Feature Selection using a Genetic Algorithm
   ------------------------------------------------------------
   A machine learning dataset contains 20 input features. Some
   features are irrelevant or redundant and using all of them
   increases computational complexity. Develop a Genetic
   Algorithm that uses a 20-bit binary chromosome (1 = selected,
   0 = excluded), scores a subset with classification accuracy
   and feature count, applies selection, crossover and mutation,
   and compares the model with all features against the model
   built on the selected features.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

#define NS 120                  /* samples in the synthetic dataset */
#define NF 20                   /* number of features               */
#define POP 40
#define GEN 60

double data[NS][NF];
int label[NS];

typedef struct {
    int gene[NF];
    double accuracy;
    int count;
    double fitness;
} Individual;

Individual pop[POP], next_pop[POP], best;

/* Approximate standard normal sample (mean 0, variance 1). */
double gauss(void)
{
    int i;
    double s = 0.0;

    for (i = 0; i < 12; i++)
        s += rand() / (double)RAND_MAX;
    return s - 6.0;
}

/* Build a synthetic dataset:
   features 0-5  : informative (class mean +-0.9, noise 1.0)
   features 6-9  : redundant copies of features 0-3
   features 10-19: pure noise with a large variance            */
void build_dataset(void)
{
    int s, f, c;

    for (s = 0; s < NS; s++) {
        c = (s % 2 == 0) ? 1 : -1;
        label[s] = c;

        for (f = 0; f < 6; f++)
            data[s][f] = c * 0.7 + gauss();
        for (f = 6; f < 10; f++)
            data[s][f] = 0.8 * data[s][f - 6] + 0.6 * gauss();
        for (f = 10; f < NF; f++)
            data[s][f] = 2.5 * gauss();
    }
}

/* Nearest-centroid classifier evaluated on the dataset. */
double accuracy(const int *mask, int count)
{
    double mean1[NF], mean2[NF];
    int s, f, correct = 0, n1 = 0, n2 = 0;

    if (count == 0)
        return 50.0;

    for (f = 0; f < NF; f++) {
        mean1[f] = 0.0;
        mean2[f] = 0.0;
    }

    for (s = 0; s < NS; s++) {
        if (label[s] == 1) {
            n1++;
            for (f = 0; f < NF; f++)
                if (mask[f])
                    mean1[f] += data[s][f];
        } else {
            n2++;
            for (f = 0; f < NF; f++)
                if (mask[f])
                    mean2[f] += data[s][f];
        }
    }

    for (f = 0; f < NF; f++) {
        mean1[f] /= n1;
        mean2[f] /= n2;
    }

    for (s = 0; s < NS; s++) {
        double d1 = 0.0, d2 = 0.0;

        for (f = 0; f < NF; f++) {
            if (!mask[f])
                continue;
            d1 += (data[s][f] - mean1[f]) * (data[s][f] - mean1[f]);
            d2 += (data[s][f] - mean2[f]) * (data[s][f] - mean2[f]);
        }
        if ((d1 < d2 ? 1 : -1) == label[s])
            correct++;
    }

    return 100.0 * correct / NS;
}

void evaluate(Individual *ind)
{
    int f;

    ind->count = 0;
    for (f = 0; f < NF; f++)
        if (ind->gene[f])
            ind->count++;

    ind->accuracy = accuracy(ind->gene, ind->count);
    /* accuracy in percent minus a small cost per selected feature */
    ind->fitness = ind->accuracy - 0.5 * ind->count;
}

void random_individual(Individual *ind)
{
    int f;

    for (f = 0; f < NF; f++)
        ind->gene[f] = (rand() % 100 < 40) ? 1 : 0;
    evaluate(ind);
}

int tournament(void)
{
    int i, pick, best_i = rand() % POP;

    for (i = 0; i < 2; i++) {
        pick = rand() % POP;
        if (pop[pick].fitness > pop[best_i].fitness)
            best_i = pick;
    }
    return best_i;
}

void crossover(const Individual *a, const Individual *b, Individual *child)
{
    int f;

    for (f = 0; f < NF; f++)
        child->gene[f] = (rand() % 2) ? a->gene[f] : b->gene[f];
}

void mutate(Individual *ind)
{
    int f;

    for (f = 0; f < NF; f++)
        if (rand() % 100 < 4)       /* bit flip */
            ind->gene[f] = !ind->gene[f];
}

int main(void)
{
    int i, gen, best_i, f, all[NF];
    double all_accuracy;

    srand(1);
    build_dataset();

    for (f = 0; f < NF; f++)
        all[f] = 1;
    all_accuracy = accuracy(all, NF);

    printf("GENETIC ALGORITHM - FEATURE SELECTION\n");
    printf("-------------------------------------\n");
    printf("Dataset : %d samples, %d features\n", NS, NF);
    printf("  F1-F6 informative, F7-F10 redundant, F11-F20 noise\n");
    printf("Chromosome : 20-bit binary mask (1 = feature selected)\n");
    printf("Population : %d   Generations : %d\n\n", POP, GEN);

    for (i = 0; i < POP; i++)
        random_individual(&pop[i]);

    best = pop[0];
    for (i = 1; i < POP; i++)
        if (pop[i].fitness > best.fitness)
            best = pop[i];

    printf("Generation   Best fitness   Features   Accuracy\n");
    printf("-----------------------------------------------\n");
    printf("%10d   %12.2f   %8d   %7.2f%%\n", 0, best.fitness,
           best.count, best.accuracy);

    for (gen = 1; gen <= GEN; gen++) {
        next_pop[0] = best;         /* elitism */

        for (i = 1; i < POP; i++) {
            int p1 = tournament();
            int p2 = tournament();

            crossover(&pop[p1], &pop[p2], &next_pop[i]);
            mutate(&next_pop[i]);
            evaluate(&next_pop[i]);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        best_i = 0;
        for (i = 1; i < POP; i++)
            if (pop[i].fitness > pop[best_i].fitness)
                best_i = i;
        if (pop[best_i].fitness > best.fitness)
            best = pop[best_i];

        if (gen % 10 == 0 || gen == 1)
            printf("%10d   %12.2f   %8d   %7.2f%%\n", gen, best.fitness,
                   best.count, best.accuracy);
    }

    printf("\nSelected feature mask : ");
    for (f = 0; f < NF; f++)
        printf("%d", best.gene[f]);
    printf("\nSelected features     : ");
    for (f = 0; f < NF; f++)
        if (best.gene[f])
            printf("F%d ", f + 1);
    printf("\nNumber of features    : %d of %d\n", best.count, NF);
    printf("Fitness (acc - cost)  : %.2f\n", best.fitness);

    printf("\nComparison\n");
    printf("-----------------------------------------------\n");
    printf("All 20 features      : accuracy %.2f%%\n", all_accuracy);
    printf("Selected subset (%2d) : accuracy %.2f%%\n", best.count,
           best.accuracy);
    printf("Accuracy change      : %+.2f percentage points\n",
           best.accuracy - all_accuracy);
    printf("Features removed     : %d\n", NF - best.count);

    return 0;
}










/* ============================================================
   PROBLEM 33
   Neural Network Hyperparameter Tuning using a GA
   ------------------------------------------------------------
   A researcher wants to optimize the hyperparameters of a neural
   network: learning rate, number of hidden layers, number of
   neurons and batch size. Develop a Genetic Algorithm that
   represents a hyperparameter combination as a chromosome,
   scores it with validation accuracy, applies selection,
   crossover and mutation over several generations, and reports
   the best combination and its model performance.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define POP 40
#define GEN 50
#define NG 4

double lr_table[6] = {0.0001, 0.0005, 0.001, 0.005, 0.01, 0.05};
int batch_table[4] = {16, 32, 64, 128};

typedef struct {
    int gene[NG];               /* lr index, layers, neuron index, batch */
    double accuracy;
} Individual;

Individual pop[POP], next_pop[POP], best;

int neurons_of(int idx)
{
    return 8 * (idx + 1);       /* 8, 16, ..., 128 */
}

/* Surrogate validation accuracy of a small neural network.
   The model rewards a learning rate near 0.001, two or three
   hidden layers, enough neurons (with an overfitting penalty)
   and a moderate batch size.                                  */
double evaluate_genes(const int *g)
{
    double lr = lr_table[g[0]];
    int layers = g[1];
    int neurons = neurons_of(g[2]);
    int batch = batch_table[g[3]];
    double dl = log10(lr) - log10(0.001);
    double acc = 0.72;

    acc += 0.10 * exp(-(dl * dl) / 0.18);

    if (layers == 1)
        acc += 0.01;
    else if (layers == 2)
        acc += 0.05;
    else if (layers == 3)
        acc += 0.06;
    else
        acc += 0.02;

    acc += 0.08 * (1.0 - exp(-neurons / 24.0));

    if (neurons > 96 && layers >= 3)
        acc -= 0.01 * (neurons - 96) / 32.0;

    if (batch == 16)
        acc += 0.010;
    else if (batch == 32)
        acc += 0.030;
    else if (batch == 64)
        acc += 0.025;
    else
        acc += 0.015;

    if (lr >= 0.01 && layers >= 3)
        acc -= 0.02;            /* unstable training */

    if (acc > 0.995)
        acc = 0.995;
    return acc;
}

void evaluate(Individual *ind)
{
    ind->accuracy = evaluate_genes(ind->gene);
}

void random_individual(Individual *ind)
{
    ind->gene[0] = rand() % 6;
    ind->gene[1] = 1 + rand() % 4;
    ind->gene[2] = rand() % 16;
    ind->gene[3] = rand() % 4;
    evaluate(ind);
}

int tournament(void)
{
    int i, pick, best_i = rand() % POP;

    for (i = 0; i < 2; i++) {
        pick = rand() % POP;
        if (pop[pick].accuracy > pop[best_i].accuracy)
            best_i = pick;
    }
    return best_i;
}

void crossover(const Individual *a, const Individual *b, Individual *child)
{
    int g;

    for (g = 0; g < NG; g++)
        child->gene[g] = (rand() % 2) ? a->gene[g] : b->gene[g];
}

void mutate(Individual *ind)
{
    if (rand() % 100 < 15)
        ind->gene[0] = rand() % 6;
    if (rand() % 100 < 15)
        ind->gene[1] = 1 + rand() % 4;
    if (rand() % 100 < 15)
        ind->gene[2] = rand() % 16;
    if (rand() % 100 < 15)
        ind->gene[3] = rand() % 4;
}

void print_genes(const int *g)
{
    printf("lr=%.4f, hidden layers=%d, neurons=%d, batch=%d",
           lr_table[g[0]], g[1], neurons_of(g[2]), batch_table[g[3]]);
}

int main(void)
{
    int i, gen, best_i;
    int default_genes[NG] = {4, 2, 3, 1};   /* lr 0.01, 2 layers, 32, 32 */

    srand(1);

    printf("GENETIC ALGORITHM - HYPERPARAMETER OPTIMIZATION\n");
    printf("-----------------------------------------------\n");
    printf("Search space:\n");
    printf("  learning rate : 0.0001 0.0005 0.001 0.005 0.01 0.05\n");
    printf("  hidden layers : 1 - 4\n");
    printf("  neurons       : 8 - 128 (step 8)\n");
    printf("  batch size    : 16 32 64 128\n");
    printf("Population : %d   Generations : %d\n\n", POP, GEN);

    for (i = 0; i < POP; i++)
        random_individual(&pop[i]);

    best = pop[0];
    for (i = 1; i < POP; i++)
        if (pop[i].accuracy > best.accuracy)
            best = pop[i];

    printf("Generation   Best validation accuracy\n");
    printf("-------------------------------------\n");
    printf("%10d   %21.2f%%\n", 0, best.accuracy * 100.0);

    for (gen = 1; gen <= GEN; gen++) {
        next_pop[0] = best;     /* elitism */

        for (i = 1; i < POP; i++) {
            int p1 = tournament();
            int p2 = tournament();

            crossover(&pop[p1], &pop[p2], &next_pop[i]);
            mutate(&next_pop[i]);
            evaluate(&next_pop[i]);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        best_i = 0;
        for (i = 1; i < POP; i++)
            if (pop[i].accuracy > pop[best_i].accuracy)
                best_i = i;
        if (pop[best_i].accuracy > best.accuracy)
            best = pop[best_i];

        if (gen % 5 == 0 || gen == 1)
            printf("%10d   %21.2f%%\n", gen, best.accuracy * 100.0);
    }

    printf("\nOptimized hyperparameters\n");
    printf("  ");
    print_genes(best.gene);
    printf("\n  validation accuracy : %.2f%%\n", best.accuracy * 100.0);

    printf("\nComparison with the default configuration\n");
    printf("  Default   : ");
    print_genes(default_genes);
    printf("\n              validation accuracy : %.2f%%\n",
           evaluate_genes(default_genes) * 100.0);
    printf("  Optimized : ");
    print_genes(best.gene);
    printf("\n              validation accuracy : %.2f%%\n",
           best.accuracy * 100.0);
    printf("  Improvement : %+.2f percentage points\n",
           (best.accuracy - evaluate_genes(default_genes)) * 100.0);

    return 0;
}










/* ============================================================
   PROBLEM 34
   Wireless Sensor Placement using a Genetic Algorithm
   ------------------------------------------------------------
   A wireless sensor network must cover a geographical area using
   a limited number of sensor nodes. Each sensor has a fixed
   sensing range. Develop a Genetic Algorithm that represents
   sensor positions as chromosomes, scores a layout by coverage
   percentage and number of active sensors, discourages overlap
   between sensing regions, applies selection, crossover and
   mutation, and displays the optimized positions.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

#define MAXS 10
#define POP 30
#define GEN 70
#define GRID 36
#define AREA 100.0
#define RAD 20.0
#define R2 (RAD * RAD)

typedef struct {
    int x[MAXS];
    int y[MAXS];
    int on[MAXS];
    int active;
    double coverage;
    double overlap;
    double fitness;
} Layout;

Layout pop[POP], next_pop[POP], best;

double evaluate(Layout *lay)
{
    int i, gx, gy, covered = 0, redundant = 0;
    double step = AREA / (GRID - 1);
    int active = 0;

    for (i = 0; i < MAXS; i++)
        if (lay->on[i])
            active++;
    lay->active = active;

    for (gy = 0; gy < GRID; gy++) {
        for (gx = 0; gx < GRID; gx++) {
            double px = gx * step;
            double py = gy * step;
            int hits = 0;

            for (i = 0; i < MAXS; i++) {
                double dx, dy;

                if (!lay->on[i])
                    continue;
                dx = px - lay->x[i];
                dy = py - lay->y[i];
                if (dx * dx + dy * dy <= R2)
                    hits++;
            }
            if (hits > 0)
                covered++;
            if (hits > 1)
                redundant += hits - 1;
        }
    }

    lay->coverage = 100.0 * covered / (GRID * GRID);
    lay->overlap = 100.0 * redundant / (GRID * GRID);
    lay->fitness = lay->coverage - 3.0 * active - 0.05 * lay->overlap;
    return lay->fitness;
}

void random_layout(Layout *lay)
{
    int i;

    for (i = 0; i < MAXS; i++) {
        lay->x[i] = 10 + rand() % 81;
        lay->y[i] = 10 + rand() % 81;
        lay->on[i] = (rand() % 100 < 85) ? 1 : 0;
    }
    evaluate(lay);
}

int tournament(void)
{
    int i, pick, best_i = rand() % POP;

    for (i = 0; i < 2; i++) {
        pick = rand() % POP;
        if (pop[pick].fitness > pop[best_i].fitness)
            best_i = pick;
    }
    return best_i;
}

void crossover(const Layout *a, const Layout *b, Layout *child)
{
    int i;

    for (i = 0; i < MAXS; i++) {
        if (rand() % 2) {
            child->x[i] = a->x[i];
            child->y[i] = a->y[i];
            child->on[i] = a->on[i];
        } else {
            child->x[i] = b->x[i];
            child->y[i] = b->y[i];
            child->on[i] = b->on[i];
        }
    }
}

void mutate(Layout *lay)
{
    int i;

    for (i = 0; i < MAXS; i++) {
        if (rand() % 100 < 15) {
            if (rand() % 2) {
                lay->on[i] = !lay->on[i];
            } else {
                lay->x[i] += (rand() % 17) - 8;
                lay->y[i] += (rand() % 17) - 8;
                if (lay->x[i] < 0) lay->x[i] = 0;
                if (lay->x[i] > 100) lay->x[i] = 100;
                if (lay->y[i] < 0) lay->y[i] = 0;
                if (lay->y[i] > 100) lay->y[i] = 100;
            }
        }
    }
}

int main(void)
{
    int i, gen, best_i, first_active;
    double first_fitness;

    srand(1);

    printf("GENETIC ALGORITHM - WIRELESS SENSOR PLACEMENT\n");
    printf("---------------------------------------------\n");
    printf("Area : %.0f x %.0f m   Sensing radius : %.0f m\n",
           AREA, AREA, RAD);
    printf("Candidate sensors per layout : %d\n", MAXS);
    printf("Fitness = coverage - 3.0 * active sensors - 0.05 * overlap\n");
    printf("Population : %d   Generations : %d\n\n", POP, GEN);

    for (i = 0; i < POP; i++)
        random_layout(&pop[i]);

    best = pop[0];
    for (i = 1; i < POP; i++)
        if (pop[i].fitness > best.fitness)
            best = pop[i];
    first_fitness = best.fitness;
    first_active = best.active;

    printf("Generation   Best fitness   Active   Coverage   Overlap\n");
    printf("--------------------------------------------------------\n");
    printf("%10d   %12.2f   %6d   %7.2f%%   %6.2f%%\n", 0, best.fitness,
           best.active, best.coverage, best.overlap);

    for (gen = 1; gen <= GEN; gen++) {
        next_pop[0] = best;     /* elitism */

        for (i = 1; i < POP; i++) {
            int p1 = tournament();
            int p2 = tournament();

            crossover(&pop[p1], &pop[p2], &next_pop[i]);
            mutate(&next_pop[i]);
            evaluate(&next_pop[i]);
        }

        for (i = 0; i < POP; i++)
            pop[i] = next_pop[i];

        best_i = 0;
        for (i = 1; i < POP; i++)
            if (pop[i].fitness > pop[best_i].fitness)
                best_i = i;
        if (pop[best_i].fitness > best.fitness)
            best = pop[best_i];

        if (gen % 10 == 0 || gen == 1)
            printf("%10d   %12.2f   %6d   %7.2f%%   %6.2f%%\n", gen,
                   best.fitness, best.active, best.coverage, best.overlap);
    }

    printf("\nOptimized sensor positions\n");
    printf("--------------------------------------------------------\n");
    for (i = 0; i < MAXS; i++) {
        if (best.on[i])
            printf("  Sensor %d : (%3d, %3d)  active\n", i + 1,
                   best.x[i], best.y[i]);
        else
            printf("  Sensor %d : (%3d, %3d)  not used\n", i + 1,
                   best.x[i], best.y[i]);
    }

    printf("\nActive sensors      : %d of %d\n", best.active, MAXS);
    printf("Area covered        : %.2f%%\n", best.coverage);
    printf("Overlap (redundant) : %.2f%%\n", best.overlap);
    printf("Fitness             : %.2f\n", best.fitness);
    printf("Best layout at generation 0 used %d sensors (fitness %.2f)\n",
           first_active, first_fitness);
    printf("Fitness improvement : %+.2f\n", best.fitness - first_fitness);

    return 0;
}










/* ============================================================
   PROBLEM 35
   Traffic Signal Timing using Particle Swarm Optimization
   ------------------------------------------------------------
   A smart city has four interconnected traffic signals, each
   controlling traffic in different directions. Traffic density
   varies, so the vehicle waiting times differ. Develop a PSO
   system that represents each particle as a set of green signal
   durations, initializes positions and velocities randomly,
   minimizes the average vehicle waiting time, keeps pBest and
   gBest, applies the PSO update equations with minimum and
   maximum duration limits, and prints the fitness improvement.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SW 50
#define DIM 4
#define ITER 300

#define MIN_G 20.0
#define MAX_G 60.0
#define CYCLE 120.0
#define GREEN_TOTAL 112.0

#define W_START 0.90
#define W_END 0.40
#define C1 1.49
#define C2 1.49
#define VMAX 8.0

/* share of the total traffic handled by each approach */
double flow[DIM] = {0.35, 0.30, 0.20, 0.15};

double pos[SW][DIM], vel[SW][DIM];
double pbest[SW][DIM], pbest_val[SW];
double gbest[DIM], gbest_val;

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

/* Average waiting time for a set of green durations. A fixed
   120 s cycle is used, so the green times should add up to
   112 s (the remaining 8 s are lost time).                     */
double average_wait(const double *p)
{
    double sum = 0.0, wait = 0.0;
    int i;

    for (i = 0; i < DIM; i++) {
        double g = clamp(p[i], MIN_G, MAX_G);
        double red = CYCLE - g;

        sum += g;
        wait += flow[i] * red * red / (2.0 * CYCLE);
    }

    return wait + 20.0 * fabs(sum - GREEN_TOTAL);
}

double wait_only(const double *p)
{
    double wait = 0.0;
    int i;

    for (i = 0; i < DIM; i++) {
        double g = clamp(p[i], MIN_G, MAX_G);
        double red = CYCLE - g;

        wait += flow[i] * red * red / (2.0 * CYCLE);
    }
    return wait;
}

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

int main(void)
{
    int i, d, it, best_i;
    double equal[DIM], equal_wait;

    srand(1);

    printf("PARTICLE SWARM OPTIMIZATION - TRAFFIC SIGNALS\n");
    printf("---------------------------------------------\n");
    printf("Signals : 4   Cycle : %.0f s   Lost time : %.0f s\n",
           CYCLE, CYCLE - GREEN_TOTAL);
    printf("Green duration limits : %.0f - %.0f s\n", MIN_G, MAX_G);
    printf("Traffic share : ");
    for (i = 0; i < DIM; i++)
        printf("%.2f ", flow[i]);
    printf("\nSwarm : %d   Iterations : %d\n\n", SW, ITER);

    for (i = 0; i < SW; i++) {
        for (d = 0; d < DIM; d++) {
            pos[i][d] = MIN_G + rnd() * (MAX_G - MIN_G);
            vel[i][d] = -4.0 + rnd() * 8.0;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = average_wait(pos[i]);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < DIM; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];

    printf("Iteration   Best fitness   Avg wait (s)   Green times (s)\n");
    printf("----------------------------------------------------------\n");
    printf("%9d   %12.2f   %12.2f   ", 0, gbest_val, wait_only(gbest));
    for (d = 0; d < DIM; d++)
        printf("%5.1f ", gbest[d]);
    printf("\n");

    for (it = 1; it <= ITER; it++) {
        double w = W_START - (W_START - W_END) * (it - 1) / (ITER - 1);

        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < DIM; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = w * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);

                pos[i][d] = clamp(pos[i][d] + vel[i][d], MIN_G, MAX_G);
            }

            val = average_wait(pos[i]);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < DIM; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < DIM; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 20 == 0)
            printf("%9d   %12.2f   %12.2f   %.1f %.1f %.1f %.1f\n",
                   it, gbest_val, wait_only(gbest),
                   gbest[0], gbest[1], gbest[2], gbest[3]);
    }

    for (d = 0; d < DIM; d++)
        equal[d] = GREEN_TOTAL / DIM;
    equal_wait = wait_only(equal);

    printf("\nOptimized green durations\n");
    printf("----------------------------------------------------------\n");
    for (d = 0; d < DIM; d++)
        printf("  Signal %d : %5.1f s   (traffic share %.2f)\n",
               d + 1, gbest[d], flow[d]);
    printf("  Total green time : %.1f s\n", gbest[0] + gbest[1] +
           gbest[2] + gbest[3]);

    printf("\nComparison\n");
    printf("  Equal split (%.1f s each) : average wait %.2f s\n",
           equal[0], equal_wait);
    printf("  Optimized timing          : average wait %.2f s\n",
           wait_only(gbest));
    printf("  Waiting time reduced by   : %.2f s (%.2f%%)\n",
           equal_wait - wait_only(gbest),
           100.0 * (equal_wait - wait_only(gbest)) / equal_wait);

    return 0;
}










/* ============================================================
   PROBLEM 36
   Electric Vehicle Delivery Energy using PSO
   ------------------------------------------------------------
   A logistics company operates 10 electric vehicles to deliver
   packages to 30 customers. Each vehicle has a limited battery
   capacity and different routes consume different amounts of
   energy. Develop a PSO system in which each particle is a
   candidate delivery solution, the fitness is the total energy
   consumption, battery and delivery constraints are respected,
   pBest and gBest are updated, and the energy before and after
   optimization is compared.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NCUST 30
#define NVEH 10
#define SW 30
#define DIM NCUST
#define ITER 100

#define VMAX 2.0
#define W 0.72
#define C1 1.49
#define C2 1.49

#define BATTERY 30.0           /* kWh available per vehicle */
#define RATE 0.20              /* kWh per km, empty vehicle  */
#define LOAD_RATE 0.005        /* extra kWh per km per kg   */
#define PKG_WEIGHT 2.0         /* kg per package            */

double cx[NCUST + 1], cy[NCUST + 1];   /* index 0 = depot */

double pos[SW][DIM], vel[SW][DIM];
double pbest[SW][DIM], pbest_val[SW];
double gbest[DIM], gbest_val;

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

void build_locations(void)
{
    int i;
    double xs[NCUST] = {
        10, 22, 35, 48, 60, 72, 85, 92, 15, 28,
        40, 52, 64, 76, 88, 10, 24, 38, 50, 62,
        74, 86, 18, 32, 46, 58, 70, 82, 25, 55
    };
    double ys[NCUST] = {
        15,  8, 20, 12, 18, 10, 22, 35, 30, 35,
        32, 28, 34, 30, 45, 50, 52, 48, 45, 50,
        48, 58, 68, 65, 62, 68, 64, 72, 85, 85
    };

    cx[0] = 50.0;              /* depot */
    cy[0] = 5.0;
    for (i = 0; i < NCUST; i++) {
        cx[i + 1] = xs[i];
        cy[i + 1] = ys[i];
    }
}

int vehicle_of(double value)
{
    int v = (int)floor(value);

    if (v < 0)
        v = 0;
    if (v >= NVEH)
        v = NVEH - 1;
    return v;
}

/* Nearest-neighbour tour for the customers assigned to one
   vehicle, starting and ending at the depot.                   */
double vehicle_energy(int v, const int *assign, int *served)
{
    int done[NCUST];
    int n = 0, i;
    double x = cx[0], y = cy[0], dist = 0.0;
    double load, energy;

    for (i = 0; i < NCUST; i++)
        done[i] = 0;

    for (i = 0; i < NCUST; i++)
        if (assign[i] == v) {
            done[i] = 1;
            n++;
        }
    served[0] = n;

    while (1) {
        int best = -1;
        double best_d = 1e9;

        for (i = 0; i < NCUST; i++) {
            double dx, dy, d;

            if (!done[i])
                continue;
            dx = cx[i + 1] - x;
            dy = cy[i + 1] - y;
            d = sqrt(dx * dx + dy * dy);
            if (d < best_d) {
                best_d = d;
                best = i;
            }
        }
        if (best == -1)
            break;

        done[best] = 0;
        dist += best_d;
        x = cx[best + 1];
        y = cy[best + 1];
    }

    dist += sqrt((x - cx[0]) * (x - cx[0]) + (y - cy[0]) * (y - cy[0]));

    load = n * PKG_WEIGHT;
    energy = dist * (RATE + LOAD_RATE * load);

    /* battery constraint: a route that needs more than the
       available energy is penalized                               */
    if (energy > BATTERY)
        energy += 3.0 * (energy - BATTERY);

    return energy;
}

double total_energy(const double *p, int *counts)
{
    int assign[NCUST];
    int served[NVEH + 1];
    double total = 0.0;
    int i;

    for (i = 0; i < NCUST; i++)
        assign[i] = vehicle_of(p[i]);

    for (i = 0; i < NVEH; i++)
        counts[i] = 0;

    for (i = 0; i < NVEH; i++) {
        total += vehicle_energy(i, assign, served);
        counts[i] = served[0];
    }
    return total;
}

int main(void)
{
    int i, d, it, best_i, counts[NVEH], assign[NCUST];
    int round_robin[NCUST], rr_counts[NVEH];
    double rr_total;

    srand(1);
    build_locations();

    printf("PARTICLE SWARM OPTIMIZATION - EV DELIVERY FLEET\n");
    printf("-----------------------------------------------\n");
    printf("Vehicles : %d   Customers : %d\n", NVEH, NCUST);
    printf("Battery : %.0f kWh   Energy rate : %.2f kWh/km\n",
           BATTERY, RATE);
    printf("Swarm : %d   Iterations : %d\n\n", SW, ITER);

    for (i = 0; i < NCUST; i++)
        round_robin[i] = i % NVEH;
    rr_total = 0.0;
    for (i = 0; i < NVEH; i++) {
        int served[NVEH + 1];

        rr_total += vehicle_energy(i, round_robin, served);
        rr_counts[i] = served[0];
    }

    for (i = 0; i < SW; i++) {
        for (d = 0; d < DIM; d++) {
            pos[i][d] = rnd() * NVEH;
            vel[i][d] = -1.0 + rnd() * 2.0;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = total_energy(pos[i], counts);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < DIM; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];

    printf("Iteration   Best total energy (kWh)\n");
    printf("-----------------------------------\n");
    printf("%9d   %22.2f\n", 0, gbest_val);

    for (it = 1; it <= ITER; it++) {
        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < DIM; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = W * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);
                pos[i][d] = clamp(pos[i][d] + vel[i][d], 0.0, NVEH - 0.001);
            }

            val = total_energy(pos[i], counts);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < DIM; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < DIM; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 20 == 0)
            printf("%9d   %22.2f\n", it, gbest_val);
    }

    for (i = 0; i < NCUST; i++)
        assign[i] = vehicle_of(gbest[i]);

    printf("\nOptimized delivery solution\n");
    printf("---------------------------------------------------\n");
    for (i = 0; i < NVEH; i++) {
        int served[NVEH + 1];
        double e = vehicle_energy(i, assign, served);
        int j, first = 1;

        printf("  Vehicle %2d (%d packages, %5.2f kWh) : ",
               i + 1, served[0], e);
        for (j = 0; j < NCUST; j++)
            if (assign[j] == i) {
                printf("%sC%d", first ? "" : " ", j + 1);
                first = 0;
            }
        if (first)
            printf("(no delivery)");
        printf("\n");
    }

    printf("\nEnergy comparison\n");
    printf("  Initial round-robin assignment : %.2f kWh\n", rr_total);
    printf("  PSO optimized assignment       : %.2f kWh\n", gbest_val);
    printf("  Energy saved                   : %.2f kWh (%.2f%%)\n",
           rr_total - gbest_val,
           100.0 * (rr_total - gbest_val) / rr_total);
    printf("  Vehicle loads (packages)       : ");
    for (i = 0; i < NVEH; i++)
        printf("%d ", rr_counts[i]);
    printf("(initial)\n");

    return 0;
}










/* ============================================================
   PROBLEM 37
   Cloud Task Allocation using Particle Swarm Optimization
   ------------------------------------------------------------
   A cloud service provider has 10 virtual machines and 20
   incoming computational tasks, each with different CPU and
   memory requirements. Develop a PSO system in which each
   particle is a task-to-VM allocation, fitness is based on CPU
   utilization, memory utilization and load imbalance, VM
   capacities are respected, and the utilization before and
   after optimization is compared.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NTASK 20
#define NVM 10
#define SW 30
#define DIM NTASK
#define ITER 100

#define VMAX 2.0
#define W 0.72
#define C1 1.49
#define C2 1.49

int task_cpu[NTASK] = {
    2, 1, 3, 2, 4, 1, 2, 3, 1, 2,
    3, 2, 1, 4, 2, 1, 3, 2, 4, 2
};
int task_mem[NTASK] = {
    4, 2, 6, 3, 8, 2, 4, 6, 2, 4,
    5, 3, 2, 8, 4, 2, 6, 3, 8, 4
};

int vm_cpu[NVM] = {8, 8, 6, 6, 10, 8, 6, 8, 10, 6};
int vm_mem[NVM] = {16, 16, 12, 12, 20, 16, 12, 16, 20, 12};

double pos[SW][DIM], vel[SW][DIM];
double pbest[SW][DIM], pbest_val[SW];
double gbest[DIM], gbest_val;

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

int vm_of(double value)
{
    int v = (int)floor(value);

    if (v < 0)
        v = 0;
    if (v >= NVM)
        v = NVM - 1;
    return v;
}

/* Lower fitness means a better allocation: no overloaded VM,
   little difference between CPU and memory use on a VM, and a
   balanced total load across all VMs.                          */
double evaluate(const double *p, double *util_out, double *waste_out,
                double *imbalance_out)
{
    double used_cpu[NVM], used_mem[NVM], util[NVM];
    double overload = 0.0, waste = 0.0, imbalance = 0.0;
    double mean = 0.0;
    int i, v;

    for (v = 0; v < NVM; v++) {
        used_cpu[v] = 0.0;
        used_mem[v] = 0.0;
    }

    for (i = 0; i < NTASK; i++) {
        v = vm_of(p[i]);
        used_cpu[v] += task_cpu[i];
        used_mem[v] += task_mem[i];
    }

    for (v = 0; v < NVM; v++) {
        double uc = used_cpu[v] / vm_cpu[v];
        double um = used_mem[v] / vm_mem[v];

        if (used_cpu[v] > vm_cpu[v])
            overload += used_cpu[v] - vm_cpu[v];
        if (used_mem[v] > vm_mem[v])
            overload += 0.5 * (used_mem[v] - vm_mem[v]);

        waste += fabs(uc - um);
        util[v] = (uc + um) / 2.0;
        mean += util[v];
    }

    mean /= NVM;
    waste /= NVM;

    for (v = 0; v < NVM; v++)
        imbalance += (util[v] - mean) * (util[v] - mean);
    imbalance = sqrt(imbalance / NVM);

    if (util_out != NULL)
        for (v = 0; v < NVM; v++)
            util_out[v] = util[v];
    if (waste_out != NULL)
        *waste_out = waste;
    if (imbalance_out != NULL)
        *imbalance_out = imbalance;

    return 100.0 * overload + 10.0 * waste + 10.0 * imbalance;
}

int main(void)
{
    int i, d, it, best_i, v;
    int rr[NTASK];
    double util[NVM], waste, imbalance, rr_fit, rr_mean = 0.0;
    double rr_waste, rr_imbalance;

    srand(1);

    printf("PARTICLE SWARM OPTIMIZATION - CLOUD TASK ALLOCATION\n");
    printf("---------------------------------------------------\n");
    printf("Virtual machines : %d   Tasks : %d\n", NVM, NTASK);
    printf("Swarm : %d   Iterations : %d\n\n", SW, ITER);

    for (i = 0; i < NTASK; i++)
        rr[i] = i % NVM;

    {
        double rr_pos[DIM];

        for (i = 0; i < NTASK; i++)
            rr_pos[i] = rr[i] + 0.5;
        rr_fit = evaluate(rr_pos, util, &rr_waste, &rr_imbalance);
    }
    for (v = 0; v < NVM; v++)
        rr_mean += util[v];
    rr_mean /= NVM;

    for (i = 0; i < SW; i++) {
        for (d = 0; d < DIM; d++) {
            pos[i][d] = rnd() * NVM;
            vel[i][d] = -1.0 + rnd() * 2.0;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = evaluate(pos[i], NULL, NULL, NULL);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < DIM; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];

    printf("Iteration   Best fitness\n");
    printf("------------------------\n");
    printf("%9d   %12.4f\n", 0, gbest_val);

    for (it = 1; it <= ITER; it++) {
        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < DIM; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = W * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);
                pos[i][d] = clamp(pos[i][d] + vel[i][d], 0.0, NVM - 0.001);
            }

            val = evaluate(pos[i], NULL, NULL, NULL);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < DIM; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < DIM; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 20 == 0)
            printf("%9d   %12.4f\n", it, gbest_val);
    }

    printf("\nOptimized allocation\n");
    printf("---------------------------------------------------\n");
    printf("  VM   Tasks                         CPU      Memory\n");
    for (v = 0; v < NVM; v++) {
        double uc = 0.0, um = 0.0;
        int j;

        for (i = 0; i < NTASK; i++)
            if (vm_of(gbest[i]) == v) {
                uc += task_cpu[i];
                um += task_mem[i];
            }

        printf("  %2d   ", v + 1);
        for (j = 0; j < NTASK; j++)
            if (vm_of(gbest[j]) == v)
                printf("T%d ", j + 1);
        printf("\n       utilization %5.1f%% / %5.1f%%\n",
               100.0 * uc / vm_cpu[v], 100.0 * um / vm_mem[v]);
    }

    evaluate(gbest, util, &waste, &imbalance);
    {
        double mean = 0.0, opt_fit;

        for (v = 0; v < NVM; v++)
            mean += util[v];
        mean /= NVM;
        opt_fit = evaluate(gbest, NULL, NULL, NULL);

        printf("\nComparison\n");
        printf("  Initial (round robin)\n");
        printf("    fitness %.4f   mean utilization %.2f%%   waste %.4f   "
               "imbalance %.4f\n", rr_fit, 100.0 * rr_mean, rr_waste,
               rr_imbalance);
        printf("  Optimized\n");
        printf("    fitness %.4f   mean utilization %.2f%%   waste %.4f   "
               "imbalance %.4f\n", opt_fit, 100.0 * mean, waste, imbalance);
        printf("  Fitness reduced by %.4f\n", rr_fit - opt_fit);
    }

    return 0;
}










/* ============================================================
   PROBLEM 38
   Wireless Sensor Placement using Particle Swarm Optimization
   ------------------------------------------------------------
   A wireless sensor network must monitor a geographical area
   using a limited number of sensors. Each sensor has a fixed
   sensing radius and the objective is to maximize the covered
   area. Develop a PSO system that represents each particle as
   the coordinates of the sensor nodes, initializes positions
   randomly, scores a layout by the percentage of area covered,
   keeps pBest and gBest, applies boundary constraints and
   displays the optimized positions and coverage.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NSENS 8
#define DIM (NSENS * 2)
#define SW 30
#define ITER 80

#define GRID 36
#define AREA 100.0
#define RAD 18.0
#define R2 (RAD * RAD)

#define VMAX 10.0
#define W 0.72
#define C1 1.49
#define C2 1.49

double pos[SW][DIM], vel[SW][DIM];
double pbest[SW][DIM], pbest_val[SW];
double gbest[DIM], gbest_val;

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

/* Percentage of grid sample points that fall inside the sensing
   range of at least one sensor. PSO minimizes, so the returned
   value is the negative coverage.                              */
double coverage(const double *p, int *hit_out)
{
    double step = AREA / (GRID - 1);
    int gx, gy, s, covered = 0;

    for (gy = 0; gy < GRID; gy++) {
        for (gx = 0; gx < GRID; gx++) {
            double px = gx * step;
            double py = gy * step;

            for (s = 0; s < NSENS; s++) {
                double dx = px - p[2 * s];
                double dy = py - p[2 * s + 1];

                if (dx * dx + dy * dy <= R2) {
                    covered++;
                    break;
                }
            }
        }
    }

    if (hit_out != NULL)
        *hit_out = covered;
    return -100.0 * covered / (GRID * GRID);
}

int main(void)
{
    int i, d, it, best_i, covered;
    double initial_cov, final_cov;

    srand(1);

    printf("PARTICLE SWARM OPTIMIZATION - SENSOR PLACEMENT\n");
    printf("----------------------------------------------\n");
    printf("Area : %.0f x %.0f m   Sensors : %d   Radius : %.0f m\n",
           AREA, AREA, NSENS, RAD);
    printf("Swarm : %d   Iterations : %d\n\n", SW, ITER);

    for (i = 0; i < SW; i++) {
        for (d = 0; d < DIM; d++) {
            pos[i][d] = rnd() * AREA;
            vel[i][d] = -5.0 + rnd() * 10.0;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = coverage(pos[i], NULL);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < DIM; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];
    coverage(gbest, &covered);
    initial_cov = -gbest_val;

    printf("Iteration   Best coverage\n");
    printf("-------------------------\n");
    printf("%9d   %12.2f%%\n", 0, initial_cov);

    for (it = 1; it <= ITER; it++) {
        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < DIM; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = W * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);
                pos[i][d] = clamp(pos[i][d] + vel[i][d], 0.0, AREA);
            }

            val = coverage(pos[i], NULL);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < DIM; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < DIM; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 10 == 0)
            printf("%9d   %12.2f%%\n", it, -gbest_val);
    }

    coverage(gbest, &covered);
    final_cov = -gbest_val;

    printf("\nOptimized sensor positions\n");
    printf("----------------------------------------------\n");
    for (i = 0; i < NSENS; i++)
        printf("  Sensor %d : (%6.2f, %6.2f)\n", i + 1,
               gbest[2 * i], gbest[2 * i + 1]);

    printf("\nCovered sample points : %d of %d\n", covered, GRID * GRID);
    printf("Coverage              : %.2f%%\n", final_cov);
    printf("Initial best coverage : %.2f%%\n", initial_cov);
    printf("Coverage improvement  : %+.2f percentage points\n",
           final_cov - initial_cov);

    return 0;
}










/* ============================================================
   PROBLEM 39
   Economic Load Dispatch using Particle Swarm Optimization
   ------------------------------------------------------------
   A power generation company operates five generators with
   different capacities and operating costs. It must generate a
   specified demand while minimizing the total generation cost.
   Develop a PSO system that represents each particle as the
   power output of the five generators, uses total cost as
   fitness, respects minimum and maximum capacities, meets the
   demand, and displays the optimal power distribution.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NGEN 5
#define SW 60
#define ITER 400

#define DEMAND 500.0
#define VMAX 30.0
#define W_START 0.90
#define W_END 0.40
#define C1 1.49
#define C2 1.49

/* cost = a*P^2 + b*P + c  (Rs per hour) */
double a[NGEN] = {0.0075, 0.0090, 0.0060, 0.0085, 0.0105};
double b[NGEN] = {8.0, 7.5, 9.0, 8.5, 7.0};
double c[NGEN] = {120.0, 150.0, 100.0, 180.0, 90.0};
double pmin[NGEN] = {20.0, 25.0, 15.0, 20.0, 30.0};
double pmax[NGEN] = {180.0, 150.0, 200.0, 160.0, 120.0};

double pos[SW][NGEN], vel[SW][NGEN];
double pbest[SW][NGEN], pbest_val[SW];
double gbest[NGEN], gbest_val;

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

double generation_cost(const double *p)
{
    double total = 0.0;
    int i;

    for (i = 0; i < NGEN; i++)
        total += a[i] * p[i] * p[i] + b[i] * p[i] + c[i];
    return total;
}

double evaluate(const double *p)
{
    double total = 0.0, diff;
    int i;

    for (i = 0; i < NGEN; i++)
        total += p[i];

    diff = total - DEMAND;
    return generation_cost(p) + 20.0 * diff * diff + 50.0 * fabs(diff);
}

int main(void)
{
    int i, d, it, best_i;
    double equal[NGEN], total_out = 0.0, total_cost = 0.0;

    srand(1);

    printf("PARTICLE SWARM OPTIMIZATION - ECONOMIC LOAD DISPATCH\n");
    printf("----------------------------------------------------\n");
    printf("Generators : %d   Demand : %.0f MW\n", NGEN, DEMAND);
    printf("Gen   Pmin    Pmax     a         b       c\n");
    for (i = 0; i < NGEN; i++)
        printf(" %d   %5.0f   %5.0f   %.4f   %5.1f   %6.1f\n",
               i + 1, pmin[i], pmax[i], a[i], b[i], c[i]);
    printf("Swarm : %d   Iterations : %d\n\n", SW, ITER);

    for (i = 0; i < SW; i++) {
        for (d = 0; d < NGEN; d++) {
            pos[i][d] = pmin[d] + rnd() * (pmax[d] - pmin[d]);
            vel[i][d] = -10.0 + rnd() * 20.0;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = evaluate(pos[i]);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < NGEN; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];

    printf("Iteration   Best fitness\n");
    printf("------------------------\n");
    printf("%9d   %12.2f\n", 0, gbest_val);

    for (it = 1; it <= ITER; it++) {
        double w = W_START - (W_START - W_END) * (it - 1) / (ITER - 1);

        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < NGEN; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = w * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);
                pos[i][d] = clamp(pos[i][d] + vel[i][d], pmin[d], pmax[d]);
            }

            val = evaluate(pos[i]);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < NGEN; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < NGEN; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 25 == 0)
            printf("%9d   %12.2f\n", it, gbest_val);
    }

    printf("\nOptimal generation schedule\n");
    printf("----------------------------------------------------\n");
    printf("Gen   Output (MW)   Limit (MW)      Cost (Rs/h)\n");
    for (i = 0; i < NGEN; i++) {
        double ci = a[i] * gbest[i] * gbest[i] + b[i] * gbest[i] + c[i];

        total_out += gbest[i];
        total_cost += ci;
        printf(" %d   %11.2f   %5.0f - %-5.0f   %12.2f\n",
               i + 1, gbest[i], pmin[i], pmax[i], ci);
    }

    printf("\nTotal generation : %.2f MW   (demand %.0f MW)\n",
           total_out, DEMAND);
    printf("Demand error     : %+.2f MW\n", total_out - DEMAND);
    printf("Total cost       : Rs %.2f per hour\n", total_cost);

    for (i = 0; i < NGEN; i++)
        equal[i] = DEMAND / NGEN;
    printf("\nComparison\n");
    printf("  Equal sharing (100 MW each) : Rs %.2f per hour\n",
           generation_cost(equal));
    printf("  PSO optimized dispatch      : Rs %.2f per hour\n",
           total_cost);
    printf("  Saving                      : Rs %.2f per hour (%.2f%%)\n",
           generation_cost(equal) - total_cost,
           100.0 * (generation_cost(equal) - total_cost) /
           generation_cost(equal));

    return 0;
}










/* ============================================================
   PROBLEM 40
   Production Allocation using Particle Swarm Optimization
   ------------------------------------------------------------
   A manufacturing company produces four products using three
   machines. Each machine has a limited operating capacity and
   each product needs a specific processing time per unit.
   Develop a PSO system that represents each particle as a
   production allocation, scores it with production cost and
   processing time, respects machine capacities, updates the
   particles, and reports the best production plan.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NPROD 4
#define NMACH 3
#define DIM (NPROD * NMACH)
#define SW 40
#define ITER 120

#define VMAX 0.25
#define W 0.72
#define C1 1.49
#define C2 1.49

double demand[NPROD] = {40.0, 30.0, 50.0, 20.0};

/* processing hours needed by one unit of each product */
double hours[NPROD][NMACH] = {
    {0.5, 0.7, 0.6},
    {0.8, 0.5, 0.9},
    {0.4, 0.6, 0.3},
    {1.0, 0.8, 0.7}
};

/* production cost per unit on each machine */
double unit_cost[NPROD][NMACH] = {
    {12.0, 14.0, 11.0},
    {18.0, 16.0, 20.0},
    {9.0, 10.0, 8.0},
    {25.0, 22.0, 24.0}
};

double cap[NMACH] = {45.0, 45.0, 32.0};   /* machine hours available */

double pos[SW][DIM], vel[SW][DIM];
double pbest[SW][DIM], pbest_val[SW];
double gbest[DIM], gbest_val;

double rnd(void)
{
    return rand() / (double)RAND_MAX;
}

double clamp(double v, double lo, double hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

/* The particle stores a weight for every product-machine pair.
   Weights are normalised per product, so the demanded quantity
   of each product is always produced exactly.                   */
void decode(const double *p, double q[NPROD][NMACH])
{
    int pr, m;

    for (pr = 0; pr < NPROD; pr++) {
        double sum = 0.0;

        for (m = 0; m < NMACH; m++)
            sum += p[pr * NMACH + m];
        for (m = 0; m < NMACH; m++)
            q[pr][m] = demand[pr] * p[pr * NMACH + m] / sum;
    }
}

double evaluate(const double *p, double *load_out, double *cost_out)
{
    double q[NPROD][NMACH], load[NMACH];
    double cost = 0.0, max_load = 0.0, excess = 0.0;
    int pr, m;

    decode(p, q);

    for (m = 0; m < NMACH; m++)
        load[m] = 0.0;

    for (pr = 0; pr < NPROD; pr++)
        for (m = 0; m < NMACH; m++) {
            load[m] += hours[pr][m] * q[pr][m];
            cost += unit_cost[pr][m] * q[pr][m];
        }

    for (m = 0; m < NMACH; m++) {
        if (load[m] > max_load)
            max_load = load[m];
        if (load[m] > cap[m])
            excess += load[m] - cap[m];
    }

    if (load_out != NULL)
        for (m = 0; m < NMACH; m++)
            load_out[m] = load[m];
    if (cost_out != NULL)
        *cost_out = cost;

    /* production cost + processing time + capacity penalty */
    return cost + 0.6 * max_load + 250.0 * excess + 50.0 * excess * excess;
}

void equal_split(double q[NPROD][NMACH])
{
    int pr, m;

    for (pr = 0; pr < NPROD; pr++)
        for (m = 0; m < NMACH; m++)
            q[pr][m] = demand[pr] / NMACH;
}

int main(void)
{
    int i, d, it, best_i, pr, m;
    double q[NPROD][NMACH], load[NMACH], cost;
    double eq_load[NMACH], eq_cost, eq_fit, eq_excess = 0.0;

    srand(1);

    printf("PARTICLE SWARM OPTIMIZATION - PRODUCTION ALLOCATION\n");
    printf("---------------------------------------------------\n");
    printf("Products : %d   Machines : %d\n", NPROD, NMACH);
    printf("Demand (units) : ");
    for (pr = 0; pr < NPROD; pr++)
        printf("P%d=%g ", pr + 1, demand[pr]);
    printf("\nMachine capacity (hours) : ");
    for (m = 0; m < NMACH; m++)
        printf("M%d=%.0f ", m + 1, cap[m]);
    printf("\nSwarm : %d   Iterations : %d\n\n", SW, ITER);

    equal_split(q);
    eq_cost = 0.0;
    for (m = 0; m < NMACH; m++)
        eq_load[m] = 0.0;
    for (pr = 0; pr < NPROD; pr++)
        for (m = 0; m < NMACH; m++) {
            eq_load[m] += hours[pr][m] * q[pr][m];
            eq_cost += unit_cost[pr][m] * q[pr][m];
        }
    eq_fit = eq_cost;
    for (m = 0; m < NMACH; m++)
        if (eq_load[m] > cap[m])
            eq_excess += eq_load[m] - cap[m];
    {
        double maxl = 0.0;

        for (m = 0; m < NMACH; m++)
            if (eq_load[m] > maxl)
                maxl = eq_load[m];
        eq_fit = eq_cost + 0.6 * maxl + 250.0 * eq_excess +
                 50.0 * eq_excess * eq_excess;
    }

    for (i = 0; i < SW; i++) {
        for (d = 0; d < DIM; d++) {
            pos[i][d] = 0.05 + rnd() * 0.95;
            vel[i][d] = -0.1 + rnd() * 0.2;
            pbest[i][d] = pos[i][d];
        }
        pbest_val[i] = evaluate(pos[i], NULL, NULL);
    }

    best_i = 0;
    for (i = 1; i < SW; i++)
        if (pbest_val[i] < pbest_val[best_i])
            best_i = i;

    for (d = 0; d < DIM; d++)
        gbest[d] = pbest[best_i][d];
    gbest_val = pbest_val[best_i];

    printf("Iteration   Best fitness\n");
    printf("------------------------\n");
    printf("%9d   %12.2f\n", 0, gbest_val);

    for (it = 1; it <= ITER; it++) {
        for (i = 0; i < SW; i++) {
            double val;

            for (d = 0; d < DIM; d++) {
                double r1 = rnd();
                double r2 = rnd();

                vel[i][d] = W * vel[i][d] +
                            C1 * r1 * (pbest[i][d] - pos[i][d]) +
                            C2 * r2 * (gbest[d] - pos[i][d]);
                vel[i][d] = clamp(vel[i][d], -VMAX, VMAX);
                pos[i][d] = clamp(pos[i][d] + vel[i][d], 0.01, 1.0);
            }

            val = evaluate(pos[i], NULL, NULL);

            if (val < pbest_val[i]) {
                pbest_val[i] = val;
                for (d = 0; d < DIM; d++)
                    pbest[i][d] = pos[i][d];
            }
            if (val < gbest_val) {
                gbest_val = val;
                for (d = 0; d < DIM; d++)
                    gbest[d] = pos[i][d];
            }
        }

        if (it % 20 == 0)
            printf("%9d   %12.2f\n", it, gbest_val);
    }

    evaluate(gbest, load, &cost);
    decode(gbest, q);

    printf("\nOptimized production plan (units per machine)\n");
    printf("---------------------------------------------------\n");
    printf("Product   Demand     M1       M2       M3\n");
    for (pr = 0; pr < NPROD; pr++) {
        printf("  P%d      %6.1f   %6.2f   %6.2f   %6.2f\n", pr + 1,
               demand[pr], q[pr][0], q[pr][1], q[pr][2]);
    }

    printf("\nMachine load\n");
    printf("---------------------------------------------------\n");
    for (m = 0; m < NMACH; m++)
        printf("  M%d : %6.2f hours of %5.1f   (%5.1f%% used)%s\n",
               m + 1, load[m], cap[m], 100.0 * load[m] / cap[m],
               load[m] > cap[m] + 0.001 ? "  OVER CAPACITY" : "");

    printf("\nTotal production cost   : %.2f\n", cost);
    {
        double makespan = 0.0;

        for (m = 0; m < NMACH; m++)
            if (load[m] > makespan)
                makespan = load[m];
        printf("Makespan (largest load) : %.2f hours\n", makespan);
    }
    printf("Objective value         : %.2f\n", gbest_val);

    printf("\nComparison\n");
    printf("  Equal split : cost %.2f, fitness %.2f\n", eq_cost, eq_fit);
    printf("  PSO plan    : cost %.2f, fitness %.2f\n", cost, gbest_val);
    printf("  Cost saving : %.2f (%.2f%%)\n", eq_cost - cost,
           100.0 * (eq_cost - cost) / eq_cost);

    return 0;
}
