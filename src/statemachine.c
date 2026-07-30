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

static struct state *find_next(struct state *state, int event_type,
                               struct event *ev, int *next_event)
{
    *next_event = 0;
    for (int i = 0; i < state->trans_count; i++) {
        struct trans *t = &state->trans[i];
        if (t->event != event_type)
            continue;
        if (t->guard_enter && !t->guard_enter(state->data, ev))
            continue;
        if (t->guard_next) {
            *next_event = t->guard_next(state->data, ev);
        }
        return t->next;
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

    bool changed = false;
    int event_type = ev->type;

    while (1) {
        int next_event = 0;
        struct state *next = find_next(fsm->current, event_type, ev, &next_event);
        if (!next) {
            if (!changed)
                return FSM_NO_CHANGE;
            return FSM_CHANGED;
        }

        changed = true;

        if (fsm->current->on_exit)
            fsm->current->on_exit(fsm->current->data, ev);

        fsm->previous = fsm->current;
        fsm->current = next;

        if (next->on_enter)
            next->on_enter(next->data, ev);

        if (next->on_action)
            next->on_action(next->data, ev);

        if (next_event == 0)
            return FSM_CHANGED;

        event_type = next_event;
    }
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