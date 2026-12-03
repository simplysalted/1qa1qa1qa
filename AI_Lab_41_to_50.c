/* ============================================================
   AI LAB - PRACTICE PROBLEMS
   File : AI_Lab_41_to_50.c
   Note : Every problem below is a complete, independent C
          program. Copy one problem (its header comment plus the
          code) into a new file and compile it directly.
   ============================================================ */

/* ============================================================
   PROBLEM 41
   PSO for Energy-Efficient Water Distribution
   ------------------------------------------------------------
   A municipality supplies water to five residential areas
   through a network of pipelines and pumps. Each area has a
   different water demand, and pumping water incurs energy
   costs. Develop a PSO-based optimization system to minimize
   pumping energy while satisfying the water demand of all
   residential areas.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREAS      5
#define PARTICLES  30
#define ITERATIONS 100
#define DIM        AREAS

/* water demand of each residential area (cubic metres/hour) */
double demand[AREAS] = {30.0, 45.0, 25.0, 40.0, 35.0};

/* capacity of the cheap main pipe and the costly booster pipe */
double main_cap[AREAS]  = {20.0, 25.0, 30.0, 15.0, 20.0};
double boost_cap[AREAS] = {15.0, 30.0, 10.0, 30.0, 25.0};

/* pumping energy model: E = a * q^2 + b * q for every pipe */
double main_a[AREAS]  = {0.020, 0.018, 0.022, 0.025, 0.019};
double main_b[AREAS]  = {1.00, 1.20, 0.90, 1.10, 1.00};
double boost_a[AREAS] = {0.050, 0.045, 0.055, 0.048, 0.052};
double boost_b[AREAS] = {2.20, 2.00, 2.40, 2.10, 2.30};

double pos[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest[PARTICLES][DIM];
double pbest_val[PARTICLES];
double gbest[DIM];
double gbest_val;

/* x[i] is the flow sent to area i through the cheap main pipe.
   The rest of the demand is supplied by the booster pipe. */
double fitness(const double *x)
{
    int i;
    double energy = 0.0, penalty = 0.0;

    for (i = 0; i < AREAS; i++) {
        double qm = x[i];
        double qb = demand[i] - qm;

        if (qm > main_cap[i]) {
            penalty += 500.0 * (qm - main_cap[i]) * (qm - main_cap[i]);
            qm = main_cap[i];
        }
        if (qm < 0.0) {
            penalty += 500.0 * qm * qm;
            qm = 0.0;
        }
        if (qb < 0.0)
            penalty += 500.0 * qb * qb;
        if (qb > boost_cap[i])
            penalty += 500.0 * (qb - boost_cap[i]) * (qb - boost_cap[i]);

        energy += main_a[i] * qm * qm + main_b[i] * qm;
        if (qb > 0.0)
            energy += boost_a[i] * qb * qb + boost_b[i] * qb;
    }
    return energy + penalty;
}

/* move a solution back inside the feasible flow bounds */
void repair(double *x)
{
    int i;

    for (i = 0; i < AREAS; i++) {
        double low = demand[i] - boost_cap[i];

        if (low < 0.0)
            low = 0.0;
        if (x[i] < low)
            x[i] = low;
        if (x[i] > main_cap[i])
            x[i] = main_cap[i];
    }
}

int main(void)
{
    int p, d, i, it;
    double init_best, total_energy;

    srand(1);
    gbest_val = 1e18;

    for (p = 0; p < PARTICLES; p++) {
        for (d = 0; d < DIM; d++) {
            pos[p][d] = ((double)rand() / RAND_MAX) * main_cap[d];
            vel[p][d] = ((double)rand() / RAND_MAX - 0.5) * 0.2 * main_cap[d];
            pbest[p][d] = pos[p][d];
        }
        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] < gbest_val) {
            gbest_val = pbest_val[p];
            for (d = 0; d < DIM; d++)
                gbest[d] = pos[p][d];
        }
    }
    repair(gbest);
    gbest_val = fitness(gbest);
    init_best = gbest_val;

    printf("PSO - ENERGY EFFICIENT WATER DISTRIBUTION\n");
    printf("-----------------------------------------\n");
    printf("Particles : %d   Iterations : %d\n\n", PARTICLES, ITERATIONS);
    printf("Iteration   Best pumping energy\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            for (d = 0; d < DIM; d++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;
                double vmax = 0.25 * main_cap[d];

                vel[p][d] = 0.72 * vel[p][d]
                          + 1.6 * r1 * (pbest[p][d] - pos[p][d])
                          + 1.6 * r2 * (gbest[d] - pos[p][d]);
                if (vel[p][d] > vmax)
                    vel[p][d] = vmax;
                if (vel[p][d] < -vmax)
                    vel[p][d] = -vmax;

                pos[p][d] += vel[p][d];
                if (pos[p][d] < 0.0)
                    pos[p][d] = 0.0;
                if (pos[p][d] > main_cap[d])
                    pos[p][d] = main_cap[d];
            }

            {
                double e = fitness(pos[p]);

                if (e < pbest_val[p]) {
                    pbest_val[p] = e;
                    for (d = 0; d < DIM; d++)
                        pbest[p][d] = pos[p][d];
                    if (e < gbest_val) {
                        gbest_val = e;
                        for (d = 0; d < DIM; d++)
                            gbest[d] = pos[p][d];
                    }
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %18.3f\n", it, gbest_val);
    }

    /* repair any tiny constraint violation left by the swarm */
    repair(gbest);
    gbest_val = fitness(gbest);

    printf("\nOptimized water distribution\n");
    printf("Area  Demand  Main pipe  Booster pipe   Energy\n");
    total_energy = 0.0;
    for (i = 0; i < AREAS; i++) {
        double qm = gbest[i];
        double qb = demand[i] - qm;
        double e = main_a[i] * qm * qm + main_b[i] * qm
                 + boost_a[i] * qb * qb + boost_b[i] * qb;

        total_energy += e;
        printf("%4d  %6.1f  %9.2f  %12.2f  %7.2f\n",
               i + 1, demand[i], qm, qb, e);
    }

    printf("\nInitial best energy : %.2f\n", init_best);
    printf("Optimized energy    : %.2f\n", total_energy);
    printf("Energy saved        : %.2f (%.1f%%)\n",
           init_best - total_energy,
           100.0 * (init_best - total_energy) / init_best);

    return 0;
}










/* ============================================================
   PROBLEM 42
   PSO for Optimal Solar Panel Tilt Angle
   ------------------------------------------------------------
   A solar power plant wants to maximize electricity generation
   by selecting suitable tilt angles for its solar panels.
   Develop a PSO-based optimization system to determine the
   optimal tilt angle under specified sunlight conditions.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PARTICLES  25
#define ITERATIONS 120
#define DIM        1
#define PI         3.14159265358979323846
#define LATITUDE   28.6      /* degrees north */
#define DAY         80       /* 21 March, equinox */

