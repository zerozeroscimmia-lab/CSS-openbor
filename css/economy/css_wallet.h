#ifndef CSS_WALLET_H
#define CSS_WALLET_H
#include <stdint.h>
#define CSS_WALLET_PLAYERS 4
#define CSS_WALLET_MAX 999999999u
typedef struct {
    uint32_t balance[CSS_WALLET_PLAYERS];
    unsigned multiplier;
    unsigned infinite;
} css_wallet;
static inline int css_wallet_valid_player(unsigned p) {
    return p < CSS_WALLET_PLAYERS;
}
static inline void css_wallet_init(css_wallet *w) {
    unsigned p;
    if (!w) return;
    for (p=0; p<CSS_WALLET_PLAYERS; ++p) w->balance[p]=0;
    w->multiplier=1; w->infinite=0;
}
static inline int css_wallet_set_multiplier(css_wallet *w, unsigned m) {
    if (!w || (m!=1 && m!=2 && m!=5 && m!=10)) return 0;
    w->multiplier=m; return 1;
}
static inline int css_wallet_set_infinite(css_wallet *w, int enabled) {
    if (!w) return 0;
    w->infinite=enabled!=0; return 1;
}
static inline int css_wallet_set(css_wallet *w, unsigned p, int64_t amount) {
    if (!w || !css_wallet_valid_player(p) || amount<0) return 0;
    w->balance[p]=(uint32_t)(amount>CSS_WALLET_MAX?CSS_WALLET_MAX:amount);
    return 1;
}
static inline uint32_t css_wallet_get(const css_wallet *w, unsigned p) {
    if (!w || !css_wallet_valid_player(p)) return 0;
    return w->infinite?CSS_WALLET_MAX:w->balance[p];
}
static inline int css_wallet_add(css_wallet *w, unsigned p, int64_t amount) {
    if (!w || !css_wallet_valid_player(p) || amount<0) return 0;
    if (amount>CSS_WALLET_MAX) amount=CSS_WALLET_MAX;
    return css_wallet_set(w,p,(int64_t)w->balance[p]+amount);
}
static inline int css_wallet_earn(css_wallet *w, unsigned p, int64_t amount) {
    if (!w || !css_wallet_valid_player(p) || amount<0) return 0;
    if (amount>CSS_WALLET_MAX) amount=CSS_WALLET_MAX;
    return css_wallet_add(w,p,amount*w->multiplier);
}
static inline int css_wallet_spend(css_wallet *w, unsigned p, int64_t amount) {
    if (!w || !css_wallet_valid_player(p) || amount<0 || amount>CSS_WALLET_MAX) return 0;
    if (w->infinite) return 1;
    if (amount>w->balance[p]) return 0;
    w->balance[p]-=(uint32_t)amount; return 1;
}
static inline void css_wallet_reset_cheats(css_wallet *w) {
    if (w) { w->multiplier=1; w->infinite=0; }
}
#endif
