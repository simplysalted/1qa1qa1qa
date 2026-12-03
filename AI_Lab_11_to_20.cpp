/* ============================================================
   AI LAB - PRACTICE PROBLEMS
   File : AI_Lab_11_to_20.c
   Note : Every problem below is a complete, independent C
          program. Copy one problem (its header comment plus the
          code) into a new file and compile it directly.
   ============================================================ */

/* ============================================================
   PROBLEM 11
   Hospital Patient Admission using Goal Stack Planning
   ------------------------------------------------------------
   A hospital needs to plan the admission of a patient. The
   patient must undergo registration, medical examination, bed
   allocation and admission confirmation. Design and implement a
   planning system using Goal Stack Planning to generate a valid
   sequence of activities.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define MAX_STATE 12
#define MAX_PRE   4
#define MAX_ACT   6
#define MAX_STACK 32
#define MAX_PLAN  10

typedef struct {
    char name[40];
    char pre[MAX_PRE][40];
    int npre;
    char add[40];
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

char plan[MAX_PLAN][40];
int plan_len = 0;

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

int new_action(const char *name)
{
    strcpy(actions[action_count].name, name);
    actions[action_count].npre = 0;
    return action_count++;
}

void add_pre(int a, const char *fact)
{
    strcpy(actions[a].pre[actions[a].npre], fact);
    actions[a].npre++;
}

void add_add(int a, const char *fact)
{
    strcpy(actions[a].add, fact);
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
    add_fact(actions[a].add);
    strcpy(plan[plan_len], actions[a].name);
    plan_len++;
    printf("  Execute: %s\n", actions[a].name);
}

int find_action(const char *goal)
{
    int a;

    for (a = 0; a < action_count; a++)
        if (strcmp(actions[a].add, goal) == 0)
            return a;
    return -1;
}

int main(void)
{
    int i, a, step = 0;
    StackItem item;

    add_fact("patient_waiting");
    add_fact("hospital_open");

    a = new_action("register_patient");
    add_pre(a, "patient_waiting");
    add_add(a, "patient_registered");

    a = new_action("conduct_medical_exam");
    add_pre(a, "patient_registered");
    add_add(a, "medical_exam_done");

    a = new_action("allocate_bed");
    add_pre(a, "medical_exam_done");
    add_add(a, "bed_allocated");

    a = new_action("confirm_admission");
    add_pre(a, "bed_allocated");
    add_add(a, "admission_confirmed");

    printf("GOAL STACK PLANNING - HOSPITAL ADMISSION\n");
    printf("----------------------------------------\n");
    printf("Initial state:\n");
    for (i = 0; i < state_count; i++)
        printf("  - %s\n", state[i]);

    printf("\nGoal: admission_confirmed\n");
    push_goal("admission_confirmed");

    while (top > 0 && step < 50) {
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

    printf("\nGenerated plan:\n");
    for (i = 0; i < plan_len; i++)
        printf("  %d. %s\n", i + 1, plan[i]);

    if (in_state("admission_confirmed"))
        printf("\nPlan succeeded: patient admission is confirmed.\n");
    else
        printf("\nPlan failed.\n");

    return 0;
}










/* ============================================================
   PROBLEM 12
   Technical Symposium Planning using Partial Order Planning
   ------------------------------------------------------------
   A university is organizing a technical symposium. Several
   tasks must be completed, including venue booking, speaker
   confirmation, invitation distribution, equipment installation
   and final event preparation. Implement Partial Order Planning
   to generate an execution plan.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define MAX_STEPS  8
#define MAX_PRE    4
#define MAX_ADDS   4
#define MAX_DELS   2
#define MAX_LINKS  16
#define MAX_ACT    8
#define MAX_AGENDA 32
#define MAX_ORDERS 3

typedef struct {
    char name[40];
    char pre[MAX_PRE][40];
    int npre;
    char add[MAX_ADDS][40];
    int nadd;
    char del[MAX_DELS][40];
    int ndel;
} Action;

typedef struct {
    char name[40];
    char pre[MAX_PRE][40];
    int npre;
    char add[MAX_ADDS][40];
    int nadd;
    char del[MAX_DELS][40];
    int ndel;
} Step;

typedef struct {
    int producer;
    int consumer;
    char fact[40];
} Link;

typedef struct {
    int consumer;
    char fact[40];
} AgendaItem;

Action actions[MAX_ACT];
int action_count = 0;

Step steps[MAX_STEPS];
int nsteps = 0;

int order[MAX_STEPS][MAX_STEPS];

Link links[MAX_LINKS];
int nlinks = 0;

AgendaItem agenda[MAX_AGENDA];
int agenda_count = 0;

char init_facts[6][40];
int init_count = 0;

int placed[MAX_STEPS];
int current[MAX_STEPS];
int sequences[MAX_ORDERS][MAX_STEPS];
int seq_count = 0;
int total_linearizations = 0;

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

void add_order(int a, int b)
{
    int i, j, k;

    order[a][b] = 1;

    /* maintain the transitive closure of the ordering relation */
    for (k = 0; k < nsteps; k++)
        for (i = 0; i < nsteps; i++)
            for (j = 0; j < nsteps; j++)
                if (order[i][k] && order[k][j])
                    order[i][j] = 1;
}

void add_link(int producer, int consumer, const char *fact)
{
    links[nlinks].producer = producer;
    links[nlinks].consumer = consumer;
    strcpy(links[nlinks].fact, fact);
    nlinks++;
}

int step_adds(int s, const char *fact)
{
    int i;

    for (i = 0; i < steps[s].nadd; i++)
        if (strcmp(steps[s].add[i], fact) == 0)
            return 1;
    return 0;
}

int step_dels(int s, const char *fact)
{
    int i;

    for (i = 0; i < steps[s].ndel; i++)
        if (strcmp(steps[s].del[i], fact) == 0)
            return 1;
    return 0;
}

int find_action(const char *fact)
{
    int a, i;

    for (a = 0; a < action_count; a++)
        for (i = 0; i < actions[a].nadd; i++)
            if (strcmp(actions[a].add[i], fact) == 0)
                return a;
    return -1;
}

int add_step_from_action(int a)
{
    int s = nsteps;
    int i;

    strcpy(steps[s].name, actions[a].name);
    steps[s].npre = actions[a].npre;
    for (i = 0; i < actions[a].npre; i++)
        strcpy(steps[s].pre[i], actions[a].pre[i]);
    steps[s].nadd = actions[a].nadd;
    for (i = 0; i < actions[a].nadd; i++)
        strcpy(steps[s].add[i], actions[a].add[i]);
    steps[s].ndel = actions[a].ndel;
    for (i = 0; i < actions[a].ndel; i++)
        strcpy(steps[s].del[i], actions[a].del[i]);

    nsteps++;
    return s;
}

void push_agenda(int consumer, const char *fact)
{
    agenda[agenda_count].consumer = consumer;
    strcpy(agenda[agenda_count].fact, fact);
    agenda_count++;
}

void enumerate_orders(int depth)
{
    int i, j, ok;

    if (depth == nsteps) {
        total_linearizations++;
        if (seq_count < MAX_ORDERS) {
            for (i = 0; i < nsteps; i++)
                sequences[seq_count][i] = current[i];
            seq_count++;
        }
        return;
    }

    for (i = 0; i < nsteps; i++) {
        if (placed[i])
            continue;

        ok = 1;
        for (j = 0; j < nsteps; j++) {
            if (!placed[j] && j != i && order[j][i]) {
                ok = 0;
                break;
            }
        }
        if (!ok)
            continue;

        placed[i] = 1;
        current[depth] = i;
        enumerate_orders(depth + 1);
        placed[i] = 0;
    }
}