double pos[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest[PARTICLES][DIM];
double pbest_val[PARTICLES];
double gbest[DIM];
double gbest_val;

/* Daily energy falling on a panel tilted by tilt_deg degrees
   and facing the equator (south in the northern hemisphere). */
double panel_energy(double tilt_deg)
{
    double decl = 23.45 * sin(2.0 * PI * (284.0 + DAY) / 365.0);
    double lat = LATITUDE * PI / 180.0;
    double beta = tilt_deg * PI / 180.0;
    double delta = decl * PI / 180.0;
    double total = 0.0;
    int h;

    for (h = 5; h <= 19; h++) {
        double hour_angle = 15.0 * (h - 12) * PI / 180.0;
        double sin_alt = sin(lat) * sin(delta)
                       + cos(lat) * cos(delta) * cos(hour_angle);
        double cos_inc;

        if (sin_alt <= 0.0)
            continue;

        cos_inc = sin(delta) * sin(lat - beta)
                + cos(delta) * cos(lat - beta) * cos(hour_angle);
        if (cos_inc < 0.0)
            cos_inc = 0.0;

        /* direct beam plus a small diffuse component */
        total += 1000.0 * cos_inc + 120.0 * sin_alt;
    }
    return total;
}

double fitness(const double *x)
{
    return -panel_energy(x[0]);
}

int main(void)
{
    int p, it;
    double init_angle = 0.0, init_energy = 0.0;

    srand(1);
    gbest_val = 1e18;

    for (p = 0; p < PARTICLES; p++) {
        pos[p][0] = ((double)rand() / RAND_MAX) * 90.0;
        vel[p][0] = ((double)rand() / RAND_MAX - 0.5) * 10.0;
        pbest[p][0] = pos[p][0];
        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] < gbest_val) {
            gbest_val = pbest_val[p];
            gbest[0] = pos[p][0];
        }
    }

    /* compare with a typical fixed installation angle of 15 degrees */
    init_angle = 15.0;
    init_energy = panel_energy(init_angle);

    printf("PSO - SOLAR PANEL TILT ANGLE OPTIMIZATION\n");
    printf("-----------------------------------------\n");
    printf("Latitude %.1f N, day %d, %d particles\n\n",
           LATITUDE, DAY, PARTICLES);
    printf("Iteration   Best tilt   Daily energy\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            double r1 = (double)rand() / RAND_MAX;
            double r2 = (double)rand() / RAND_MAX;
            double e;

            vel[p][0] = 0.70 * vel[p][0]
                      + 1.55 * r1 * (pbest[p][0] - pos[p][0])
                      + 1.55 * r2 * (gbest[0] - pos[p][0]);
            if (vel[p][0] > 8.0)
                vel[p][0] = 8.0;
            if (vel[p][0] < -8.0)
                vel[p][0] = -8.0;

            pos[p][0] += vel[p][0];
            if (pos[p][0] < 0.0)
                pos[p][0] = 0.0;
            if (pos[p][0] > 90.0)
                pos[p][0] = 90.0;

            e = fitness(pos[p]);
            if (e < pbest_val[p]) {
                pbest_val[p] = e;
                pbest[p][0] = pos[p][0];
                if (e < gbest_val) {
                    gbest_val = e;
                    gbest[0] = pos[p][0];
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %9.2f   %11.1f\n",
                   it, gbest[0], panel_energy(gbest[0]));
    }

    printf("\nInitial tilt angle  : %.2f degrees (reference)\n", init_angle);
    printf("Initial daily energy: %.1f Wh/m2\n", init_energy);
    printf("Optimal tilt angle  : %.2f degrees\n", gbest[0]);
    printf("Maximum daily energy: %.1f Wh/m2\n", panel_energy(gbest[0]));
    printf("Improvement         : %.1f%%\n",
           100.0 * (panel_energy(gbest[0]) - init_energy) / init_energy);

    return 0;
}










/* ============================================================
   PROBLEM 43
   PSO for Neural Network Hyperparameter Tuning
   ------------------------------------------------------------
   A researcher wants to improve the classification accuracy of
   a neural network by optimizing its hyperparameters. The
   parameters are learning rate, number of hidden neurons, batch
   size and number of hidden layers. Develop a PSO-based
   hyperparameter optimization system.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PARTICLES  30
#define ITERATIONS 100
#define DIM        4

/* order: log10(learning rate), neurons, log2(batch), layers */
double lo[DIM] = {-4.0, 8.0, 4.0, 1.0};
double hi[DIM] = {-1.0, 256.0, 8.0, 4.0};

