/*
 * statemachine - 轻量级 C 语言有限状态机库
 * Copyright (C) 2026 cr4y0nSEC
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <stdio.h>
#include <stdlib.h>
#include "statemachine.h"

enum {
    EVT_CMD_A = 1,
    EVT_CMD_B,
    EVT_CMD_C,
    EVT_A_TO_B,
    EVT_A_TO_C,
    EVT_B_TO_IDLE,
    EVT_C_TO_IDLE,
};

static struct state state_idle;
static struct state state_a;
static struct state state_b;
static struct state state_c;

static void idle_enter(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[idle] enter\n");
}

static void idle_action(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[idle] action\n");
}

static void a_enter(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[A] enter\n");
}

static void a_action(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[A] action\n");
}

static void a_exit(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[A] exit\n");
}

static void b_enter(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[B] enter\n");
}

static void b_action(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[B] action\n");
}

static void b_exit(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[B] exit\n");
}

static void c_enter(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[C] enter\n");
}

static void c_action(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[C] action\n");
}

static void c_exit(void *data, struct event *ev)
{
    (void)data; (void)ev;
    printf("[C] exit\n");
}

static bool gd_e_a(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return true;
}

static bool gd_e_b(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return true;
}

static bool gd_e_c(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return true;
}

static bool gd_e_idle(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return true;
}

static int gd_n_mode(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return EVT_A_TO_B;
}

static int gd_n_b(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return EVT_B_TO_IDLE;
}

static int gd_n_c(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return EVT_C_TO_IDLE;
}

static int gd_n_stop(void *data, struct event *ev)
{
    (void)data; (void)ev;
    return 0;
}

static struct trans idle_trans[] = {
    {EVT_CMD_A, gd_e_a, &state_a, gd_n_mode},
    {EVT_CMD_B, gd_e_b, &state_b, gd_n_b},
    {EVT_CMD_C, gd_e_c, &state_c, gd_n_c},
};

static struct trans a_trans[] = {
    {EVT_A_TO_B, gd_e_b, &state_b, gd_n_b},
    {EVT_A_TO_C, gd_e_c, &state_c, gd_n_c},
};

static struct trans b_trans[] = {
    {EVT_B_TO_IDLE, gd_e_idle, &state_idle, gd_n_stop},
};

static struct trans c_trans[] = {
    {EVT_C_TO_IDLE, gd_e_idle, &state_idle, gd_n_stop},
};

static struct state state_idle = {
    .trans       = idle_trans,
    .trans_count = 3,
    .data        = NULL,
    .on_enter    = idle_enter,
    .on_action   = idle_action,
    .on_exit     = NULL,
};

static struct state state_a = {
    .trans       = a_trans,
    .trans_count = 2,
    .data        = NULL,
    .on_enter    = a_enter,
    .on_action   = a_action,
    .on_exit     = a_exit,
};

static struct state state_b = {
    .trans       = b_trans,
    .trans_count = 1,
    .data        = NULL,
    .on_enter    = b_enter,
    .on_action   = b_action,
    .on_exit     = b_exit,
};

static struct state state_c = {
    .trans       = c_trans,
    .trans_count = 1,
    .data        = NULL,
    .on_enter    = c_enter,
    .on_action   = c_action,
    .on_exit     = c_exit,
};

static const char *state_name(struct state *s)
{
    if (s == &state_idle) return "idle";
    if (s == &state_a)    return "A";
    if (s == &state_b)    return "B";
    if (s == &state_c)    return "C";
    return "unknown";
}

int main(void)
{
    struct fsm sm;
    struct event ev;

    printf("=== State Machine Demo ===\n");
    printf("chain: idle -> A -> B -> idle  (via guard chaining)\n\n");

    fsm_init(&sm, &state_idle);
    printf("initial state: %s\n\n", state_name(fsm_current(&sm)));

    int events[] = {EVT_CMD_A, EVT_CMD_B, EVT_CMD_C};
    const char *event_names[] = {"EVT_CMD_A", "EVT_CMD_B", "EVT_CMD_C"};

    for (int i = 0; i < 3; i++) {
        printf("--- send event: %s ---\n", event_names[i]);
        ev.type = events[i];
        ev.data = NULL;

        int ret = fsm_handle_event(&sm, &ev);
        printf("result: %s, current: %s\n\n",
               ret == FSM_CHANGED ? "FSM_CHANGED" : "FSM_NO_CHANGE",
               state_name(fsm_current(&sm)));

    }

    printf("=== Demo Finished ===\n");
    return 0;
}