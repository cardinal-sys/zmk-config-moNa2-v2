/* 回し始めの1段だけを早く出すスクロール倍率の計算（ハードに依存しない部分） */
#pragma once
#include <stdbool.h>
#include <stdint.h>

struct start_boost_state {
    int32_t acc[2]; /* 0: 横, 1: 縦 */
    int64_t last_ms;
    bool primed; /* true の間は start カウントで最初の1段を出す */
};

/* value（ボールの生の動き）を入れると、送る段数を返す */
static inline int32_t start_boost_step(struct start_boost_state *st, int axis, int32_t value,
                                       int64_t now_ms, int32_t divisor, int32_t start,
                                       int64_t idle_ms) {
    if (value == 0) {
        return 0;
    }
    if (now_ms - st->last_ms >= idle_ms) {
        st->acc[0] = 0;
        st->acc[1] = 0;
        st->primed = true;
    }
    st->last_ms = now_ms;

    if ((st->acc[axis] > 0 && value < 0) || (st->acc[axis] < 0 && value > 0)) {
        st->acc[axis] = 0; /* 向きを変えたら、たまった分は捨てる */
    }
    st->acc[axis] += value;

    if (st->primed) {
        int32_t magnitude = st->acc[axis] < 0 ? -st->acc[axis] : st->acc[axis];
        if (magnitude < start) {
            return 0;
        }
        int32_t first = st->acc[axis] > 0 ? 1 : -1;
        st->acc[axis] = 0;
        st->primed = false;
        return first;
    }

    int32_t out = st->acc[axis] / divisor;
    st->acc[axis] -= out * divisor;
    return out;
}