double pos[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest[PARTICLES][DIM];
double pbest_val[PARTICLES];
double gbest[DIM];
double gbest_val;

/* Surrogate validation loss of the trained network. The model
   is smooth in the learning rate and quadratic around good
   values of the discrete parameters. */
double validation_loss(const double *x)
{
    double lr = pow(10.0, x[0]);
    int neurons = (int)(x[1] + 0.5);
    int batch = (int)(pow(2.0, floor(x[2] + 0.5)));
    int layers = (int)(x[3] + 0.5);
    double t = log10(lr);
    double loss;

    loss = 1.70 * (t + 2.40) * (t + 2.40)
         + 0.80 * pow((neurons - 96.0) / 96.0, 2.0)
         + 0.45 * pow((batch - 64.0) / 64.0, 2.0)
         + 0.30 * pow(layers - 2.0, 2.0)
         + 0.12 * ((neurons / 64.0) - 1.0) * ((batch / 64.0) - 1.0)
         + 0.35;

    if (loss < 0.05)
        loss = 0.05;
    return loss;
}

double accuracy_from_loss(double loss)
{
    double acc = 100.0 - 12.0 * loss;

    if (acc < 0.0)
        acc = 0.0;
    if (acc > 100.0)
        acc = 100.0;
    return acc;
}

double fitness(const double *x)
{
    return validation_loss(x);
}

int main(void)
{
    int p, d, it;
    double default_x[DIM] = {-2.0, 32.0, 5.0, 2.0};
    double default_loss = validation_loss(default_x);

    srand(1);
    gbest_val = 1e18;

    for (p = 0; p < PARTICLES; p++) {
        for (d = 0; d < DIM; d++) {
            pos[p][d] = lo[d] + ((double)rand() / RAND_MAX) * (hi[d] - lo[d]);
            vel[p][d] = ((double)rand() / RAND_MAX - 0.5)
                      * 0.2 * (hi[d] - lo[d]);
            pbest[p][d] = pos[p][d];
        }
        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] < gbest_val) {
            gbest_val = pbest_val[p];
            for (d = 0; d < DIM; d++)
                gbest[d] = pos[p][d];
        }
    }

    printf("PSO - NEURAL NETWORK HYPERPARAMETER TUNING\n");
    printf("------------------------------------------\n");
    printf("Default : lr=0.0100 neurons=32 batch=32 layers=2\n");
    printf("Default validation loss : %.4f\n", default_loss);
    printf("Default accuracy        : %.2f%%\n\n",
           accuracy_from_loss(default_loss));
    printf("Iteration   Best loss   Accuracy\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            for (d = 0; d < DIM; d++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;
                double vmax = 0.20 * (hi[d] - lo[d]);

                vel[p][d] = 0.70 * vel[p][d]
                          + 1.55 * r1 * (pbest[p][d] - pos[p][d])
                          + 1.55 * r2 * (gbest[d] - pos[p][d]);
                if (vel[p][d] > vmax)
                    vel[p][d] = vmax;
                if (vel[p][d] < -vmax)
                    vel[p][d] = -vmax;

                pos[p][d] += vel[p][d];
                if (pos[p][d] < lo[d])
                    pos[p][d] = lo[d];
                if (pos[p][d] > hi[d])
                    pos[p][d] = hi[d];
            }

            {
                double e = fitness(pos[p]);

                if (e < pbest_val[p]) {
                    pbest_val[p] = e;
                    for (d = 0; d < DIM; d++)
                        pbest[p][d] = pos[p][d];
                    if (e < gbest_val) {
                        gbest_val = e;
                        for (d = 0; d < DIM; d++)
                            gbest[d] = pos[p][d];
                    }
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %9.4f   %7.2f%%\n",
                   it, gbest_val, accuracy_from_loss(gbest_val));
    }

    printf("\nOptimized hyperparameters\n");
    printf("  Learning rate : %.5f\n", pow(10.0, gbest[0]));
    printf("  Hidden neurons: %d\n", (int)(gbest[1] + 0.5));
    printf("  Batch size    : %d\n",
           (int)(pow(2.0, floor(gbest[2] + 0.5))));
    printf("  Hidden layers : %d\n", (int)(gbest[3] + 0.5));
    printf("  Validation loss : %.4f\n", gbest_val);
    printf("  Accuracy        : %.2f%%\n", accuracy_from_loss(gbest_val));
    printf("  Accuracy gain   : %.2f points\n",
           accuracy_from_loss(gbest_val) - accuracy_from_loss(default_loss));

    return 0;
}










/* ============================================================
   PROBLEM 44
   Binary PSO for Feature Selection
   ------------------------------------------------------------
   A machine learning dataset contains 20 features. Some
   features are irrelevant or redundant, which can reduce model
   efficiency. Develop a PSO-based feature selection system
   using a binary vector of length 20 to identify the most
   useful subset of features.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define FEATURES   20
#define PARTICLES  30
#define ITERATIONS 80
#define DIM        FEATURES

/* usefulness of every feature in the synthetic dataset */
double relevance[FEATURES] = {
    0.90, 0.80, 0.70, 0.00, 0.60, 0.75, 0.00, 0.50, 0.85, 0.40,
    0.00, 0.65, 0.55, 0.00, 0.45, 0.70, 0.00, 0.60, 0.30, 0.50
};

/* pairs of features that carry the same information */
int redundant[4][2] = {{0, 8}, {2, 7}, {4, 18}, {11, 17}};

int pos[PARTICLES][DIM];
int pbest[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest_val[PARTICLES];
int gbest[DIM];
double gbest_val;

/* Estimated classification accuracy of a feature subset. */
double accuracy(const int *sel)
{
    int i, count = 0;
    double acc = 60.0;

    for (i = 0; i < FEATURES; i++) {
        if (sel[i]) {
            acc += 4.0 * relevance[i];
            count++;
        }
    }
    for (i = 0; i < 4; i++)
        if (sel[redundant[i][0]] && sel[redundant[i][1]])
            acc -= 4.0;

    acc -= 1.0 * count;         /* cost of using more features */
    if (count == 0)
        return 0.0;
    if (acc > 99.0)
        acc = 99.0;
    if (acc < 0.0)
        acc = 0.0;
    return acc;
}

double fitness(const int *sel)
{
    return accuracy(sel);
}

int count_selected(const int *sel)
{
    int i, n = 0;

    for (i = 0; i < FEATURES; i++)
        if (sel[i])
            n++;
    return n;
}

int main(void)
{
    int p, d, it;
    int all_features[DIM];
    double all_acc;

    srand(1);
    gbest_val = -1.0;

    for (d = 0; d < DIM; d++)
        all_features[d] = 1;
    all_acc = accuracy(all_features);

    for (p = 0; p < PARTICLES; p++) {
        for (d = 0; d < DIM; d++) {
            pos[p][d] = (rand() % 2);
            vel[p][d] = ((double)rand() / RAND_MAX - 0.5) * 2.0;
            pbest[p][d] = pos[p][d];
        }
        if (count_selected(pos[p]) == 0)
            pos[p][rand() % FEATURES] = 1;
        for (d = 0; d < DIM; d++)
            pbest[p][d] = pos[p][d];

        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] > gbest_val) {
            gbest_val = pbest_val[p];
            for (d = 0; d < DIM; d++)
                gbest[d] = pos[p][d];
        }
    }

    printf("BINARY PSO - FEATURE SELECTION\n");
    printf("------------------------------\n");
    printf("Features : %d   Particles : %d   Iterations : %d\n\n",
           FEATURES, PARTICLES, ITERATIONS);
    printf("Iteration   Best accuracy   Features used\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            for (d = 0; d < DIM; d++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;
                double sig;

                vel[p][d] = 0.72 * vel[p][d]
                          + 1.5 * r1 * (pbest[p][d] - pos[p][d])
                          + 1.5 * r2 * (gbest[d] - pos[p][d]);
                if (vel[p][d] > 4.0)
                    vel[p][d] = 4.0;
                if (vel[p][d] < -4.0)
                    vel[p][d] = -4.0;

                sig = 1.0 / (1.0 + exp(-vel[p][d]));
                pos[p][d] = ((double)rand() / RAND_MAX < sig) ? 1 : 0;
            }

            if (count_selected(pos[p]) == 0)
                pos[p][rand() % FEATURES] = 1;

            {
                double e = fitness(pos[p]);

                if (e > pbest_val[p]) {
                    pbest_val[p] = e;
                    for (d = 0; d < DIM; d++)
                        pbest[p][d] = pos[p][d];
                    if (e > gbest_val) {
                        gbest_val = e;
                        for (d = 0; d < DIM; d++)
                            gbest[d] = pos[p][d];
                    }
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %11.2f%%   %11d\n",
                   it, gbest_val, count_selected(gbest));
    }

    printf("\nAll features (%d) accuracy : %.2f%%\n",
           FEATURES, all_acc);
    printf("Selected features (%d)      : ", count_selected(gbest));
    for (d = 0; d < DIM; d++)
        if (gbest[d])
            printf("F%d ", d + 1);
    printf("\nSelected subset accuracy   : %.2f%%\n", gbest_val);
    printf("Accuracy improvement       : %+.2f points\n",
           gbest_val - all_acc);

    return 0;
}










