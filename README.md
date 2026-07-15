# statemachine

一个轻量级的 C 语言有限状态机（FSM）库，无外部依赖，适用于嵌入式系统和通用 C 项目。

## 特性

- **零依赖**：仅依赖 C 标准库（`stddef.h`、`stdbool.h`）
- **轻量级**：核心代码不到 100 行，易于集成和移植
- **守卫条件**：支持带条件的迁移（guard），可在运行时动态决定目标状态
- **自动链式迁移**：状态内部触发的自动迁移会链式执行，直到稳定
- **生命周期回调**：每个状态支持 `on_enter`、`on_action`、`on_exit` 三个回调

## 核心概念

### 状态（state）

每个状态由以下部分组成：
- **迁移表（trans）**：定义该状态下可响应的事件及对应的目标状态
- **数据（data）**：与该状态关联的用户数据指针
- **回调函数**：`on_enter`（进入时）、`on_action`（执行动作）、`on_exit`（退出时）

### 迁移（trans）

每个迁移包含：
- **事件类型（event）**：触发该迁移的事件 ID
- **守卫（guard）**：条件判断函数，返回 `NULL` 表示不满足条件（不迁移），返回非空则跳转到对应状态。设为 `NULL` 表示无条件，使用 `next` 字段指定的目标状态
- **目标状态（next）**：当 `guard` 为 `NULL` 时的默认目标状态

### 事件（event）

事件包含类型 ID 和可选的数据指针，通过 `fsm_handle_event()` 发送给状态机。

## API

| 函数 | 说明 |
|------|------|
| `fsm_init(fsm, initial)` | 初始化状态机，设置初始状态并触发 `on_enter` 和 `on_action` |
| `fsm_handle_event(fsm, ev)` | 向状态机发送事件，返回迁移结果 |
| `fsm_current(fsm)` | 获取当前状态指针 |
| `fsm_previous(fsm)` | 获取上一个状态指针 |
| `fsm_current_action(fsm)` | 获取当前状态的 `on_action` 函数指针（内联函数） |
| `fsm_stopped(fsm)` | 判断状态机是否已到达终态（迁移表为空） |

### 返回值

| 枚举值 | 说明 |
|--------|------|
| `FSM_ERR_ARG` | 参数错误 |
| `FSM_NO_CHANGE` | 无匹配迁移或条件不满足 |
| `FSM_CHANGED` | 状态已改变 |
| `FSM_SELF_LOOP` | 自循环（保留） |
| `FSM_FINAL_REACHED` | 到达终态（保留） |

## 构建与使用

```bash
# 编译库
gcc -c src/statemachine.c -o statemachine.o

# 编译并运行测试
gcc -I src src/statemachine.c test/test.c -o test_demo
./test_demo
```

## 示例

```c
#include "statemachine.h"

// 定义事件
enum { EVT_GO = 1, EVT_BACK };

// 定义状态
static struct state state_a, state_b;

static void a_action(void *data, struct event *ev) {
    ev->type = EVT_GO;  // 自动触发下一事件
}

static struct trans a_trans[] = {
    {EVT_GO, NULL, &state_b},
};
static struct trans b_trans[] = {
    {EVT_BACK, NULL, &state_a},
};

static struct state state_a = {
    .trans = a_trans, .trans_count = 1,
    .on_action = a_action,
};
static struct state state_b = {
    .trans = b_trans, .trans_count = 1,
};

// 使用
struct fsm sm;
fsm_init(&sm, &state_a);
struct event ev = {.type = EVT_GO};
fsm_handle_event(&sm, &ev);  // A -> B
```

## 目录结构

```
statemachine/
├── src/
│   ├── statemachine.h    # 头文件
│   └── statemachine.c    # 实现
├── test/
│   └── test.c            # 测试示例
├── README.md
└── LICENSE.md
```

## 许可证

GNU General Public License v3.0，详见 [LICENSE.md](LICENSE.md)