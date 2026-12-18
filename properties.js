// Reproducible property checks against the actual game embedded in index.html.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const data = fs.readFileSync('index.html','utf8').match(/atob\('([^']+)'/)[1];
const moduleBytes = Buffer.from(data, 'base64');
const g = new WebAssembly.Instance(new WebAssembly.Module(moduleBytes),{env:Math}).exports;
let state = 123456;
function draw(n) {
  state = (Math.imul(1664525,state)+1013904223)>>>0;
  return Math.floor(state*n/4294967296);
}
function board(){return Array.from({length:200},(_,i)=>g.cell(i))}
for(let seed=1;seed<=1000;seed++){
  g.init(seed);
  g.setup(0);
  const original=board();
  assert.equal(original.filter(c=>c===43).length,5);
  assert.equal(original.filter(c=>c===42).length,1);
  let live=5;
  for(let turn=0;turn<60;turn++){
    const result=g.step(draw(10));
    assert(result>=0 && result<=3);
    const cells=board();
    for(let i=0;i<200;i++){
      if(i<20||i>=180||i%20===0||i%20===19)assert.equal(cells[i],88);
      assert.equal(cells[i]===88,original[i]===88);
    }
    const now=g.active();
    assert(now<=live && now>=0);
    live=now;
    if(result===1)assert.equal(now,0);
    if(result!==0)break;
    assert.equal(cells.filter(c=>c===42).length,1);
    assert(now>0);
  }
  g.setup(1);
  assert.deepEqual(board(),original);
  assert.equal(g.active(),5);
}
console.log('1000 generated boards: OK');
