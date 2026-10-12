typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int id;
    Point pos;          // nested struct
    int scores[3];      // array member
    int *extra;         // pointer member
} Player;

// A tiny static pool (no malloc/libc needed)
static Player pool[4];
static int pool_used = 0;

// Only writes fields: caller must be analysed to see the full struct
void player_init(Player *p, int id, int x, int y) {
    p->id = id;
    p->pos.x = x;
    p->pos.y = y;
    p->scores[0] = 0;
    p->scores[1] = 0;
    p->scores[2] = 0;
    p->extra = 0;
}

// Reads a different subset of fields
int player_total(const Player *p) {
    int sum = 0;
    for (int i = 0; i < 3; i++)
        sum += p->scores[i];
    return sum + p->pos.x + p->pos.y;
}

void player_add_score(Player *p, int slot, int value) {
    if (slot >= 0 && slot < 3)
        p->scores[slot] += value;
}

// pointer minus pointer -> number; pointer plus number -> pointer
int distance_in_pool(const Player *a, const Player *b) {
    return (int)(b - a);
}

Player *player_new(int id, int x, int y) {
    if (pool_used >= 4)
        return 0;
    Player *p = &pool[pool_used++];
    player_init(p, id, x, y);
    return p;
}

// Entry point that exercises everything across function calls
int run_test(int seed) {
    Player *a = player_new(1, seed, seed + 1);
    Player *b = player_new(2, seed * 2, seed * 3);
    if (!a || !b)
        return -1;

    player_add_score(a, 0, 10);
    player_add_score(a, 2, 5);
    player_add_score(b, 1, 7);

    int local[2];
    local[0] = player_total(a);
    local[1] = player_total(b);

    return local[0] + local[1] + distance_in_pool(a, b);
}
