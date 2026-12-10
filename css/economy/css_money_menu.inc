/* Draft: include after engine menu helpers and before css_advanced_menu.
 * Wallet persistence hooks; native shop adapter not implemented.
 */
#include "css_wallet.h"

static void css_money_menu(void)
{
    int sel=0, p=0, quit=0;
    unsigned amount=10000;
    css_money_load();
    bothnewkeys=0;
    while(!quit && cheats && !forcecheatsoff)
    {
        int page=sel/4;
        _menutextm(2,-5,0,"CSS Money Cheats");
        _menutextm(0,-4,0,"P%d | CSS $%d | %d/2",p+1,(int)css_wallet_get(&css_money_wallet,p),page+1);
        if(!page)
        {
            _menutextm(sel==0,-2,0,"Player: P%d",p+1);
            _menutextm(sel==1,-1,0,"Infinite Money: %s",css_money_wallet.infinite?"On":"Off");
            _menutextm(sel==2,0,0,"Money Multiplier: x%u",css_money_wallet.multiplier);
            _menutextm(sel==3,1,0,"Amount: %u",amount);
        }
        else
        {
            _menutextm(sel==4,-2,0,"Add Money");
            _menutextm(sel==5,-1,0,"Set Money");
            _menutextm(sel==6,0,0,"Reset Money Cheats");
            _menutextm(sel==7,1,0,"Back");
        }
        _menutextm(0,2,0,css_money_blocked?"Save blocked":css_money_write_error?"Save failed":"CSS wallet only");
        _menutextm(0,3,0,"ESC: Back / A: Confirm");
        update(level!=NULL,0);
        if(!cheats || forcecheatsoff) break;
        if(bothnewkeys & FLAG_ESC) quit=1;
        else if(bothnewkeys & FLAG_MOVEUP) sel=(sel+7)%8;
        else if(bothnewkeys & FLAG_MOVEDOWN) sel=(sel+1)%8;
        else if(bothnewkeys & (FLAG_MOVELEFT|FLAG_MOVERIGHT|FLAG_ANYBUTTON))
        {
            int left=(bothnewkeys & FLAG_MOVELEFT)!=0;
            int action=(bothnewkeys & FLAG_ANYBUTTON)!=0;
            switch(sel)
            {
                case 0: p=(p+(left?3:1))%4; break;
                case 1:
                    if(!css_money_blocked) {
                        css_wallet_set_infinite(&css_money_wallet,!css_money_wallet.infinite);
                        printf("CSS wallet: P%d infinite=%u effective=%u real=%u\n",p+1,css_money_wallet.infinite,(unsigned)css_wallet_get(&css_money_wallet,p),(unsigned)css_money_wallet.balance[p]);
                    } else printf("CSS wallet: infinite toggle blocked by storage\n");
                    break;
                case 2: {
                    unsigned m=css_money_wallet.multiplier;
                    if(!css_money_blocked) css_wallet_set_multiplier(&css_money_wallet,left?(m==1?10:m==10?5:m==5?2:1):(m==1?2:m==2?5:m==5?10:1));
                    break;
                }
                case 3: amount=left?(amount==1000?1000000:amount/10):(amount==1000000?1000:amount*10); break;
                case 4: if(action && !css_money_blocked) css_wallet_add(&css_money_wallet,p,amount); break;
                case 5: if(action && !css_money_blocked) css_wallet_set(&css_money_wallet,p,amount); break;
                case 6: if(action) css_wallet_reset_cheats(&css_money_wallet); break;
                case 7: if(action) quit=1; break;
            }
        }
    }
    css_money_save();
    bothnewkeys=0;
}