/* ============================================================
   PROBLEM 45
   PSO for Network Routing
   ------------------------------------------------------------
   A computer network consists of 10 routers interconnected
   through communication links. Each link has a different
   transmission cost and delay. Develop a PSO-based optimization
   system to find an efficient path between a source router and
   a destination router.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N          10
#define PARTICLES  30
#define ITERATIONS 100
#define DIM        N

/* transmission cost, 0 means that no link exists */
int cost[N][N] = {
    {0, 4, 8, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 2, 6, 9, 0, 0, 0, 0, 0},
    {8, 2, 0, 3, 7, 8, 0, 0, 0, 0},
    {0, 6, 3, 0, 2, 5, 0, 0, 0, 0},
    {0, 9, 7, 2, 0, 3, 6, 0, 0, 0},
    {0, 0, 8, 5, 3, 0, 2, 4, 0, 0},
    {0, 0, 0, 0, 6, 2, 0, 3, 5, 0},
    {0, 0, 0, 0, 0, 4, 3, 0, 2, 6},
    {0, 0, 0, 0, 0, 0, 5, 2, 0, 3},
    {0, 0, 0, 0, 0, 0, 0, 6, 3, 0}
};

/* link delay in milliseconds */
int delay[N][N] = {
    {0, 2, 3, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 1, 2, 4, 0, 0, 0, 0, 0},
    {3, 1, 0, 2, 4, 3, 0, 0, 0, 0},
    {0, 2, 2, 0, 1, 2, 0, 0, 0, 0},
    {0, 4, 4, 1, 0, 1, 3, 0, 0, 0},
    {0, 0, 3, 2, 1, 0, 1, 2, 0, 0},
    {0, 0, 0, 0, 3, 1, 0, 1, 2, 0},
    {0, 0, 0, 0, 0, 2, 1, 0, 1, 3},
    {0, 0, 0, 0, 0, 0, 2, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 3, 1, 0}
};

double pos[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest[PARTICLES][DIM];
double pbest_val[PARTICLES];
double gbest[DIM];
double gbest_val;

/* A particle stores one priority per router. Dijkstra is run
   on link weights adjusted by the priority of the far node,
   so every decoded path is a valid connected route. */
void decode(const double *x, int *path, int *len,
            int *total_cost, int *total_delay)
{
    double dist[N];
    int prev[N], done[N];
    int i, v, u, count;

    for (i = 0; i < N; i++) {
        dist[i] = 1e18;
        prev[i] = -1;
        done[i] = 0;
    }
    dist[0] = 0.0;

    for (count = 0; count < N; count++) {
        double best = 1e18;

        u = -1;
        for (i = 0; i < N; i++)
            if (!done[i] && dist[i] < best) {
                best = dist[i];
                u = i;
            }
        if (u == -1)
            break;
        done[u] = 1;

        for (v = 0; v < N; v++) {
            if (cost[u][v] > 0 && !done[v]) {
                double w = cost[u][v] * (2.0 - 1.5 * x[v]);

                if (w < 0.05)
                    w = 0.05;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                }
            }
        }
    }

    *len = 0;
    u = N - 1;
    while (u != -1 && *len < N) {
        path[(*len)++] = u;
        u = prev[u];
    }
    for (i = 0; i < *len / 2; i++) {
        int tmp = path[i];

        path[i] = path[*len - 1 - i];
        path[*len - 1 - i] = tmp;
    }

    *total_cost = 0;
    *total_delay = 0;
    for (i = 0; i + 1 < *len; i++) {
        *total_cost += cost[path[i]][path[i + 1]];
        *total_delay += delay[path[i]][path[i + 1]];
    }
}

double fitness(const double *x)
{
    int path[N], len, c, d;

    decode(x, path, &len, &c, &d);
    if (len < 2 || path[0] != 0 || path[len - 1] != N - 1)
        return 1e9;
    return c + 0.4 * d;
}

int main(void)
{
    int p, d, i, it;
    int path[N], len, c, dl;

    srand(1);
    gbest_val = 1e18;

    for (p = 0; p < PARTICLES; p++) {
        for (d = 0; d < DIM; d++) {
            pos[p][d] = (double)rand() / RAND_MAX;
            vel[p][d] = ((double)rand() / RAND_MAX - 0.5) * 0.4;
            pbest[p][d] = pos[p][d];
        }
        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] < gbest_val) {
            gbest_val = pbest_val[p];
            for (d = 0; d < DIM; d++)
                gbest[d] = pos[p][d];
        }
    }

    printf("PSO - NETWORK ROUTING\n");
    printf("---------------------\n");
    printf("Routers : %d   Particles : %d   Iterations : %d\n\n",
           N, PARTICLES, ITERATIONS);
    printf("Iteration   Best route score\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            for (d = 0; d < DIM; d++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;

                vel[p][d] = 0.70 * vel[p][d]
                          + 1.5 * r1 * (pbest[p][d] - pos[p][d])
                          + 1.5 * r2 * (gbest[d] - pos[p][d]);
                if (vel[p][d] > 0.30)
                    vel[p][d] = 0.30;
                if (vel[p][d] < -0.30)
                    vel[p][d] = -0.30;

                pos[p][d] += vel[p][d];
                if (pos[p][d] < 0.0)
                    pos[p][d] = 0.0;
                if (pos[p][d] > 1.0)
                    pos[p][d] = 1.0;
            }

            {
                double e = fitness(pos[p]);

                if (e < pbest_val[p]) {
                    pbest_val[p] = e;
                    for (d = 0; d < DIM; d++)
                        pbest[p][d] = pos[p][d];
                    if (e < gbest_val) {
                        gbest_val = e;
                        for (d = 0; d < DIM; d++)
                            gbest[d] = pos[p][d];
                    }
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %17.2f\n", it, gbest_val);
    }

    decode(gbest, path, &len, &c, &dl);

    printf("\nBest routing path\n  ");
    for (i = 0; i < len; i++) {
        printf("R%d", path[i]);
        if (i + 1 < len)
            printf(" -> ");
    }
    printf("\nTotal transmission cost : %d\n", c);
    printf("Total link delay        : %d ms\n", dl);
    printf("Combined objective      : %.2f\n", c + 0.4 * dl);

    return 0;
}










