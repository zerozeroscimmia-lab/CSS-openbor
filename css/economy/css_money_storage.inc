#include "css_wallet.h"
#include <errno.h>
#include <unistd.h>
static css_wallet css_money_wallet = {{0,0,0,0},1,0};
static int css_money_loaded, css_money_blocked, css_money_write_error;
static uint32_t css_money_saved[4];
static unsigned css_money_last_attempt;
static char css_money_path[MAX_BUFFER_LEN];
static void css_money_load(void)
{
    char base[MAX_BUFFER_LEN]={0};
    const unsigned char *key;
    uint64_t hash=UINT64_C(14695981039346656037);
    FILE *f;
    unsigned long v[4];
    unsigned char buf[16384];
    size_t got,k;
    int i,n;
    char extra;
    if(css_money_loaded) return;
    css_money_loaded=1;
    css_wallet_init(&css_money_wallet);
    key=(const unsigned char *)packfile;
    if(!key || !*key) { css_money_blocked=1; return; }
    while(*key) { hash ^= *key++; hash *= UINT64_C(1099511628211); }
    f=fopen(packfile,"rb");
    if(!f) { css_money_blocked=1; return; }
    while((got=fread(buf,1,sizeof(buf),f))!=0)
        for(k=0;k<got;k++) { hash ^= buf[k]; hash *= UINT64_C(1099511628211); }
    if(ferror(f)) css_money_blocked=1;
    if(fclose(f)!=0) css_money_blocked=1;
    if(css_money_blocked) return;
    getBasePath(base,"Saves",0);
    n=snprintf(css_money_path,sizeof(css_money_path),"%sCSS_%016llx.csswallet",base,(unsigned long long)hash);
    if(n<0 || (size_t)n>=sizeof(css_money_path)) { css_money_blocked=1; return; }
    f=fopen(css_money_path,"rb");
    if(!f) { if(errno!=ENOENT) css_money_blocked=1; return; }
    if(fscanf(f,"CSSW1 %lu %lu %lu %lu %c",&v[0],&v[1],&v[2],&v[3],&extra)!=4) css_money_blocked=1;
    else {
        for(i=0;i<4;i++) if(v[i]>CSS_WALLET_MAX) css_money_blocked=1;
        if(!css_money_blocked) for(i=0;i<4;i++) { css_wallet_set(&css_money_wallet,i,v[i]); css_money_saved[i]=(uint32_t)v[i]; }
    }
    fclose(f);
    if(css_money_blocked) printf("CSS wallet: invalid save; preserving original\n");
}
static void css_money_save(void)
{
    char tmp[MAX_BUFFER_LEN];
    FILE *f;
    int n,ok;
    if(!css_money_loaded || css_money_blocked || !memcmp(css_money_saved,css_money_wallet.balance,sizeof(css_money_saved))) return;
    n=snprintf(tmp,sizeof(tmp),"%s.tmp",css_money_path);
    if(n<0 || (size_t)n>=sizeof(tmp)) { css_money_write_error=1; return; }
    f=fopen(tmp,"wb");
    if(!f) { css_money_write_error=1; printf("CSS wallet: cannot open temporary save\n"); return; }
    ok=fprintf(f,"CSSW1 %u %u %u %u\n",(unsigned)css_money_wallet.balance[0],(unsigned)css_money_wallet.balance[1],(unsigned)css_money_wallet.balance[2],(unsigned)css_money_wallet.balance[3])>0;
    if(fflush(f)!=0 || fsync(fileno(f))!=0) ok=0;
    if(fclose(f)!=0) ok=0;
    if(!ok || rename(tmp,css_money_path)!=0) { css_money_write_error=1; remove(tmp); printf("CSS wallet: save failed\n"); }
    else { css_money_write_error=0; memcpy(css_money_saved,css_money_wallet.balance,sizeof(css_money_saved)); }
}

static void css_money_autosave(void)
{
    unsigned now;
    if(!css_money_loaded || css_money_blocked) return;
    if(!memcmp(css_money_saved,css_money_wallet.balance,sizeof(css_money_saved))) return;
    now=timer_gettick();
    if((unsigned)(now-css_money_last_attempt)<5000u) return;
    css_money_last_attempt=now;
    css_money_save();
}