void print_sequence(int seq_no)
{
    int i;

    printf("  Plan %d: ", seq_no + 1);
    for (i = 0; i < nsteps; i++) {
        printf("%s", steps[sequences[seq_no][i]].name);
        if (i < nsteps - 1)
            printf(" -> ");
    }
    printf("\n");
}

int verify_sequence(int seq_no)
{
    char st[16][40];
    int sc = 0, i, j, k, found;

    for (i = 0; i < nsteps; i++) {
        int s = sequences[seq_no][i];

        for (j = 0; j < steps[s].npre; j++) {
            found = 0;
            for (k = 0; k < sc; k++)
                if (strcmp(st[k], steps[s].pre[j]) == 0)
                    found = 1;
            if (!found)
                return 0;
        }

        for (j = 0; j < steps[s].ndel; j++) {
            for (k = 0; k < sc; k++) {
                if (strcmp(st[k], steps[s].del[j]) == 0) {
                    strcpy(st[k], st[sc - 1]);
                    sc--;
                    break;
                }
            }
        }

        for (j = 0; j < steps[s].nadd; j++) {
            found = 0;
            for (k = 0; k < sc; k++)
                if (strcmp(st[k], steps[s].add[j]) == 0)
                    found = 1;
            if (!found) {
                strcpy(st[sc], steps[s].add[j]);
                sc++;
            }
        }
    }
    return 1;
}

int main(void)
{
    int i, j, k, a, s, guard = 0;
    int is_cover;

    /* initial state of the world */
    strcpy(init_facts[init_count++], "symposium_announced");
    strcpy(init_facts[init_count++], "budget_approved");

    a = new_action("book_venue");
    add_add(a, "venue_booked");

    a = new_action("confirm_speaker");
    add_pre(a, "venue_booked");
    add_add(a, "speaker_confirmed");

    a = new_action("distribute_invitations");
    add_pre(a, "venue_booked");
    add_pre(a, "speaker_confirmed");
    add_add(a, "invitations_ready");

    a = new_action("install_equipment");
    add_pre(a, "venue_booked");
    add_add(a, "equipment_installed");

    a = new_action("prepare_final_event");
    add_pre(a, "invitations_ready");
    add_pre(a, "equipment_installed");
    add_pre(a, "speaker_confirmed");
    add_add(a, "event_ready");

    /* Start step: everything initially true */
    s = nsteps++;
    strcpy(steps[s].name, "Start");
    steps[s].npre = 0;
    steps[s].nadd = 0;
    steps[s].ndel = 0;
    for (i = 0; i < init_count; i++)
        strcpy(steps[s].add[steps[s].nadd++], init_facts[i]);

    /* Finish step: the goal */
    s = nsteps++;
    strcpy(steps[s].name, "Finish");
    steps[s].npre = 0;
    steps[s].nadd = 0;
    steps[s].ndel = 0;
    strcpy(steps[s].pre[steps[s].npre++], "event_ready");

    add_order(0, 1);
    push_agenda(1, "event_ready");

    printf("PARTIAL ORDER PLANNING - TECHNICAL SYMPOSIUM\n");
    printf("--------------------------------------------\n");
    printf("Initial state: ");
    for (i = 0; i < init_count; i++)
        printf("%s ", init_facts[i]);
    printf("\nGoal: event_ready\n");

    /* Build the partial order plan by achieving open preconditions. */
    while (agenda_count > 0 && guard < 60) {
        AgendaItem item = agenda[--agenda_count];
        int cons = item.consumer;
        int producer = -1;

        guard++;

        /* Prefer a step that is already in the plan. */
        for (s = 0; s < nsteps; s++) {
            if (s == cons)
                continue;
            if (step_adds(s, item.fact) && !order[cons][s]) {
                producer = s;
                break;
            }
        }

        if (producer == -1) {
            a = find_action(item.fact);
            if (a == -1) {
                printf("\nNo action can achieve %s\n", item.fact);
                return 1;
            }
            producer = add_step_from_action(a);
            add_order(0, producer);
            add_order(producer, cons);

            for (i = steps[producer].npre - 1; i >= 0; i--)
                push_agenda(producer, steps[producer].pre[i]);
        } else {
            add_order(producer, cons);
        }

        add_link(producer, cons, item.fact);
    }

    /* Threat detection: a step must not delete a protected fact. */
    for (i = 0; i < nlinks; i++) {
        for (s = 0; s < nsteps; s++) {
            if (s == links[i].producer || s == links[i].consumer)
                continue;
            if (step_dels(s, links[i].fact) &&
                order[links[i].producer][s] &&
                order[s][links[i].consumer]) {
                add_order(links[i].consumer, s);   /* promotion */
                printf("Threat on %s resolved by promotion.\n",
                       links[i].fact);
            }
        }
    }

    printf("\nSteps in the partial plan:\n");
    for (i = 0; i < nsteps; i++)
        printf("  %d. %-22s %s\n", i, steps[i].name,
               i == 0 ? "(initial state)" : (i == 1 ? "(goal)" : ""));

    printf("\nCausal links (producer -> consumer : fact):\n");
    for (i = 0; i < nlinks; i++)
        printf("  %-22s -> %-22s : %s\n",
               steps[links[i].producer].name,
               steps[links[i].consumer].name,
               links[i].fact);

    printf("\nDirect ordering constraints:\n");
    for (i = 0; i < nsteps; i++) {
        for (j = 0; j < nsteps; j++) {
            if (!order[i][j])
                continue;

            is_cover = 1;
            for (k = 0; k < nsteps; k++) {
                if (k != i && k != j && order[i][k] && order[k][j]) {
                    is_cover = 0;
                    break;
                }
            }
            if (is_cover)
                printf("  %s before %s\n", steps[i].name, steps[j].name);
        }
    }

    enumerate_orders(0);

    printf("\nNumber of valid linearizations: %d\n", total_linearizations);
    printf("\nFirst valid execution plans:\n");
    for (i = 0; i < seq_count; i++)
        print_sequence(i);

    if (seq_count > 0) {
        printf("\nChosen execution plan (verified step by step):\n");
        for (i = 0; i < nsteps; i++)
            printf("  %d. %s\n", i + 1, steps[sequences[0][i]].name);

        if (verify_sequence(0))
            printf("\nPlan verified: every precondition holds before its "
                   "action and event_ready is achieved.\n");
        else
            printf("\nPlan verification failed.\n");
    }

    return 0;
}










/* ============================================================
   PROBLEM 13
   Tic-Tac-Toe Game using Minimax
   ------------------------------------------------------------
   Develop an intelligent Tic-Tac-Toe game in which a human
   player competes against an AI agent. The AI agent must use the
   Minimax algorithm to select the best possible move.
   ============================================================ */
#include <cstdio>

#define EMPTY ' '
#define HUMAN 'X'
#define AI    'O'

char board[3][3];

void init_board(void)
{
    int r, c;

    for (r = 0; r < 3; r++)
        for (c = 0; c < 3; c++)
            board[r][c] = EMPTY;
}

