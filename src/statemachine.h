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

 #ifndef STATEMACHINE_H
 #define STATEMACHINE_H
 
 #include <stddef.h>
 #include <stdbool.h>
 
 /**
  * @brief 事件
  */
 struct event {
     int type;
     void *data;
 };
 
 struct state;
 
 /**
  * @brief 状态迁移
  */
 struct trans {
     int event;                                               // 触发事件
     bool (*guard_enter)(void *data, struct event *ev);       // 进入守卫，true=允许进入，false=跳过此条目
     struct state *next;                                      // 目标状态
     int (*guard_next)(void *data, struct event *ev);         // 下一跳守卫，返回 next_event（>0 继续，0 停止）
 };
 
 /**
  * @brief 状态
  */
 struct state {
     void *data;                         // 状态关联数据
     void (*on_enter)(void *data, struct event *ev);
     void (*on_action)(void *data, struct event *ev);
     void (*on_exit)(void *data, struct event *ev);
     struct trans *trans;                // 迁移表
     int trans_count;                    // 0 = 终态
 };
 
 /**
  * @brief 状态机实例
  */
 struct fsm {
     struct state *current;
     struct state *previous;
 };
 
 /**
  * @brief fsm_handle_event 返回值
  */
 enum fsm_ret {
     FSM_ERR_ARG = -2,          // 参数错误
     FSM_NO_CHANGE,             // 无匹配迁移或条件不满足
     FSM_CHANGED,               // 状态已改变
     FSM_SELF_LOOP,             // 自循环
     FSM_FINAL_REACHED,         // 到达终态
 };
 
 /**
  * @brief 初始化状态机
  * @param fsm 状态机实例
  * @param initial 初始状态
  */
 void fsm_init(struct fsm *fsm, struct state *initial);
 
 /**
  * @brief 向状态机发送事件
  * @param fsm 状态机实例
  * @param ev 事件
  * @return enum fsm_ret
  */
 int fsm_handle_event(struct fsm *fsm, struct event *ev);
 
 /**
  * @brief 获取当前状态
  * @param fsm 状态机实例
  * @return 当前状态指针，失败返回 NULL
  */
 struct state *fsm_current(struct fsm *fsm);
 
 /**
  * @brief 获取当前状态的 action 函数指针
  * @param fsm 状态机实例
  * @return action 函数指针，失败返回 NULL
  */
 static inline void (*fsm_current_action(struct fsm *fsm))(void *, struct event *)
 {
     if (!fsm || !fsm->current)
         return NULL;
     return fsm->current->on_action;
 }
 
 /**
  * @brief 获取上一个状态
  * @param fsm 状态机实例
  * @return 上一个状态指针，失败返回 NULL
  */
 struct state *fsm_previous(struct fsm *fsm);
 
 /**
  * @brief 状态机是否已停止
  * @param fsm 状态机实例
  * @return true 表示已到达终态
  */
 bool fsm_stopped(struct fsm *fsm);
 
 #endif // STATEMACHINE_H