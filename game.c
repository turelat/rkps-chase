static unsigned state;
void init(unsigned s) { state=s; }
static double rnd(void) {
    state=1664525u*state+1013904223u;
    return state/4294967296.0;
}

static char field[200], saved[200];
static int player, bots[5], initial[6];
int cell(int i) {return field[i];}
int active(void) {
    int count=0;
    for(int i=0;i<5;i++) count+=field[bots[i]]!='X';
    return count;
}
static int jump(void) {
    int row=1+(int)(rnd()*8);
    return row*20+1+(int)(rnd()*18);
}
void setup(int same) {
    if(!same) {
        for(int i=0;i<200;i++) {
            int hazard=(int)(rnd()*10)==5;
            saved[i]=(hazard||i<20||i>=180||i%20==0||i%20==19)?'X':' ';
        }
        for(int j=0;j<6;j++){
            int t;
            do { t=jump(); } while(saved[t]!=' ');
            initial[j]=t;
            saved[t]=j?'+':'*';
        }
    }
    for(int i=0;i<200;i++) field[i]=saved[i];
    player=initial[0];
    for(int i=0;i<5;i++) bots[i]=initial[i+1];
}
static int sign(int x) {return (x>0)-(x<0);}
// 0 continue, 1 win, 2 caught, 3 shock, 4 surrender
int step(int key) {
    static const int shift[]={0,19,20,21,-1,0,1,-21,-20,-19,0};
    if(key<0) return 4;
    if(key>10) return 0;
    int dest=key?player+shift[key]:jump();
    if(field[dest]=='X') return 3;
    field[player]=' ';
    field[dest]='*';
    player=dest;
    // 940-1130: interceptors move in order, even when coordinates coincide.
    for(int i=0;i<5;i++) {
        int old=bots[i];
        if(field[old]=='X') continue;
        int next=old+20*sign(player/20-old/20)+sign(player%20-old%20);
        if(field[next]=='*') return 2;
        if(field[next]==' ') field[next]='+';
        field[old]=' ';
        bots[i]=next;
    }
    for(int i=0;i<5;i++) if(field[bots[i]]==' ') field[bots[i]]='+';
    return active()?0:1;
}
#ifndef __wasm__
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static char answer[128];
static int yes(const char *question) {
    printf("%s? ",question);
    fflush(stdout);
    if (!fgets(answer,sizeof answer,stdin)) exit(0);
    return answer[0]=='Y';
}
int main(int argc,char **argv) {
    init(argc>1?strtoul(argv[1],0,10):(unsigned)time(NULL));
    puts("                         CHASE\n                   CREATIVE COMPUTING\n                 MORRISTOWN, NEW JERSEY\n\n\n\n"
         "YOU ARE WITHIN THE WALLS OF A HIGH VOLTAGE MAZE\nTHERE ARE FIVE SECURITY MACHINES TRYING TO DESTROY YOU\n"
         "YOU ARE THE '*'  THE INTERCEPTORS ARE THE '+'\nTHE AREAS MARKED 'X' ARE HIGH VOLTAGE\n"
         "YOUR ONLY CHANCE FOR SURVIVAL IS TO MANEUVER EACH\nINTERCEPTOR INTO AN 'X'.-----GOOD LUCK-----\n"
         "MOVES ARE   7.8.9\n            4.*.6\n            1.2.3\n\n10 = NO MOVE FOR THE REST OF THE GAME\n"
         "-1 = GAVE UP, SITUATION HOPELESS.\n 0 = A TREMENDOUS (BUT UNFORTUNATELY RANDOM) LEAP\n");
    int same=0;
    do {
        setup(same);
        int key=0,result;
        do {
            for(int i=0;i<200;i++){ putchar(field[i]); if(i%20==19) puts(""); }
            if(key==10) puts("");
            else {
                do {
                    printf("? "); fflush(stdout);
                    if(!fgets(answer,sizeof answer,stdin)) return 0;
                } while(sscanf(answer,"%d",&key)!=1||key>10);
                if(!key) puts("$6,000,000 JUMP!!!");
            }
            result=step(key);
        } while(!result);
        if(result==1) puts("YOU HAVE DESTROYED ALL YOUR OPPONENTS - THE GAME IS YOURS");
        else if(result==3) puts("HIGH VOLTAGE!!!!!!!!!!\n***** ZAP *****  YOU'RE DEAD!!!\n");
        else {
            if(result==4) puts("GIVE UP, EH.");
            puts("*** YOU HAVE BEEN DESTROYED BY A LUCKY COMPUTER ***");
        }
        if(!yes("ANOTHER GAME (Y/N)")||answer[1]!='\n') break;
        same=yes("SAME SETUP (Y/N)")&&answer[1]=='\n';
    } while(1);
    return 0;
}
#endif