void print_board(void)
{
    int r, c;

    printf("\n     1   2   3\n");
    for (r = 0; r < 3; r++) {
        printf("   +---+---+---+\n");
        printf(" %d |", r + 1);
        for (c = 0; c < 3; c++)
            printf(" %c |", board[r][c]);
        printf("\n");
    }
    printf("   +---+---+---+\n");
}

int check_win(char p)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p)
            return 1;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p)
            return 1;
    }

    if (board[0][0] == p && board[1][1] == p && board[2][2] == p)
        return 1;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p)
        return 1;

    return 0;
}

int board_full(void)
{
    int r, c;

    for (r = 0; r < 3; r++)
        for (c = 0; c < 3; c++)
            if (board[r][c] == EMPTY)
                return 0;
    return 1;
}

/* Minimax from the AI's point of view. depth makes faster wins
   more valuable and faster losses less valuable. */
int minimax(int depth, int maximizing)
{
    int r, c, score, best;

    if (check_win(AI))
        return 10 - depth;
    if (check_win(HUMAN))
        return depth - 10;
    if (board_full())
        return 0;

    if (maximizing) {
        best = -1000;
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                if (board[r][c] != EMPTY)
                    continue;
                board[r][c] = AI;
                score = minimax(depth + 1, 0);
                board[r][c] = EMPTY;
                if (score > best)
                    best = score;
            }
        }
        return best;
    } else {
        best = 1000;
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                if (board[r][c] != EMPTY)
                    continue;
                board[r][c] = HUMAN;
                score = minimax(depth + 1, 1);
                board[r][c] = EMPTY;
                if (score < best)
                    best = score;
            }
        }
        return best;
    }
}

int best_move(void)
{
    int r, c, score, best = -1000, move = -1;

    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            if (board[r][c] != EMPTY)
                continue;
            board[r][c] = AI;
            score = minimax(0, 0);
            board[r][c] = EMPTY;
            if (score > best) {
                best = score;
                move = r * 3 + c + 1;
            }
        }
    }
    return move;
}

int main(void)
{
    int move, r, c, over = 0, result = 2;

    init_board();

    printf("TIC-TAC-TOE: HUMAN (X) vs AI (O)\n");
    printf("--------------------------------\n");
    printf("The AI selects every move with Minimax.\n");
    printf("Enter a square number from 1 to 9.\n");

    while (!over) {
        print_board();

        printf("Your move (1-9): ");
        if (scanf("%d", &move) != 1) {
            printf("\nInput ended. Game stopped.\n");
            return 0;
        }

        if (move < 1 || move > 9) {
            printf("Invalid square. Try again.\n");
            continue;
        }

        r = (move - 1) / 3;
        c = (move - 1) % 3;

        if (board[r][c] != EMPTY) {
            printf("Square %d is already taken. Try again.\n", move);
            continue;
        }

        board[r][c] = HUMAN;

        if (check_win(HUMAN)) {
            over = 1;
            result = 1;
            break;
        }
        if (board_full()) {
            over = 1;
            result = 2;
            break;
        }

        move = best_move();
        board[(move - 1) / 3][(move - 1) % 3] = AI;
        printf("AI plays square %d\n", move);

        if (check_win(AI)) {
            over = 1;
            result = -1;
            break;
        }
        if (board_full()) {
            over = 1;
            result = 2;
            break;
        }
    }

    print_board();

    if (result == 1)
        printf("\nYou win!\n");
    else if (result == -1)
        printf("\nAI wins!\n");
    else
        printf("\nIt is a draw.\n");

    return 0;
}










/* ============================================================
   PROBLEM 14
   Examination Timetable using CSP Backtracking
   ------------------------------------------------------------
   A university needs to prepare an examination timetable for
   five subjects: Artificial Intelligence, Computer Networks,
   DBMS, Operating Systems and Machine Learning. The examinations
   must be scheduled across three days with four available time
   slots per day. Some students have enrolled in multiple
   subjects, so those examinations must not be scheduled
   simultaneously. Implement the CSP problem.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define SUBJECTS 5
#define DAYS     3
#define SLOTS    4
#define TOTAL    (DAYS * SLOTS)

const char *subject[SUBJECTS] = {
    "Artificial Intelligence",
    "Computer Networks",
    "DBMS",
    "Operating Systems",
    "Machine Learning"
};

int conflict[SUBJECTS][SUBJECTS];
int slot_of[SUBJECTS];
int day_count[DAYS];
int order[SUBJECTS];
int attempts = 0;
int backtracks = 0;

int consistent(int s, int slot)
{
    int i;

    for (i = 0; i < SUBJECTS; i++)
        if (slot_of[i] != -1 && conflict[s][i] && slot_of[i] == slot)
            return 0;

    /* balance rule: at most two examinations on any day */
    if (day_count[slot / SLOTS] >= 2)
        return 0;

    return 1;
}