/* ============================================================
   PROBLEM 46
   PSO for Image Threshold Segmentation
   ------------------------------------------------------------
   A medical imaging application needs to segment an image into
   different regions based on pixel intensity. Develop a
   PSO-based image segmentation system to identify optimal
   intensity thresholds using Otsu's between-class variance.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMG        16
#define K          3
#define PARTICLES  25
#define ITERATIONS 80
#define DIM        K

int image[IMG][IMG];
long hist[256];
double pos[PARTICLES][DIM];
double vel[PARTICLES][DIM];
double pbest[PARTICLES][DIM];
double pbest_val[PARTICLES];
double gbest[DIM];
double gbest_val;

void sort_thresholds(double *t)
{
    int i, j;

    for (i = 1; i < K; i++)
        for (j = i; j > 0 && t[j] < t[j - 1]; j--) {
            double tmp = t[j];

            t[j] = t[j - 1];
            t[j - 1] = tmp;
        }
}

/* Otsu's between-class variance for K thresholds. */
double otsu_variance(const double *x)
{
    int t[K], bound[K + 2];
    double w[K + 1], sum[K + 1], mu[K + 1];
    double total = (double)(IMG * IMG);
    double mu_total = 0.0, sigma = 0.0;
    int i, k;

    for (k = 0; k < K; k++) {
        t[k] = (int)(x[k] + 0.5);
        if (t[k] < 0)
            t[k] = 0;
        if (t[k] > 255)
            t[k] = 255;
    }
    for (k = 1; k < K; k++)
        if (t[k] <= t[k - 1])
            t[k] = t[k - 1] + 1;
    if (t[K - 1] > 255)
        t[K - 1] = 255;

    bound[0] = -1;
    for (k = 0; k < K; k++)
        bound[k + 1] = t[k];
    bound[K + 1] = 255;

    for (i = 0; i < 256; i++)
        mu_total += i * hist[i];
    mu_total /= total;

    for (k = 0; k <= K; k++) {
        int lo = bound[k] + 1;
        int hi = bound[k + 1];

        w[k] = 0.0;
        sum[k] = 0.0;
        for (i = lo; i <= hi; i++) {
            w[k] += hist[i];
            sum[k] += i * hist[i];
        }
        w[k] /= total;
        if (w[k] > 0.0) {
            mu[k] = sum[k] / (w[k] * total);
            sigma += w[k] * (mu[k] - mu_total) * (mu[k] - mu_total);
        } else {
            mu[k] = 0.0;
        }
    }
    return sigma;
}

double fitness(const double *x)
{
    return -otsu_variance(x);
}

int segment_of(int value, const double *t)
{
    int k, s = 0;

    for (k = 0; k < K; k++)
        if (value > t[k])
            s++;
    return s;
}

int main(void)
{
    int r, c, p, d, it, k;
    const char *ramp = " .:-=+*#%@";
    int th[K];

    srand(1);
    gbest_val = 1e18;

    /* Build a 16 x 16 test image with four noisy intensity bands. */
    for (r = 0; r < IMG; r++) {
        for (c = 0; c < IMG; c++) {
            int band = r / 4;
            int base = 30 + band * 60;
            int noise = rand() % 21 - 10;
            int value = base + noise;

            if (value < 0)
                value = 0;
            if (value > 255)
                value = 255;
            image[r][c] = value;
            hist[value]++;
        }
    }

    for (p = 0; p < PARTICLES; p++) {
        for (d = 0; d < DIM; d++) {
            pos[p][d] = ((double)rand() / RAND_MAX) * 255.0;
            vel[p][d] = ((double)rand() / RAND_MAX - 0.5) * 40.0;
        }
        sort_thresholds(pos[p]);
        for (d = 0; d < DIM; d++)
            pbest[p][d] = pos[p][d];
        pbest_val[p] = fitness(pos[p]);
        if (pbest_val[p] < gbest_val) {
            gbest_val = pbest_val[p];
            for (d = 0; d < DIM; d++)
                gbest[d] = pos[p][d];
        }
    }

    printf("PSO - IMAGE SEGMENTATION (OTSU, %d THRESHOLDS)\n", K);
    printf("----------------------------------------------\n");
    printf("Image %dx%d   Particles : %d   Iterations : %d\n\n",
           IMG, IMG, PARTICLES, ITERATIONS);
    printf("Iteration   Best between-class variance\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (p = 0; p < PARTICLES; p++) {
            for (d = 0; d < DIM; d++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;

                vel[p][d] = 0.70 * vel[p][d]
                          + 1.5 * r1 * (pbest[p][d] - pos[p][d])
                          + 1.5 * r2 * (gbest[d] - pos[p][d]);
                if (vel[p][d] > 40.0)
                    vel[p][d] = 40.0;
                if (vel[p][d] < -40.0)
                    vel[p][d] = -40.0;

                pos[p][d] += vel[p][d];
                if (pos[p][d] < 0.0)
                    pos[p][d] = 0.0;
                if (pos[p][d] > 255.0)
                    pos[p][d] = 255.0;
            }
            sort_thresholds(pos[p]);

            {
                double e = fitness(pos[p]);

                if (e < pbest_val[p]) {
                    pbest_val[p] = e;
                    for (d = 0; d < DIM; d++)
                        pbest[p][d] = pos[p][d];
                    if (e < gbest_val) {
                        gbest_val = e;
                        for (d = 0; d < DIM; d++)
                            gbest[d] = pos[p][d];
                    }
                }
            }
        }

        if (it % 10 == 0)
            printf("%9d   %25.2f\n", it, -gbest_val);
    }

    sort_thresholds(gbest);
    for (k = 0; k < K; k++)
        th[k] = (int)(gbest[k] + 0.5);

    printf("\nOptimal thresholds : %d, %d, %d\n", th[0], th[1], th[2]);
    printf("Between-class variance : %.2f\n\n", otsu_variance(gbest));

    printf("Segment  Intensity range   Pixels   Mean\n");
    {
        int lo = 0;

        for (k = 0; k <= K; k++) {
            int hi = (k < K) ? th[k] : 255;
            long cnt = 0;
            double sum = 0.0;

            for (r = lo; r <= hi; r++) {
                cnt += hist[r];
                sum += (double)r * hist[r];
            }
            printf("%5d    %3d - %3d         %5ld   %6.1f\n",
                   k, lo, hi, cnt, cnt > 0 ? sum / cnt : 0.0);
            lo = hi + 1;
        }
    }

    printf("\nOriginal image (left) and segmented labels (right)\n");
    for (r = 0; r < IMG; r++) {
        for (c = 0; c < IMG; c++) {
            int idx = image[r][c] * 10 / 256;

            if (idx > 9)
                idx = 9;
            printf("%c", ramp[idx]);
        }
        printf("   ");
        for (c = 0; c < IMG; c++)
            printf("%d", segment_of(image[r][c], gbest));
        printf("\n");
    }

    return 0;
}










