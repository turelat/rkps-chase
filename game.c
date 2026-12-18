static unsigned state;
void init(unsigned s) { state=s; }
static double rnd(void) {
    state=1664525u*state+1013904223u;
    return state/4294967296.0;
}

#include "vm.h"
int cell(int i) {return (int)mem[V_field+i];}
int active(void) {return run(FN_active);}
void setup(int same) {mem[V_same]=same;run(FN_setup);}
int step(int key) {mem[V_key]=key;return run(FN_step);}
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
            for(int i=0;i<200;i++){ putchar(cell(i)); if(i%20==19) puts(""); }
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