int solve(int k)
{
    int s, slot;

    if (k == SUBJECTS)
        return 1;

    s = order[k];

    for (slot = 0; slot < TOTAL; slot++) {
        attempts++;
        if (consistent(s, slot)) {
            slot_of[s] = slot;
            day_count[slot / SLOTS]++;

            if (solve(k + 1))
                return 1;

            day_count[slot / SLOTS]--;
            slot_of[s] = -1;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int pairs[][2] = {
        {0, 1}, {0, 2}, {0, 4}, {1, 3},
        {1, 4}, {2, 3}, {2, 4}, {3, 4}
    };
    int npairs = 8;
    int i, j, d, sl, tmp, best, violations;

    for (i = 0; i < SUBJECTS; i++) {
        slot_of[i] = -1;
        order[i] = i;
        for (j = 0; j < SUBJECTS; j++)
            conflict[i][j] = 0;
    }
    for (d = 0; d < DAYS; d++)
        day_count[d] = 0;

    for (i = 0; i < npairs; i++) {
        conflict[pairs[i][0]][pairs[i][1]] = 1;
        conflict[pairs[i][1]][pairs[i][0]] = 1;
    }

    /* degree heuristic: most constrained subject first */
    for (i = 0; i < SUBJECTS; i++) {
        best = i;
        for (j = i + 1; j < SUBJECTS; j++) {
            int dj = 0, db = 0;

            for (d = 0; d < SUBJECTS; d++) {
                dj += conflict[order[j]][d];
                db += conflict[order[best]][d];
            }
            if (dj > db)
                best = j;
        }
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("EXAMINATION TIMETABLE CSP\n");
    printf("-------------------------\n");
    printf("Subjects : %d\n", SUBJECTS);
    printf("Slots    : %d days x %d slots = %d slots\n",
           DAYS, SLOTS, TOTAL);
    printf("Balance  : at most two examinations per day\n\n");

    printf("Conflict pairs (students enrolled in both subjects):\n");
    for (i = 0; i < npairs; i++)
        printf("  %-24s -- %s\n",
               subject[pairs[i][0]], subject[pairs[i][1]]);

    printf("\nVariable order (most constrained first):\n  ");
    for (i = 0; i < SUBJECTS; i++) {
        printf("%s", subject[order[i]]);
        if (i < SUBJECTS - 1)
            printf(", ");
    }
    printf("\n");

    if (!solve(0)) {
        printf("\nNo valid timetable found.\n");
        return 1;
    }

    printf("\nFinal timetable:\n");
    printf("  %-26s %-8s %s\n", "Subject", "Day", "Slot");
    printf("  %-26s %-8s %s\n", "-------", "---", "----");
    for (i = 0; i < SUBJECTS; i++) {
        int day = slot_of[i] / SLOTS + 1;
        int slot = slot_of[i] % SLOTS + 1;

        printf("  %-26s Day %-4d Slot %d\n", subject[i], day, slot);
    }

    printf("\nTimetable grid:\n");
    for (d = 0; d < DAYS; d++) {
        printf("  Day %d:\n", d + 1);
        for (sl = 0; sl < SLOTS; sl++) {
            int slot = d * SLOTS + sl;
            int found = -1;

            for (i = 0; i < SUBJECTS; i++)
                if (slot_of[i] == slot)
                    found = i;

            printf("    Slot %d: %s\n", sl + 1,
                   found == -1 ? "(free)" : subject[found]);
        }
    }

    printf("\nExaminations per day:\n");
    for (d = 0; d < DAYS; d++)
        printf("  Day %d: %d examination(s)\n", d + 1, day_count[d]);

    violations = 0;
    printf("\nConstraint check:\n");
    for (i = 0; i < npairs; i++) {
        int a = pairs[i][0];
        int b = pairs[i][1];

        if (slot_of[a] == slot_of[b]) {
            printf("  FAILED : %s and %s share a slot\n",
                   subject[a], subject[b]);
            violations++;
        } else {
            printf("  OK     : %-24s and %-24s use different slots\n",
                   subject[a], subject[b]);
        }
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid timetable: all conflict constraints are satisfied.\n");
    else
        printf("Invalid timetable: %d conflict(s) remain.\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 15
   Classroom Allocation using CSP Backtracking
   ------------------------------------------------------------
   A university has five classrooms and six courses that must be
   conducted during the same time period. Each classroom has a
   different seating capacity and each course has a specified
   student strength. Define courses as variables and classrooms
   as domains, ensure each course gets a room with sufficient
   capacity and no room is used by two courses simultaneously,
   then generate a valid classroom allocation.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define COURSES  6
#define ROOMS    5
#define SESSIONS 2
#define DOMAIN   (ROOMS * SESSIONS)

const char *course[COURSES] = {
    "Artificial Intelligence",
    "Machine Learning",
    "Computer Networks",
    "DBMS",
    "Operating Systems",
    "Software Engineering"
};

int strength[COURSES] = {45, 35, 50, 40, 30, 25};
int needs_lab[COURSES] = {1, 1, 0, 0, 0, 0};

const char *room[ROOMS] = {
    "R1 (Computer Lab)", "R2", "R3", "R4", "R5"
};

int capacity[ROOMS] = {60, 50, 45, 40, 30};
int is_lab[ROOMS] = {1, 0, 0, 0, 0};

const char *session[SESSIONS] = {"Morning", "Afternoon"};

int room_of[COURSES];
int session_of[COURSES];
int used[ROOMS][SESSIONS];
int order[COURSES];
int attempts = 0;
int backtracks = 0;

int consistent(int c, int r, int s)
{
    if (capacity[r] < strength[c])
        return 0;
    if (needs_lab[c] && !is_lab[r])
        return 0;
    if (used[r][s])
        return 0;
    return 1;
}

int solve(int k)
{
    int c, r, s;

    if (k == COURSES)
        return 1;

    c = order[k];

    for (r = 0; r < ROOMS; r++) {
        for (s = 0; s < SESSIONS; s++) {
            attempts++;
            if (consistent(c, r, s)) {
                room_of[c] = r;
                session_of[c] = s;
                used[r][s] = 1;

                if (solve(k + 1))
                    return 1;

                used[r][s] = 0;
                room_of[c] = -1;
                session_of[c] = -1;
            }
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int i, j, r, s, tmp, best, violations;

    for (i = 0; i < COURSES; i++) {
        room_of[i] = -1;
        session_of[i] = -1;
        order[i] = i;
    }
    for (r = 0; r < ROOMS; r++)
        for (s = 0; s < SESSIONS; s++)
            used[r][s] = 0;

    /* lab courses first, then larger courses first */
    for (i = 0; i < COURSES; i++) {
        best = i;
        for (j = i + 1; j < COURSES; j++) {
            int j_score = needs_lab[order[j]] * 1000 + strength[order[j]];
            int b_score = needs_lab[order[best]] * 1000 + strength[order[best]];

            if (j_score > b_score)
                best = j;
        }
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("CLASSROOM ALLOCATION CSP\n");
    printf("------------------------\n");
    printf("Courses : %d\n", COURSES);
    printf("Rooms   : %d\n", ROOMS);
    printf("Sessions: %d (a second session is needed because six\n", SESSIONS);
    printf("          courses cannot occupy five rooms at once)\n\n");

    printf("Rooms available:\n");
    for (r = 0; r < ROOMS; r++)
        printf("  %-20s capacity %3d%s\n", room[r], capacity[r],
               is_lab[r] ? "  (computer lab)" : "");

    printf("\nCourses to allocate:\n");
    for (i = 0; i < COURSES; i++)
        printf("  %-26s strength %3d%s\n", course[i], strength[i],
               needs_lab[i] ? "  (needs lab)" : "");

    if (!solve(0)) {
        printf("\nNo valid allocation found.\n");
        return 1;
    }

    printf("\nFinal classroom allocation:\n");
    printf("  %-26s %-6s %-18s %-9s %s\n",
           "Course", "Size", "Room", "Capacity", "Session");
    printf("  %-26s %-6s %-18s %-9s %s\n",
           "------", "----", "----", "--------", "-------");
    for (i = 0; i < COURSES; i++) {
        r = room_of[i];
        s = session_of[i];
        printf("  %-26s %-6d %-18s %-9d %s\n",
               course[i], strength[i], room[r], capacity[r], session[s]);
    }

    printf("\nRoom usage by session:\n");
    for (s = 0; s < SESSIONS; s++) {
        printf("  %s:\n", session[s]);
        for (r = 0; r < ROOMS; r++) {
            int found = -1;

            for (i = 0; i < COURSES; i++)
                if (room_of[i] == r && session_of[i] == s)
                    found = i;

            printf("    %-18s : %s\n", room[r],
                   found == -1 ? "(free)" : course[found]);
        }
    }

    violations = 0;
    printf("\nConstraint check:\n");
    for (i = 0; i < COURSES; i++) {
        r = room_of[i];
        s = session_of[i];

        if (capacity[r] < strength[i]) {
            printf("  FAILED : %s does not fit in %s\n", course[i], room[r]);
            violations++;
        }
        if (needs_lab[i] && !is_lab[r]) {
            printf("  FAILED : %s needs a computer lab\n", course[i]);
            violations++;
        }
        printf("  OK     : %-26s -> %-18s (%s)\n",
               course[i], room[r], session[s]);
    }

    for (r = 0; r < ROOMS; r++) {
        for (s = 0; s < SESSIONS; s++) {
            int count = 0;

            for (i = 0; i < COURSES; i++)
                if (room_of[i] == r && session_of[i] == s)
                    count++;
            if (count > 1) {
                printf("  FAILED : %s double-booked in %s\n",
                       room[r], session[s]);
                violations++;
            }
        }
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid allocation: capacity, lab and no-overlap "
               "constraints hold.\n");
    else
        printf("Invalid allocation: %d violation(s).\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 16
   Hospital Employee Shift Scheduling using CSP
   ------------------------------------------------------------
   A hospital needs to assign employees to morning, afternoon and
   night shifts for a particular day. Each employee has
   availability constraints and every shift requires a minimum
   number of employees. Define employees as variables, shifts as
   domains, assign employees only to available shifts and satisfy
   the minimum staffing requirements to generate a valid schedule.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define EMPLOYEES 6
#define SHIFTS    3

const char *employee[EMPLOYEES] = {
    "Alice", "Bob", "Chen", "Divya", "Ethan", "Fatima"
};

/* 1 means the employee is available for that shift */
int available[EMPLOYEES][SHIFTS] = {
    {1, 1, 0},
    {0, 1, 1},
    {1, 0, 1},
    {1, 1, 1},
    {1, 1, 0},
    {0, 1, 1}
};

const char *shift_name[SHIFTS] = {"Morning", "Afternoon", "Night"};
int required[SHIFTS] = {2, 2, 2};

int assigned[EMPLOYEES];
int count[SHIFTS];
int order[EMPLOYEES];
int attempts = 0;
int backtracks = 0;

int solve(int k)
{
    int e, s;

    if (k == EMPLOYEES) {
        for (s = 0; s < SHIFTS; s++)
            if (count[s] < required[s])
                return 0;
        return 1;
    }

    e = order[k];

    for (s = 0; s < SHIFTS; s++) {
        attempts++;
        if (available[e][s] && count[s] < required[s]) {
            assigned[e] = s;
            count[s]++;

            if (solve(k + 1))
                return 1;

            count[s]--;
            assigned[e] = -1;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int i, s, j, tmp, best, violations;

    for (i = 0; i < EMPLOYEES; i++) {
        assigned[i] = -1;
        order[i] = i;
    }
    for (s = 0; s < SHIFTS; s++)
        count[s] = 0;

    /* most constrained employees first (fewest available shifts) */
    for (i = 0; i < EMPLOYEES; i++) {
        best = i;
        for (j = i + 1; j < EMPLOYEES; j++) {
            int aj = 0, ab = 0;

            for (s = 0; s < SHIFTS; s++) {
                aj += available[order[j]][s];
                ab += available[order[best]][s];
            }
            if (aj < ab)
                best = j;
        }
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("HOSPITAL SHIFT SCHEDULING CSP\n");
    printf("-----------------------------\n");
    printf("Employees: %d\n", EMPLOYEES);
    printf("Shifts   : Morning, Afternoon, Night\n\n");

    printf("Staff requirements:\n");
    for (s = 0; s < SHIFTS; s++)
        printf("  %-10s minimum %d employee(s)\n", shift_name[s],
               required[s]);

    printf("\nEmployee availability:\n");
    for (i = 0; i < EMPLOYEES; i++) {
        printf("  %-8s :", employee[i]);
        for (s = 0; s < SHIFTS; s++)
            if (available[i][s])
                printf(" %s", shift_name[s]);
        printf("\n");
    }

    if (!solve(0)) {
        printf("\nNo valid schedule found.\n");
        return 1;
    }

    printf("\nFinal shift schedule:\n");
    printf("  %-10s %s\n", "Employee", "Shift");
    printf("  %-10s %s\n", "--------", "-----");
    for (i = 0; i < EMPLOYEES; i++)
        printf("  %-10s %s\n", employee[i], shift_name[assigned[i]]);

    printf("\nShift coverage:\n");
    for (s = 0; s < SHIFTS; s++) {
        printf("  %-10s : %d employee(s) [need %d] -> ", shift_name[s],
               count[s], required[s]);
        for (i = 0; i < EMPLOYEES; i++)
            if (assigned[i] == s)
                printf("%s ", employee[i]);
        printf("\n");
    }

    violations = 0;
    printf("\nConstraint check:\n");
    for (i = 0; i < EMPLOYEES; i++) {
        if (assigned[i] < 0 || !available[i][assigned[i]]) {
            printf("  FAILED : %s is not available for that shift\n",
                   employee[i]);
            violations++;
        } else {
            printf("  OK     : %-8s is available for %s\n",
                   employee[i], shift_name[assigned[i]]);
        }
    }

    for (s = 0; s < SHIFTS; s++) {
        if (count[s] < required[s]) {
            printf("  FAILED : %s is understaffed\n", shift_name[s]);
            violations++;
        } else {
            printf("  OK     : %s has %d employee(s), minimum %d\n",
                   shift_name[s], count[s], required[s]);
        }
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid schedule: availability and staffing constraints "
               "are satisfied.\n");
    else
        printf("Invalid schedule: %d violation(s).\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 17
   Map Coloring of Seven States using CSP
   ------------------------------------------------------------
   A government wants to color a map containing seven neighboring
   states using four colors: Red, Green, Blue and Yellow. No two
   adjacent states should have the same color. Develop and
   implement a CSP-based map coloring application.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define STATES 7
#define COLORS 4

const char *state_name[STATES] = {"A", "B", "C", "D", "E", "F", "G"};
const char *color_name[COLORS] = {"Red", "Green", "Blue", "Yellow"};

int adjacent[STATES][STATES];
int color[STATES];
int order[STATES];
int attempts = 0;
int backtracks = 0;

int consistent(int s, int c)
{
    int i;

    for (i = 0; i < STATES; i++)
        if (adjacent[s][i] && color[i] == c)
            return 0;
    return 1;
}

int solve(int k)
{
    int s, c;

    if (k == STATES)
        return 1;

    s = order[k];

    for (c = 0; c < COLORS; c++) {
        attempts++;
        if (consistent(s, c)) {
            color[s] = c;
            if (solve(k + 1))
                return 1;
            color[s] = -1;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int edges[][2] = {
        {0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 3}, {2, 4},
        {3, 4}, {3, 5}, {4, 5}, {4, 6}, {5, 6}
    };
    int nedges = 11;
    int i, j, d, tmp, best, violations;

    for (i = 0; i < STATES; i++) {
        color[i] = -1;
        order[i] = i;
        for (j = 0; j < STATES; j++)
            adjacent[i][j] = 0;
    }

    for (i = 0; i < nedges; i++) {
        int a = edges[i][0];
        int b = edges[i][1];

        adjacent[a][b] = 1;
        adjacent[b][a] = 1;
    }

    /* degree heuristic: most constrained state first */
    for (i = 0; i < STATES; i++) {
        best = i;
        for (j = i + 1; j < STATES; j++) {
            int dj = 0, db = 0;

            for (d = 0; d < STATES; d++) {
                dj += adjacent[order[j]][d];
                db += adjacent[order[best]][d];
            }
            if (dj > db)
                best = j;
        }
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("MAP COLORING CSP\n");
    printf("----------------\n");
    printf("States : 7 (A, B, C, D, E, F, G)\n");
    printf("Colors : 4 (Red, Green, Blue, Yellow)\n\n");

    printf("Adjacency (neighboring states):\n  ");
    for (i = 0; i < nedges; i++)
        printf("%s-%s ", state_name[edges[i][0]], state_name[edges[i][1]]);
    printf("\n");

    printf("\nVariable order (most constrained first):\n  ");
    for (i = 0; i < STATES; i++) {
        printf("%s", state_name[order[i]]);
        if (i < STATES - 1)
            printf(", ");
    }
    printf("\n");

    if (!solve(0)) {
        printf("\nNo valid coloring found.\n");
        return 1;
    }

    printf("\nFinal coloring:\n");
    for (i = 0; i < STATES; i++)
        printf("  State %s : %s\n", state_name[i], color_name[color[i]]);

    violations = 0;
    printf("\nConstraint check:\n");
    for (i = 0; i < nedges; i++) {
        int a = edges[i][0];
        int b = edges[i][1];

        if (color[a] == color[b]) {
            printf("  FAILED : %s and %s are both %s\n",
                   state_name[a], state_name[b], color_name[color[a]]);
            violations++;
        } else {
            printf("  OK     : %s (%s) != %s (%s)\n",
                   state_name[a], color_name[color[a]],
                   state_name[b], color_name[color[b]]);
        }
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid coloring: no two adjacent states share a color.\n");
    else
        printf("Invalid coloring: %d violation(s).\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 18
   Airline Crew Assignment using CSP
   ------------------------------------------------------------
   An airline needs to assign pilots and cabin crew members to
   different flights. Each crew member has specific
   qualifications, availability and duty-hour restrictions.
   Define flights as variables and eligible crew combinations as
   domains, ensure crew are qualified, prevent assignment of the
   same crew member to overlapping flights, and satisfy
   availability and duty-hour constraints.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define FLIGHTS 4
#define PILOTS  3
#define CABINS  3
#define MAXDUTY 360

const char *flight_name[FLIGHTS] = {"AI101", "AI202", "SG303", "SG404"};
const char *aircraft[FLIGHTS] = {"A320", "B737", "A320", "B737"};
int depart[FLIGHTS] = {480, 540, 720, 780};   /* minutes from midnight */
int arrive[FLIGHTS] = {600, 660, 840, 930};

const char *pilot_name[PILOTS] = {"Capt. Rao", "Capt. Iyer", "Capt. Khan"};

/* type rating: column 0 = A320, column 1 = B737 */
int pilot_type[PILOTS][2] = {
    {1, 1},
    {1, 0},
    {0, 1}
};

int pilot_avail[PILOTS][FLIGHTS] = {
    {1, 1, 1, 1},
    {1, 0, 1, 1},
    {1, 1, 0, 1}
};

const char *cabin_name[CABINS] = {"Meera", "Arjun", "Divya"};

int cabin_avail[CABINS][FLIGHTS] = {
    {1, 1, 1, 1},
    {1, 0, 1, 1},
    {1, 1, 1, 0}
};

typedef struct {
    int pilot;
    int cabin;
} Pair;

Pair domain[FLIGHTS][PILOTS * CABINS];
int dcount[FLIGHTS];
int assign_p[FLIGHTS];
int assign_c[FLIGHTS];
int order[FLIGHTS];
int attempts = 0;
int backtracks = 0;

void print_time(int minutes)
{
    printf("%02d:%02d", minutes / 60, minutes % 60);
}

int type_of(int f)
{
    return f % 2;   /* AI flights are A320, SG flights are B737 */
}

int overlap(int a, int b)
{
    return depart[a] < arrive[b] && depart[b] < arrive[a];
}

int consistent(int f, int p, int c)
{
    int g;
    int duty_p = arrive[f] - depart[f];
    int duty_c = arrive[f] - depart[f];

    for (g = 0; g < FLIGHTS; g++) {
        if (assign_p[g] == -1)
            continue;

        if (overlap(f, g) && (assign_p[g] == p || assign_c[g] == c))
            return 0;

        if (assign_p[g] == p)
            duty_p += arrive[g] - depart[g];
        if (assign_c[g] == c)
            duty_c += arrive[g] - depart[g];
    }

    if (duty_p > MAXDUTY || duty_c > MAXDUTY)
        return 0;

    return 1;
}

int solve(int k)
{
    int f, d;

    if (k == FLIGHTS)
        return 1;

    f = order[k];

    for (d = 0; d < dcount[f]; d++) {
        int p = domain[f][d].pilot;
        int c = domain[f][d].cabin;

        attempts++;
        if (consistent(f, p, c)) {
            assign_p[f] = p;
            assign_c[f] = c;

            if (solve(k + 1))
                return 1;

            assign_p[f] = -1;
            assign_c[f] = -1;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int f, p, c, i, j, tmp, best, violations;

    for (f = 0; f < FLIGHTS; f++) {
        assign_p[f] = -1;
        assign_c[f] = -1;
        order[f] = f;
        dcount[f] = 0;

        for (p = 0; p < PILOTS; p++) {
            for (c = 0; c < CABINS; c++) {
                if (pilot_type[p][type_of(f)] &&
                    pilot_avail[p][f] && cabin_avail[c][f]) {
                    domain[f][dcount[f]].pilot = p;
                    domain[f][dcount[f]].cabin = c;
                    dcount[f]++;
                }
            }
        }
    }

    /* smallest domain first */
    for (i = 0; i < FLIGHTS; i++) {
        best = i;
        for (j = i + 1; j < FLIGHTS; j++)
            if (dcount[order[j]] < dcount[order[best]])
                best = j;
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("AIRLINE CREW ASSIGNMENT CSP\n");
    printf("---------------------------\n");
    printf("Flights : %d\n", FLIGHTS);
    printf("Pilots  : %d, Cabin crew : %d\n", PILOTS, CABINS);
    printf("Maximum duty time per crew member: %d minutes\n\n", MAXDUTY);

    printf("Flight schedule:\n");
    for (f = 0; f < FLIGHTS; f++) {
        printf("  %-6s %-5s ", flight_name[f], aircraft[f]);
        print_time(depart[f]);
        printf(" - ");
        print_time(arrive[f]);
        printf("  (%d min)\n", arrive[f] - depart[f]);
    }

    printf("\nEligible crew combinations (domain sizes):\n");
    for (f = 0; f < FLIGHTS; f++)
        printf("  %-6s : %d combination(s)\n", flight_name[f], dcount[f]);

    if (!solve(0)) {
        printf("\nNo valid crew assignment found.\n");
        return 1;
    }

    printf("\nFinal crew assignment:\n");
    printf("  %-6s %-13s %-9s %-12s %s\n",
           "Flight", "Time", "Aircraft", "Pilot", "Cabin crew");
    printf("  %-6s %-13s %-9s %-12s %s\n",
           "------", "----", "--------", "-----", "----------");
    for (f = 0; f < FLIGHTS; f++) {
        char window[32];

        sprintf(window, "%02d:%02d-%02d:%02d",
                depart[f] / 60, depart[f] % 60,
                arrive[f] / 60, arrive[f] % 60);
        printf("  %-6s %-13s %-9s %-12s %s\n",
               flight_name[f], window, aircraft[f],
               pilot_name[assign_p[f]], cabin_name[assign_c[f]]);
    }

    violations = 0;
    printf("\nConstraint check:\n");

    for (f = 0; f < FLIGHTS; f++) {
        if (!pilot_type[assign_p[f]][type_of(f)]) {
            printf("  FAILED : %s is not type rated for %s\n",
                   pilot_name[assign_p[f]], aircraft[f]);
            violations++;
        }
        if (!pilot_avail[assign_p[f]][f] ||
            !cabin_avail[assign_c[f]][f]) {
            printf("  FAILED : crew unavailable for %s\n", flight_name[f]);
            violations++;
        }
        printf("  OK     : %-6s pilot %-12s cabin %-8s\n",
               flight_name[f], pilot_name[assign_p[f]],
               cabin_name[assign_c[f]]);
    }

    for (i = 0; i < FLIGHTS; i++) {
        for (j = i + 1; j < FLIGHTS; j++) {
            if (!overlap(i, j))
                continue;

            if (assign_p[i] == assign_p[j] ||
                assign_c[i] == assign_c[j]) {
                printf("  FAILED : crew double-booked on overlapping "
                       "flights %s and %s\n",
                       flight_name[i], flight_name[j]);
                violations++;
            } else {
                printf("  OK     : no shared crew on overlapping "
                       "flights %s and %s\n",
                       flight_name[i], flight_name[j]);
            }
        }
    }

    printf("\nDuty hours used:\n");
    for (p = 0; p < PILOTS; p++) {
        int total = 0;

        for (f = 0; f < FLIGHTS; f++)
            if (assign_p[f] == p)
                total += arrive[f] - depart[f];
        printf("  Pilot %-12s : %d min\n", pilot_name[p], total);
        if (total > MAXDUTY)
            violations++;
    }
    for (c = 0; c < CABINS; c++) {
        int total = 0;

        for (f = 0; f < FLIGHTS; f++)
            if (assign_c[f] == c)
                total += arrive[f] - depart[f];
        printf("  Cabin %-12s : %d min\n", cabin_name[c], total);
        if (total > MAXDUTY)
            violations++;
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid assignment: qualification, availability, overlap "
               "and duty-hour constraints hold.\n");
    else
        printf("Invalid assignment: %d violation(s).\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 19
   Job Shop Scheduling using CSP
   ------------------------------------------------------------
   A manufacturing company has multiple machines and several jobs.
   Each job consists of a sequence of operations, and each
   operation requires a specific machine and processing time.
   Define job operations as variables and possible starting times
   as domains, ensure two operations do not use the same machine
   simultaneously, maintain the precedence order of operations
   and generate a valid schedule.
   ============================================================ */
#include <cstdio>
#include <cstring>

#define JOBS     3
#define OPS      3
#define MACHINES 3
#define HORIZON  20

typedef struct {
    int machine;
    int dur;
} Op;

Op job[JOBS][OPS] = {
    {{0, 3}, {1, 2}, {2, 4}},
    {{1, 2}, {0, 4}, {2, 3}},
    {{2, 3}, {0, 2}, {1, 4}}
};

int start[JOBS][OPS];
int finish[JOBS][OPS];
int assigned[JOBS][OPS];
int attempts = 0;
int backtracks = 0;

int machine_free(int j, int o, int t)
{
    int jj, oo;
    int dur = job[j][o].dur;
    int m = job[j][o].machine;

    for (jj = 0; jj < JOBS; jj++) {
        for (oo = 0; oo < OPS; oo++) {
            if (!assigned[jj][oo] || job[jj][oo].machine != m)
                continue;
            if (t < finish[jj][oo] && start[jj][oo] < t + dur)
                return 0;
        }
    }
    return 1;
}

int solve(int j, int o)
{
    int t, lo, next_j, next_o;

    if (j == JOBS)
        return 1;

    if (o + 1 == OPS) {
        next_j = j + 1;
        next_o = 0;
    } else {
        next_j = j;
        next_o = o + 1;
    }

    lo = (o == 0) ? 0 : finish[j][o - 1];

    for (t = lo; t + job[j][o].dur <= HORIZON; t++) {
        attempts++;
        if (machine_free(j, o, t)) {
            start[j][o] = t;
            finish[j][o] = t + job[j][o].dur;
            assigned[j][o] = 1;

            if (solve(next_j, next_o))
                return 1;

            assigned[j][o] = 0;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int j, o, m, i, k, violations, makespan = 0;

    for (j = 0; j < JOBS; j++)
        for (o = 0; o < OPS; o++)
            assigned[j][o] = 0;

    printf("JOB SHOP SCHEDULING CSP\n");
    printf("-----------------------\n");
    printf("Jobs: %d, Operations per job: %d, Machines: %d\n\n",
           JOBS, OPS, MACHINES);

    printf("Job routings (machine, processing time):\n");
    for (j = 0; j < JOBS; j++) {
        printf("  Job %d:", j + 1);
        for (o = 0; o < OPS; o++)
            printf("  M%d(%d)", job[j][o].machine + 1, job[j][o].dur);
        printf("\n");
    }

    if (!solve(0, 0)) {
        printf("\nNo feasible schedule found.\n");
        return 1;
    }

    printf("\nFinal schedule:\n");
    printf("  %-5s %-4s %-8s %-7s %-7s %s\n",
           "Job", "Op", "Machine", "Start", "Finish", "Duration");
    printf("  %-5s %-4s %-8s %-7s %-7s %s\n",
           "---", "--", "-------", "-----", "------", "--------");
    for (j = 0; j < JOBS; j++) {
        for (o = 0; o < OPS; o++) {
            printf("  J%-4d O%-3d M%-7d %-7d %-7d %d\n",
                   j + 1, o + 1, job[j][o].machine + 1,
                   start[j][o], finish[j][o], job[j][o].dur);
            if (finish[j][o] > makespan)
                makespan = finish[j][o];
        }
    }

    printf("\nMachine timelines:\n");
    for (m = 0; m < MACHINES; m++) {
        int bs[JOBS * OPS], be[JOBS * OPS], bj[JOBS * OPS];
        int bo[JOBS * OPS], bn = 0;

        for (j = 0; j < JOBS; j++) {
            for (o = 0; o < OPS; o++) {
                if (job[j][o].machine != m)
                    continue;
                bs[bn] = start[j][o];
                be[bn] = finish[j][o];
                bj[bn] = j;
                bo[bn] = o;
                bn++;
            }
        }

        for (i = 0; i < bn - 1; i++) {
            for (k = i + 1; k < bn; k++) {
                if (bs[k] < bs[i]) {
                    int t;

                    t = bs[i]; bs[i] = bs[k]; bs[k] = t;
                    t = be[i]; be[i] = be[k]; be[k] = t;
                    t = bj[i]; bj[i] = bj[k]; bj[k] = t;
                    t = bo[i]; bo[i] = bo[k]; bo[k] = t;
                }
            }
        }

        printf("  M%d: ", m + 1);
        for (i = 0; i < bn; i++)
            printf("J%d-O%d[%d-%d] ", bj[i] + 1, bo[i] + 1,
                   bs[i], be[i]);
        printf("\n");
    }

    violations = 0;
    printf("\nConstraint check:\n");
    for (j = 0; j < JOBS; j++) {
        for (o = 1; o < OPS; o++) {
            if (start[j][o] < finish[j][o - 1]) {
                printf("  FAILED : precedence violated in Job %d\n", j + 1);
                violations++;
            } else {
                printf("  OK     : Job %d Op %d starts after Op %d ends\n",
                       j + 1, o + 1, o);
            }
        }
    }

    for (m = 0; m < MACHINES; m++) {
        for (j = 0; j < JOBS; j++) {
            for (o = 0; o < OPS; o++) {
                int j2, o2;

                if (job[j][o].machine != m)
                    continue;
                for (j2 = 0; j2 < JOBS; j2++) {
                    for (o2 = 0; o2 < OPS; o2++) {
                        if (job[j2][o2].machine != m)
                            continue;
                        if (j2 < j || (j2 == j && o2 <= o))
                            continue;
                        if (start[j][o] < finish[j2][o2] &&
                            start[j2][o2] < finish[j][o]) {
                            printf("  FAILED : overlap on M%d\n", m + 1);
                            violations++;
                        }
                    }
                }
            }
        }
        printf("  OK     : no overlapping operations on M%d\n", m + 1);
    }

    printf("\nMakespan: %d time units\n", makespan);
    printf("Search statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid schedule: precedence and machine constraints hold.\n");
    else
        printf("Invalid schedule: %d violation(s).\n", violations);

    return 0;
}










/* ============================================================
   PROBLEM 20
   Delivery Vehicle Assignment using CSP
   ------------------------------------------------------------
   A logistics company has five delivery vehicles and ten delivery
   locations. Each vehicle has a limited carrying capacity and
   certain delivery locations have time restrictions. Define
   delivery locations as variables and vehicles as domains,
   ensure vehicle capacity constraints are satisfied and delivery
   time restrictions are followed, then generate a valid
   vehicle-to-delivery assignment.
   ============================================================ */
#include <cstdio>
#include <cstring>
using namespace std;

#define LOCATIONS 10
#define VEHICLES  5
#define MAX_STOPS 3

const char *location[LOCATIONS] = {
    "L1 Grocery Store", "L2 Pharmacy", "L3 Book Shop",
    "L4 Bakery", "L5 Electronics", "L6 Furniture",
    "L7 Clothing", "L8 Stationery", "L9 Hardware",
    "L10 Restaurant"
};

int demand[LOCATIONS] = {20, 15, 25, 10, 30, 18, 22, 12, 16, 14};

/* 0 = Morning, 1 = Afternoon, 2 = Evening */
int window[LOCATIONS] = {0, 0, 1, 0, 2, 1, 2, 1, 2, 1};

const char *window_name[3] = {"Morning", "Afternoon", "Evening"};
const char *vehicle[VEHICLES] = {"V1", "V2", "V3", "V4", "V5"};

int capacity[VEHICLES] = {100, 80, 120, 60, 90};

/* vehicle availability per window */
int available[VEHICLES][3] = {
    {1, 1, 0},
    {1, 0, 1},
    {0, 1, 1},
    {1, 0, 0},
    {1, 1, 1}
};

int load[VEHICLES];
int stops[VEHICLES];
int assigned[LOCATIONS];
int order[LOCATIONS];
int attempts = 0;
int backtracks = 0;

int consistent(int l, int v)
{
    if (!available[v][window[l]])
        return 0;
    if (load[v] + demand[l] > capacity[v])
        return 0;
    if (stops[v] >= MAX_STOPS)
        return 0;
    return 1;
}

int solve(int k)
{
    int l, v;

    if (k == LOCATIONS)
        return 1;

    l = order[k];

    for (v = 0; v < VEHICLES; v++) {
        attempts++;
        if (consistent(l, v)) {
            assigned[l] = v;
            load[v] += demand[l];
            stops[v]++;

            if (solve(k + 1))
                return 1;

            load[v] -= demand[l];
            stops[v]--;
            assigned[l] = -1;
        }
    }

    backtracks++;
    return 0;
}

int main(void)
{
    int i, j, v, w, tmp, best, violations;
    int running[VEHICLES];

    for (i = 0; i < LOCATIONS; i++) {
        assigned[i] = -1;
        order[i] = i;
    }
    for (v = 0; v < VEHICLES; v++)
        running[v] = 0;
    for (v = 0; v < VEHICLES; v++) {
        load[v] = 0;
        stops[v] = 0;
    }

    /* locations with fewer eligible vehicles and larger demand first */
    for (i = 0; i < LOCATIONS; i++) {
        best = i;
        for (j = i + 1; j < LOCATIONS; j++) {
            int ej = 0, eb = 0;

            for (v = 0; v < VEHICLES; v++) {
                ej += available[v][window[order[j]]];
                eb += available[v][window[order[best]]];
            }
            if (ej < eb ||
                (ej == eb && demand[order[j]] > demand[order[best]]))
                best = j;
        }
        tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printf("DELIVERY VEHICLE ASSIGNMENT CSP\n");
    printf("-------------------------------\n");
    printf("Vehicles  : %d\n", VEHICLES);
    printf("Locations : %d\n", LOCATIONS);
    printf("Maximum stops per vehicle: %d\n\n", MAX_STOPS);

    printf("Vehicles:\n");
    for (v = 0; v < VEHICLES; v++) {
        printf("  %-3s capacity %3d, available:", vehicle[v], capacity[v]);
        for (w = 0; w < 3; w++)
            if (available[v][w])
                printf(" %s", window_name[w]);
        printf("\n");
    }

    printf("\nDelivery locations:\n");
    for (i = 0; i < LOCATIONS; i++)
        printf("  %-18s demand %2d, window %s\n",
               location[i], demand[i], window_name[window[i]]);

    if (!solve(0)) {
        printf("\nNo valid delivery assignment found.\n");
        return 1;
    }

    printf("\nFinal vehicle-to-delivery assignment:\n");
    printf("  %-18s %-7s %-11s %-8s %-9s %s\n",
           "Location", "Demand", "Window", "Vehicle", "Capacity", "Load after");
    printf("  %-18s %-7s %-11s %-8s %-9s %s\n",
           "--------", "------", "------", "-------", "--------", "----------");
    for (i = 0; i < LOCATIONS; i++) {
        v = assigned[i];
        running[v] += demand[i];
        printf("  %-18s %-7d %-11s %-8s %-9d %d\n",
               location[i], demand[i], window_name[window[i]],
               vehicle[v], capacity[v], running[v]);
    }

    printf("\nVehicle summary:\n");
    for (v = 0; v < VEHICLES; v++) {
        printf("  %-3s load %3d / %3d, stops %d :", vehicle[v], load[v],
               capacity[v], stops[v]);
        for (i = 0; i < LOCATIONS; i++)
            if (assigned[i] == v)
                printf(" %s", location[i]);
        printf("\n");
    }

    violations = 0;
    printf("\nConstraint check:\n");
    for (i = 0; i < LOCATIONS; i++) {
        v = assigned[i];

        if (v < 0) {
            printf("  FAILED : %s is unassigned\n", location[i]);
            violations++;
            continue;
        }
        if (!available[v][window[i]]) {
            printf("  FAILED : %s is not available in the %s\n",
                   vehicle[v], window_name[window[i]]);
            violations++;
        }
        if (load[v] > capacity[v]) {
            printf("  FAILED : %s exceeds capacity\n", vehicle[v]);
            violations++;
        }
        if (stops[v] > MAX_STOPS) {
            printf("  FAILED : %s has too many stops\n", vehicle[v]);
            violations++;
        }
    }

    for (v = 0; v < VEHICLES; v++) {
        if (load[v] > capacity[v]) {
            printf("  FAILED : %s is overloaded\n", vehicle[v]);
            violations++;
        } else {
            printf("  OK     : %-3s load %d <= capacity %d\n",
                   vehicle[v], load[v], capacity[v]);
        }
    }

    for (i = 0; i < LOCATIONS; i++) {
        if (assigned[i] >= 0 && available[assigned[i]][window[i]])
            printf("  OK     : %-18s -> %s during %s\n",
                   location[i], vehicle[assigned[i]],
                   window_name[window[i]]);
    }

    printf("\nSearch statistics: %d attempts, %d backtracks.\n",
           attempts, backtracks);
    if (violations == 0)
        printf("Valid assignment: all locations assigned within capacity "
               "and time-window limits.\n");
    else
        printf("Invalid assignment: %d violation(s).\n", violations);

    return 0;
}