/* ============================================================
   PROBLEM 47
   Ant Colony Optimization for a Delivery Route
   ------------------------------------------------------------
   A logistics company has a central warehouse and 10 customer
   locations. A delivery vehicle must visit every customer once
   and return to the warehouse. Develop an ACO-based system to
   identify the shortest delivery route.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N          11
#define ANTS       30
#define ITERATIONS 100
#define ALPHA      1.0
#define BETA       3.0
#define RHO        0.15
#define QVAL       100.0

const char *place[N] = {
    "Warehouse", "C1", "C2", "C3", "C4", "C5",
    "C6", "C7", "C8", "C9", "C10"
};

double px[N] = {50, 20, 30, 70, 85, 75, 45, 15, 55, 90, 10};
double py[N] = {50, 80, 20, 15, 45, 80, 90, 55, 25, 70, 30};

double dist[N][N];
double tau[N][N];
int best_tour[N];
double best_len = 1e18;

double tour_length(const int *tour)
{
    double len = 0.0;
    int i;

    for (i = 0; i < N - 1; i++)
        len += dist[tour[i]][tour[i + 1]];
    len += dist[tour[N - 1]][tour[0]];
    return len;
}

int main(void)
{
    int tours[ANTS][N];
    double tlen[ANTS];
    int i, j, a, it, step;

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            double dx = px[i] - px[j];
            double dy = py[i] - py[j];

            dist[i][j] = sqrt(dx * dx + dy * dy);
            tau[i][j] = 1.0;
        }

    printf("ACO - SHORTEST DELIVERY ROUTE\n");
    printf("-----------------------------\n");
    printf("Nodes : %d   Ants : %d   Iterations : %d\n\n",
           N, ANTS, ITERATIONS);
    printf("Iteration   Best route length\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (a = 0; a < ANTS; a++) {
            int visited[N] = {0};
            int cur = 0;

            tours[a][0] = 0;
            visited[0] = 1;

            for (step = 1; step < N; step++) {
                double prob[N], sum = 0.0, r, acc = 0.0;
                int v, next = -1;

                for (v = 0; v < N; v++) {
                    if (!visited[v]) {
                        prob[v] = pow(tau[cur][v], ALPHA) *
                                  pow(1.0 / dist[cur][v], BETA);
                        sum += prob[v];
                    } else {
                        prob[v] = 0.0;
                    }
                }

                r = ((double)rand() / RAND_MAX) * sum;
                for (v = 0; v < N; v++) {
                    if (!visited[v]) {
                        acc += prob[v];
                        if (acc >= r) {
                            next = v;
                            break;
                        }
                    }
                }
                if (next == -1)
                    for (v = N - 1; v >= 0; v--)
                        if (!visited[v]) {
                            next = v;
                            break;
                        }

                tours[a][step] = next;
                visited[next] = 1;
                cur = next;
            }

            tlen[a] = tour_length(tours[a]);
            if (tlen[a] < best_len) {
                best_len = tlen[a];
                for (i = 0; i < N; i++)
                    best_tour[i] = tours[a][i];
            }
        }

        /* evaporation */
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) {
                tau[i][j] *= (1.0 - RHO);
                if (tau[i][j] < 1e-6)
                    tau[i][j] = 1e-6;
            }

        /* deposition by every ant */
        for (a = 0; a < ANTS; a++) {
            double deposit = QVAL / tlen[a];

            for (step = 0; step < N; step++) {
                int u = tours[a][step];
                int v = tours[a][(step + 1) % N];

                tau[u][v] += deposit;
                tau[v][u] += deposit;
            }
        }

        /* extra reinforcement of the best tour so far */
        for (step = 0; step < N; step++) {
            int u = best_tour[step];
            int v = best_tour[(step + 1) % N];

            tau[u][v] += 2.0 * QVAL / best_len;
            tau[v][u] += 2.0 * QVAL / best_len;
        }

        if (it % 10 == 0)
            printf("%9d   %17.2f\n", it, best_len);
    }

    printf("\nOptimal delivery route\n  ");
    for (i = 0; i < N; i++) {
        printf("%s", place[best_tour[i]]);
        printf(" -> ");
    }
    printf("%s\n", place[best_tour[0]]);
    printf("Minimum total distance : %.2f\n", best_len);

    return 0;
}










/* ============================================================
   PROBLEM 48
   ACO for the Fastest Ambulance Route
   ------------------------------------------------------------
   An ambulance service must transport patients from a hospital
   to different emergency locations in a city. The road network
   consists of several intersections and each road has a
   different travelling time. Develop an ACO-based system to
   find the minimum-time route.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N          12
#define ANTS       25
#define ITERATIONS 70
#define ALPHA      1.0
#define BETA       2.5
#define RHO        0.10
#define QVAL       100.0
#define HOSPITAL   0
#define EMERGENCY  11

const char *node_name[N] = {
    "Hospital", "J1", "J2", "J3", "J4", "J5",
    "J6", "J7", "J8", "J9", "J10", "Emergency"
};

/* travel time in minutes, 0 means no direct road */
int road[N][N] = {
    {0, 4, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 3, 6, 0, 0, 0, 0, 0, 0, 0, 0},
    {7, 3, 0, 2, 8, 10, 0, 0, 0, 0, 0, 0},
    {0, 6, 2, 0, 4, 7, 0, 0, 0, 0, 0, 0},
    {0, 0, 8, 4, 0, 3, 6, 0, 0, 0, 0, 0},
    {0, 0, 10, 7, 3, 0, 2, 5, 0, 0, 0, 0},
    {0, 0, 0, 0, 6, 2, 0, 3, 7, 0, 0, 0},
    {0, 0, 0, 0, 0, 5, 3, 0, 2, 6, 0, 0},
    {0, 0, 0, 0, 0, 0, 7, 2, 0, 3, 5, 0},
    {0, 0, 0, 0, 0, 0, 0, 6, 3, 0, 2, 6},
    {0, 0, 0, 0, 0, 0, 0, 0, 5, 2, 0, 3},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 3, 0}
};

double tau[N][N];
int best_path[N];
int best_len = 0;
double best_time = 1e18;

