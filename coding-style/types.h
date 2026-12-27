#include <fcntl.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_HEALTH 100
#define MAX_MANA 100

typedef enum { UP, DOWN, LEFT, RIGHT } direction_t;
typedef struct { bool locked; } door_t;
typedef struct { int width; int height; } map_t;
typedef struct { float x; float y; } point_t;
typedef struct { int nb_clients; } server_t;
typedef struct { int damage; } weapon_t;
typedef struct { int width; int height; } window_t;

typedef struct enemy_s {
    struct enemy_s *next;
} enemy_t;

typedef struct {
    char *name;
    bool alive;
    direction_t direction;
    int x, y, speed, level, score, combo, experience;
    int health, max_health, mana, max_mana, attack, defense;
    int nb_keys, nb_coins, nb_potions;
    void *weapon, *armor, *quest, *pet, *inventory;
} player_t;

bool is_vowel(char c);
bool is_word_end(char c);
int start_game(void);
void *create_inventory(void);
void draw_player(player_t *player);
void kill_player(player_t *player);
void move_player(player_t *player);
void my_put_nbr(int nb);
void my_putchar(char c);
void my_putstr(char const *str);
void put_pixel(window_t *window, int x, int y);
void read_map(map_t *map, int fd);
