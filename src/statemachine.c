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

#include "statemachine.h"

static struct state *find_next(struct state *state, struct event *ev)
{
    for (int i = 0; i < state->trans_count; i++) {
        struct trans *t = &state->trans[i];
        if (t->event != ev->type)
            continue;
        if (!t->guard)
            return t->next;
        struct state *target = t->guard(state->data, ev);
        if (target)
            return target;
    }
    return NULL;
}

void fsm_init(struct fsm *fsm, struct state *initial)
{
    if (!fsm || !initial)
        return;

    fsm->current = initial;
    fsm->previous = NULL;

    struct event dummy = {.type = 0, .data = NULL};
    if (initial->on_enter)
        initial->on_enter(initial->data, &dummy);
    if (initial->on_action)
        initial->on_action(initial->data, &dummy);
}

int fsm_handle_event(struct fsm *fsm, struct event *ev)
{
    if (!fsm || !ev || !fsm->current)
        return FSM_ERR_ARG;

    struct state *cur = fsm->current;
    struct state *next = find_next(cur, ev);
    if (!next)
        return FSM_NO_CHANGE;

    if (cur->on_exit)
        cur->on_exit(cur->data, ev);

    cur = next;
    while (cur) {
        fsm->previous = fsm->current;
        fsm->current = cur;

        if (cur->on_enter)
            cur->on_enter(cur->data, ev);

        if (cur->on_action)
            cur->on_action(cur->data, ev);

        next = find_next(cur, ev);

        if (next && cur->on_exit)
            cur->on_exit(cur->data, ev);

        cur = next;
    }

    return FSM_CHANGED;
}

struct state *fsm_current(struct fsm *fsm)
{
    if (!fsm)
        return NULL;
    return fsm->current;
}

struct state *fsm_previous(struct fsm *fsm)
{
    if (!fsm)
        return NULL;
    return fsm->previous;
}

bool fsm_stopped(struct fsm *fsm)
{
    if (!fsm || !fsm->current)
        return true;
    return fsm->current->trans_count == 0;
}