int main(void)
{
    int apath[ANTS][N];
    int alen[ANTS], ok[ANTS];
    double atime[ANTS];
    int i, j, a, it;

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            tau[i][j] = 0.1;

    printf("ACO - FASTEST AMBULANCE ROUTE\n");
    printf("-----------------------------\n");
    printf("Intersections : %d   Ants : %d   Iterations : %d\n\n",
           N, ANTS, ITERATIONS);
    printf("Iteration   Best travel time\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (a = 0; a < ANTS; a++) {
            int visited[N] = {0};
            int cur = HOSPITAL;
            double time = 0.0;
            int len = 1;

            apath[a][0] = HOSPITAL;
            visited[HOSPITAL] = 1;
            ok[a] = 0;

            while (cur != EMERGENCY && len < N) {
                double prob[N], sum = 0.0, r, acc = 0.0;
                int v, next = -1;

                for (v = 0; v < N; v++) {
                    if (!visited[v] && road[cur][v] > 0) {
                        prob[v] = pow(tau[cur][v], ALPHA) *
                                  pow(1.0 / road[cur][v], BETA);
                        sum += prob[v];
                    } else {
                        prob[v] = 0.0;
                    }
                }
                if (sum <= 0.0)
                    break;

                r = ((double)rand() / RAND_MAX) * sum;
                for (v = 0; v < N; v++) {
                    if (!visited[v] && road[cur][v] > 0) {
                        acc += prob[v];
                        if (acc >= r) {
                            next = v;
                            break;
                        }
                    }
                }
                if (next == -1) {
                    for (v = N - 1; v >= 0; v--)
                        if (!visited[v] && road[cur][v] > 0) {
                            next = v;
                            break;
                        }
                }
                if (next == -1)
                    break;

                time += road[cur][next];
                cur = next;
                visited[cur] = 1;
                apath[a][len++] = cur;
            }

            alen[a] = len;
            atime[a] = time;
            if (cur == EMERGENCY) {
                ok[a] = 1;
                if (time < best_time) {
                    best_time = time;
                    best_len = len;
                    for (i = 0; i < len; i++)
                        best_path[i] = apath[a][i];
                }
            }
        }

        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) {
                tau[i][j] *= (1.0 - RHO);
                if (tau[i][j] < 1e-6)
                    tau[i][j] = 1e-6;
            }

        for (a = 0; a < ANTS; a++) {
            if (ok[a]) {
                double deposit = QVAL / atime[a];

                for (i = 0; i + 1 < alen[a]; i++) {
                    int u = apath[a][i];
                    int v = apath[a][i + 1];

                    tau[u][v] += deposit;
                    tau[v][u] += deposit;
                }
            }
        }

        for (i = 0; i + 1 < best_len; i++) {
            int u = best_path[i];
            int v = best_path[i + 1];

            tau[u][v] += 2.0 * QVAL / best_time;
            tau[v][u] += 2.0 * QVAL / best_time;
        }

        if (it % 10 == 0)
            printf("%9d   %17.2f\n", it, best_time);
    }

    printf("\nOptimized ambulance route\n  ");
    for (i = 0; i < best_len; i++) {
        printf("%s", node_name[best_path[i]]);
        if (i + 1 < best_len)
            printf(" -> ");
    }
    printf("\nEstimated travelling time : %.2f minutes\n", best_time);

    return 0;
}










/* ============================================================
   PROBLEM 49
   ACO for Communication Network Routing
   ------------------------------------------------------------
   A communication network consists of 10 routers connected
   through multiple links. Each link has a different
   transmission cost and delay. Develop an ACO-based network
   routing system to identify an efficient path between a
   source router and a destination router.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N          10
#define ANTS       25
#define ITERATIONS 80
#define ALPHA      1.0
#define BETA       1.0
#define RHO        0.10
#define QVAL       100.0

/* link transmission cost, 0 means no link */
int cost[N][N] = {
    {0, 5, 7, 0, 0, 0, 0, 0, 0, 0},
    {5, 0, 2, 6, 8, 0, 0, 0, 0, 0},
    {7, 2, 0, 3, 6, 7, 0, 0, 0, 0},
    {0, 6, 3, 0, 2, 5, 0, 0, 0, 0},
    {0, 8, 6, 2, 0, 3, 5, 0, 0, 0},
    {0, 0, 7, 5, 3, 0, 2, 4, 0, 0},
    {0, 0, 0, 0, 5, 2, 0, 3, 4, 0},
    {0, 0, 0, 0, 0, 4, 3, 0, 2, 5},
    {0, 0, 0, 0, 0, 0, 4, 2, 0, 3},
    {0, 0, 0, 0, 0, 0, 0, 5, 3, 0}
};

/* link delay in milliseconds */
int delay[N][N] = {
    {0, 3, 2, 0, 0, 0, 0, 0, 0, 0},
    {3, 0, 1, 3, 4, 0, 0, 0, 0, 0},
    {2, 1, 0, 2, 4, 3, 0, 0, 0, 0},
    {0, 3, 2, 0, 1, 2, 0, 0, 0, 0},
    {0, 4, 4, 1, 0, 1, 3, 0, 0, 0},
    {0, 0, 3, 2, 1, 0, 1, 2, 0, 0},
    {0, 0, 0, 0, 3, 1, 0, 1, 2, 0},
    {0, 0, 0, 0, 0, 2, 1, 0, 1, 3},
    {0, 0, 0, 0, 0, 0, 2, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 3, 1, 0}
};

double tau[N][N];
int best_path[N];
int best_len = 0;
double best_score = 1e18;

