"""Interpreter for the subset used in the included listing. No host eval."""
import math, re, operator
from pathlib import Path

ops={'=':operator.eq,'<>':operator.ne,'<':operator.lt,'>':operator.gt,
     '<=':operator.le,'>=':operator.ge,'+':operator.add,'-':operator.sub,
     '*':operator.mul,'/':operator.truediv,'AND':lambda a,b:a and b}
levels=[['AND'],['=','<>','<','>','<=','>='],['+','-'],['*','/']]
def run(seed,answers):
    labels,program={},[]
    for line in Path('original.bas').read_text().splitlines():
        no,s=line.split(' ',1)
        labels[no]=len(program)
        for part in re.split(r':(?=(?:[^"]*"[^"]*")*[^"]*$)',s):
            program.append((no,part.strip()))
    data,loops,stack,log={},[],[],[]
    answers=iter(answers)
    def rand(_):
        nonlocal seed
        seed=(1664525*seed+1013904223)%2**32
        return seed/2**32
    functions={'INT':math.floor,'TAB':lambda n:' '*(n-1),'ASC':ord,'CHR$':chr,
        'SGN':lambda x:(x>0)-(x<0),'SIN':math.sin,'COS':math.cos,'RND':rand,
        'LEFT$':lambda s,n:s[:n],'MID$':lambda s,i,n:s[i-1:i-1+n]}
    def value(s):
        tokens=re.findall(r'"[^"]*"|\d*\.?\d+|[A-Z]+\d*\$?|<=|>=|<>|\S',s)
        def take(): return tokens.pop(0)
        def expr(k=0):
            if k<len(levels):
                a=expr(k+1)
                while tokens and tokens[0] in levels[k]:
                    op=take()
                    a=ops[op](a,expr(k+1))
                return a
            t=take()
            if t.startswith('"'): return t[1:-1]
            if t=='(':
                a=expr()
                assert take()==')'
                return a
            if t.isdigit(): return int(t)
            if '.' in t: return float(t)
            if tokens and tokens[0]=='(':
                take()
                args=[expr()]
                while tokens[0]==',':
                    take()
                    args.append(expr())
                assert take()==')'
                if t in functions: return functions[t](*args)
                return data[t,tuple(args)]
            return data[t]
        result=expr()
        assert not tokens,s
        return result
    def key(s):
        if '(' not in s: return s
        name,indices=s[:-1].split('(',1)
        return name,tuple(value(i) for i in indices.split(','))
    pc=0
    for _ in range(500000):
        label,s=program[pc]
        pc+=1
        if s.startswith('IF '):
            test,s=s[3:].split(' THEN ')
            if not value(test):
                while pc<len(program) and program[pc][0]==label:pc+=1
                continue
        if s.startswith('ON '):
            which,choices=s[3:].split(' GOTO ')
            s=choices.split(',')[value(which)-1]
        if s.startswith('GOTO ') or s.isdigit(): pc=labels[s.split()[-1]]
        elif s.startswith('GOSUB '):
            stack.append(pc)
            pc=labels[s[6:]]
        elif s=='RETURN':pc=stack.pop()
        elif s.startswith('FOR '):
            name,limits=s[4:].split('=')
            start,end=limits.split(' TO ')
            data[name]=value(start)
            loops.append((name,value(end),pc))
        elif s.startswith('NEXT '):
            name,end,loop=loops[-1]
            data[name]+=1
            if data[name]<=end:pc=loop
            else:loops.pop()
        elif s.startswith('PRINT'):
            for item in re.findall(r'"[^"]*"|[^;\s]+',s[5:]):
                v=value(item)
                log.append(v if isinstance(v,str) else f'{v: .9g} ')
            if not s.endswith(';'):log.append('\n')
        elif s.startswith('INPUT '):
            if ';' in s: log.append(s.split('"')[1])
            log.append('? ')
            name=s.split(';')[-1].split()[-1]
            v=next(answers)
            data[name]=v if '$' in name else int(v)
        elif s.startswith(('DIM','REM')):continue
        elif s=='END':
            assert next(answers,None) is None
            return ''.join(log)
        else:
            name,rhs=s.split('=',1)
            data[key(name)]=value(rhs)
    raise RuntimeError('statement limit')

