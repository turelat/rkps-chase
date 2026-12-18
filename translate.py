"""Compile a small numeric rule language. Python supplies only the syntax parser."""
import ast
from pathlib import Path

ops = {'Add':'ADD','Sub':'SUB','Mult':'MUL','Div':'DIV','Mod':'MOD',
       'Lt':'LT','Gt':'GT','Eq':'EQ','NotEq':'NE','LtE':'LE','GtE':'GE'}
cells, sizes, entries, code = {}, {}, {}, []

def emit(op,arg=0):
    code.append((op,arg))
    return len(code)-1

def address(name,n=1):
    if name not in cells:
        cells[name]=sum(sizes.values())
        sizes[name]=n
    return cells[name]

def expr(x):
    if isinstance(x,ast.Constant) and isinstance(x.value,(int,float)):
        emit('CONST',x.value)
    elif isinstance(x,ast.Name):
        emit('GET',address(x.id))
    elif isinstance(x,ast.Subscript):
        expr(x.slice)
        emit('INDEX',sizes[x.value.id])
        emit('READ',cells[x.value.id])
    elif isinstance(x,ast.Compare) and len(x.ops)==1:
        expr(x.left)
        expr(x.comparators[0])
        emit(ops[type(x.ops[0]).__name__])
    elif isinstance(x,ast.BinOp):
        expr(x.left)
        expr(x.right)
        emit(ops[type(x.op).__name__])
    elif isinstance(x,ast.Call) and x.func.id in ('rnd','trunc','sign','sin','cos'):
        assert len(x.args)==(0 if x.func.id=='rnd' else 1)
        for arg in x.args: expr(arg)
        emit(x.func.id.upper())
    else:
        raise ValueError(ast.dump(x))

def block(body):
    for x in body:
        if isinstance(x,ast.Assign):
            target,=x.targets
            if isinstance(target,ast.Name):
                expr(x.value)
                emit('SET',address(target.id))
            else:
                expr(target.slice)
                expr(x.value)
                emit('CHECK',sizes[target.value.id])
                emit('WRITE',cells[target.value.id])
        elif isinstance(x,ast.Return):
            expr(x.value)
            emit('RET')
        elif isinstance(x,(ast.While,ast.If)):
            start=len(code)
            expr(x.test)
            branch=emit('JZ')
            block(x.body)
            if isinstance(x,ast.While):
                assert not x.orelse
                emit('JMP',start)
            if x.orelse:
                end=emit('JMP')
            code[branch]=('JZ',len(code))
            if x.orelse:
                block(x.orelse)
                code[end]=('JMP',len(code))
        else:
            raise ValueError(ast.dump(x))

for stmt in ast.parse(Path('rules.logic').read_text(encoding='utf8')).body:
    if isinstance(stmt,ast.Assign):
        address(stmt.targets[0].id,stmt.value.value)
    elif isinstance(stmt,ast.FunctionDef):
        entries[stmt.name]=len(code)
        for arg in stmt.args.args:address(arg.arg)
        block(stmt.body)
        assert code[-1][0]=='RET'
    else:
        raise ValueError(ast.dump(stmt))
lines=['/* Generated from rules.logic */',f'#define CELLS {sum(sizes.values())}']
lines.extend(f'#define V_{name} {addr}' for name,addr in cells.items())
lines.extend(f'#define FN_{name} {addr}' for name,addr in entries.items())
lines+=['static const Instruction program[] = {']
lines.extend('    {OP_%s, %s},'%(op,value) for op,value in code)
lines+=['};']
Path('program.h').write_text('\n'.join(lines)+'\n',encoding='ascii')