int main(void)
{
    int apath[ANTS][N];
    int alen[ANTS], ok[ANTS];
    double ascore[ANTS];
    int i, j, a, it;

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            tau[i][j] = 0.2;

    printf("ACO - NETWORK ROUTING\n");
    printf("---------------------\n");
    printf("Routers : %d   Ants : %d   Iterations : %d\n\n",
           N, ANTS, ITERATIONS);
    printf("Iteration   Best routing cost\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (a = 0; a < ANTS; a++) {
            int visited[N] = {0};
            int cur = 0;
            double c = 0.0, d = 0.0;
            int len = 1;

            apath[a][0] = 0;
            visited[0] = 1;
            ok[a] = 0;

            while (cur != N - 1 && len < N) {
                double prob[N], sum = 0.0, r, acc = 0.0;
                int v, next = -1;

                for (v = 0; v < N; v++) {
                    if (!visited[v] && cost[cur][v] > 0) {
                        double heuristic = 1.0 /
                            (cost[cur][v] + 0.25 * delay[cur][v]);

                        prob[v] = pow(tau[cur][v], ALPHA) *
                                  pow(heuristic, BETA);
                        sum += prob[v];
                    } else {
                        prob[v] = 0.0;
                    }
                }
                if (sum <= 0.0)
                    break;

                r = ((double)rand() / RAND_MAX) * sum;
                for (v = 0; v < N; v++) {
                    if (!visited[v] && cost[cur][v] > 0) {
                        acc += prob[v];
                        if (acc >= r) {
                            next = v;
                            break;
                        }
                    }
                }
                if (next == -1) {
                    for (v = N - 1; v >= 0; v--)
                        if (!visited[v] && cost[cur][v] > 0) {
                            next = v;
                            break;
                        }
                }
                if (next == -1)
                    break;

                c += cost[cur][next];
                d += delay[cur][next];
                cur = next;
                visited[cur] = 1;
                apath[a][len++] = cur;
            }

            alen[a] = len;
            ascore[a] = c + 0.25 * d;

            if (cur == N - 1) {
                ok[a] = 1;
                if (ascore[a] < best_score) {
                    best_score = ascore[a];
                    best_len = len;
                    for (i = 0; i < len; i++)
                        best_path[i] = apath[a][i];
                }
            }
        }

        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) {
                tau[i][j] *= (1.0 - RHO);
                if (tau[i][j] < 1e-6)
                    tau[i][j] = 1e-6;
            }

        for (a = 0; a < ANTS; a++) {
            if (ok[a]) {
                double deposit = QVAL / ascore[a];

                for (i = 0; i + 1 < alen[a]; i++) {
                    int u = apath[a][i];
                    int v = apath[a][i + 1];

                    tau[u][v] += deposit;
                    tau[v][u] += deposit;
                }
            }
        }

        for (i = 0; i + 1 < best_len; i++) {
            int u = best_path[i];
            int v = best_path[i + 1];

            tau[u][v] += 2.0 * QVAL / best_score;
            tau[v][u] += 2.0 * QVAL / best_score;
        }

        if (it % 10 == 0)
            printf("%9d   %17.2f\n", it, best_score);
    }

    {
        int tc = 0, td = 0;

        for (i = 0; i + 1 < best_len; i++) {
            tc += cost[best_path[i]][best_path[i + 1]];
            td += delay[best_path[i]][best_path[i + 1]];
        }

        printf("\nOptimized network path\n  ");
        for (i = 0; i < best_len; i++) {
            printf("R%d", best_path[i]);
            if (i + 1 < best_len)
                printf(" -> ");
        }
        printf("\nTotal transmission cost : %d\n", tc);
        printf("Total link delay        : %d ms\n", td);
        printf("Routing score (cost + 0.25 delay) : %.2f\n",
               tc + 0.25 * td);
    }

    return 0;
}










/* ============================================================
   PROBLEM 50
   ACO for a Tourist Route
   ------------------------------------------------------------
   A tourist wants to visit eight tourist attractions in a city,
   starting and ending at the hotel. The distances between the
   locations are different. Develop an ACO-based tourist route
   recommendation system to minimize the total travelling
   distance.
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N          9
#define ANTS       25
#define ITERATIONS 80
#define ALPHA      1.0
#define BETA       2.8
#define RHO        0.12
#define QVAL       100.0

const char *spot[N] = {
    "Hotel", "Museum", "Fort", "Lake", "Garden",
    "Market", "Temple", "Zoo", "Beach"
};

double sx[N] = {50, 20, 15, 45, 80, 85, 60, 30, 75};
double sy[N] = {50, 75, 25, 85, 80, 40, 15, 40, 60};

double dist[N][N];
double tau[N][N];
int best_tour[N];
double best_len = 1e18;

double route_length(const int *tour)
{
    double len = 0.0;
    int i;

    for (i = 0; i < N - 1; i++)
        len += dist[tour[i]][tour[i + 1]];
    len += dist[tour[N - 1]][tour[0]];
    return len;
}

int main(void)
{
    int tours[ANTS][N];
    double tlen[ANTS];
    int i, j, a, it, step;

    srand(1);

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            double dx = sx[i] - sx[j];
            double dy = sy[i] - sy[j];

            dist[i][j] = sqrt(dx * dx + dy * dy);
            tau[i][j] = 1.0;
        }

    printf("ACO - TOURIST ROUTE RECOMMENDATION\n");
    printf("----------------------------------\n");
    printf("Places : %d   Ants : %d   Iterations : %d\n\n",
           N, ANTS, ITERATIONS);
    printf("Iteration   Best route length\n");

    for (it = 1; it <= ITERATIONS; it++) {
        for (a = 0; a < ANTS; a++) {
            int visited[N] = {0};
            int cur = 0;

            tours[a][0] = 0;
            visited[0] = 1;

            for (step = 1; step < N; step++) {
                double prob[N], sum = 0.0, r, acc = 0.0;
                int v, next = -1;

                for (v = 0; v < N; v++) {
                    if (!visited[v]) {
                        prob[v] = pow(tau[cur][v], ALPHA) *
                                  pow(1.0 / dist[cur][v], BETA);
                        sum += prob[v];
                    } else {
                        prob[v] = 0.0;
                    }
                }

                r = ((double)rand() / RAND_MAX) * sum;
                for (v = 0; v < N; v++) {
                    if (!visited[v]) {
                        acc += prob[v];
                        if (acc >= r) {
                            next = v;
                            break;
                        }
                    }
                }
                if (next == -1)
                    for (v = N - 1; v >= 0; v--)
                        if (!visited[v]) {
                            next = v;
                            break;
                        }

                tours[a][step] = next;
                visited[next] = 1;
                cur = next;
            }

            tlen[a] = route_length(tours[a]);
            if (tlen[a] < best_len) {
                best_len = tlen[a];
                for (i = 0; i < N; i++)
                    best_tour[i] = tours[a][i];
            }
        }

        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) {
                tau[i][j] *= (1.0 - RHO);
                if (tau[i][j] < 1e-6)
                    tau[i][j] = 1e-6;
            }

        for (a = 0; a < ANTS; a++) {
            double deposit = QVAL / tlen[a];

            for (step = 0; step < N; step++) {
                int u = tours[a][step];
                int v = tours[a][(step + 1) % N];

                tau[u][v] += deposit;
                tau[v][u] += deposit;
            }
        }

        for (step = 0; step < N; step++) {
            int u = best_tour[step];
            int v = best_tour[(step + 1) % N];

            tau[u][v] += 2.0 * QVAL / best_len;
            tau[v][u] += 2.0 * QVAL / best_len;
        }

        if (it % 10 == 0)
            printf("%9d   %17.2f\n", it, best_len);
    }

    printf("\nOptimized tourist itinerary\n  ");
    for (i = 0; i < N; i++) {
        printf("%s", spot[best_tour[i]]);
        printf(" -> ");
    }
    printf("%s\n", spot[best_tour[0]]);
    printf("Shortest total distance : %.2f\n", best_len);

    return 0;
}
