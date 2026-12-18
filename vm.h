/* Stack machine for translated numeric scripts. No platform I/O. */
typedef enum {
    OP_CONST, OP_GET, OP_SET, OP_INDEX, OP_CHECK, OP_READ, OP_WRITE,
    OP_JZ, OP_JMP, OP_RET, OP_RND, OP_TRUNC, OP_SIGN, OP_SIN, OP_COS,
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD, OP_LT, OP_GT, OP_EQ, OP_NE, OP_LE, OP_GE
} Op;
typedef struct { Op op; double arg; } Instruction;
#include "program.h"
static double mem[CELLS];

static int run(unsigned pc) {
    double stack[64];
    int sp=0;
    for(unsigned budget=2000000;budget;--budget) {
        if(pc>=sizeof program/sizeof program[0] || sp>=63) break;
        const Instruction *ins=&program[pc++];
        int a=(int)ins->arg;
        switch(ins->op) {
        case OP_CONST: stack[sp++]=ins->arg; break;
        case OP_GET: stack[sp++]=mem[a]; break;
        case OP_RND: stack[sp++]=rnd(); break;
        case OP_JMP: pc=a; break;
        default: {
            if(!sp) return -1;
            double b=stack[--sp];
            switch(ins->op) {
            case OP_RET: return (int)b;
            case OP_SET: mem[a]=b; break;
            case OP_JZ: if(!b) pc=a; break;
            case OP_INDEX: if(!(b>=0 && b<a)) return -1; ++sp; break;
            case OP_READ: stack[sp++]=mem[a+(int)b]; break;
            case OP_TRUNC: stack[sp++]=(int)b; break;
            case OP_SIGN: stack[sp++]=(b>0)-(b<0); break;
#ifdef VM_TRIG
            case OP_SIN: stack[sp++]=sin(b); break;
            case OP_COS: stack[sp++]=cos(b); break;
#endif
            default: {
                if(!sp) return -1;
                double *lhs=&stack[sp-1];
                switch(ins->op) {
                case OP_CHECK: if(!(*lhs>=0 && *lhs<a))return -1; ++sp; break;
                case OP_WRITE: mem[a+(int)*lhs]=b; --sp; break;
                case OP_ADD: *lhs+=b; break;
                case OP_SUB: *lhs-=b; break;
                case OP_MUL: *lhs*=b; break;
                case OP_DIV: if(!b)return -1; *lhs/=b; break;
                case OP_MOD: if(!(int)b)return -1; *lhs=(int)*lhs%(int)b; break;
                case OP_LT: *lhs=*lhs<b; break;
                case OP_GT: *lhs=*lhs>b; break;
                case OP_EQ: *lhs=*lhs==b; break;
                case OP_NE: *lhs=*lhs!=b; break;
                case OP_LE: *lhs=*lhs<=b; break;
                case OP_GE: *lhs=*lhs>=b; break;
                default: return -1;
                }
            }}
        }}
    }
    return -1;
}
