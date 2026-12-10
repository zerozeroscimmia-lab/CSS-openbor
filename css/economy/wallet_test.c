#include "css_wallet.h"
#include <assert.h>
int main(void) {
 css_wallet w; css_wallet_init(&w);
 assert(css_wallet_get(&w,0)==0);
 assert(css_wallet_set_multiplier(&w,10));
 assert(css_wallet_earn(&w,0,100));
 assert(css_wallet_get(&w,0)==1000);
 assert(css_wallet_get(&w,1)==0);
 assert(!css_wallet_spend(&w,0,1001));
 assert(css_wallet_spend(&w,0,100));
 assert(css_wallet_set_infinite(&w,1));
 assert(css_wallet_spend(&w,0,999999999));
 css_wallet_reset_cheats(&w);
 assert(css_wallet_get(&w,0)==900);
 assert(css_wallet_earn(&w,0,INT64_MAX));
 assert(css_wallet_get(&w,0)==CSS_WALLET_MAX);
 assert(!css_wallet_set(&w,0,-1));
 assert(!css_wallet_add(&w,4,1));
 assert(!css_wallet_set_multiplier(&w,3));
 assert(!css_wallet_spend(&w,0,-1));
 return 0;
}
