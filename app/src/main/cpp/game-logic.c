// game-logic.c
// PURE C GAME LOGIC - NO ANDROID, NO JNI, NO BULLSHIT!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "game-logic.h"




// ==================== GAME STATE ====================
typedef struct {
    int score;
    int level;
    int player_x;
    int player_y;
    int target_x;
    int target_y;
    int game_running;
} GameState;

GameState game_state;

// ==================== CORE GAME FUNCTIONS ====================


void game_init(void) {
    srand(time(NULL));
    game_state.score = 0;
    game_state.level = 1;
    game_state.game_running = 1;
    game_state.player_x = 0;
    game_state.player_y = 0;
    game_state.target_x = rand() % 100;
    game_state.target_y = rand() % 100;
}

const char* game_get_title() {
    return "🚀 C MASTER GAME 🔥";
}

int game_get_score() {
    return game_state.score;
}

int game_get_level() {
    return game_state.level;
}

// ==================== GAME MECHANICS ====================
void game_move_player(int dx, int dy) {
    game_state.player_x += dx;
    game_state.player_y += dy;

    // Boundary check
    if (game_state.player_x < 0) game_state.player_x = 0;
    if (game_state.player_x > 100) game_state.player_x = 100;
    if (game_state.player_y < 0) game_state.player_y = 0;
    if (game_state.player_y > 100) game_state.player_y = 100;
}

const char* game_check_collision() {
    // Calculate distance to target
    int dx = game_state.player_x - game_state.target_x;
    int dy = game_state.player_y - game_state.target_y;
    float distance = sqrt(dx*dx + dy*dy);

    if (distance < 5.0f) {
        game_state.score += 100;
        game_state.level++;
        game_state.target_x = rand() % 100;
        game_state.target_y = rand() % 100;
        return "🎉 TARGET CAPTURED! +100 points";
    }

    if (distance < 15.0f) {
        return "🔥 GETTING HOT!";
    }

    if (distance < 30.0f) {
        return "💨 You're close...";
    }

    return "❌ Keep searching...";
}

void game_update() {
    // Simple AI movement (random walk)
    static int ai_timer = 0;
    ai_timer++;

    if (ai_timer > 10) {
        game_state.target_x += (rand() % 7) - 3;
        game_state.target_y += (rand() % 7) - 3;
        ai_timer = 0;

        // Keep target in bounds
        if (game_state.target_x < 0) game_state.target_x = 0;
        if (game_state.target_x > 100) game_state.target_x = 100;
        if (game_state.target_y < 0) game_state.target_y = 0;
        if (game_state.target_y > 100) game_state.target_y = 100;
    }
}

// ==================== DEBUG INFO ====================
void game_print_debug() {
    printf("Player: (%d, %d)\n", game_state.player_x, game_state.player_y);
    printf("Target: (%d, %d)\n", game_state.target_x, game_state.target_y);
    printf("Score: %d | Level: %d\n", game_state.score, game_state.level);
}

// ==================== MINI-GAMES ====================
int game_guess_number(int guess) {
    static int secret_number = 0;
    static int attempts = 0;

    if (secret_number == 0) {
        secret_number = rand() % 100 + 1;
        attempts = 0;
    }

    attempts++;

    if (guess < secret_number) {
        return -1; // Too low
    } else if (guess > secret_number) {
        return 1;  // Too high
    } else {
        int score_earned = 500 - (attempts * 10);
        if (score_earned < 100) score_earned = 100;
        game_state.score += score_earned;

        int old_secret = secret_number;
        secret_number = 0; // Reset for next game

        return old_secret; // Return the correct number
    }
}

// ==================== UTILITY FUNCTIONS ====================
int game_add_numbers(int a, int b) {
    return a + b;
}

float game_calculate_distance(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return sqrt(dx*dx + dy*dy);
}
