// Seeded end-to-end obstacle runs. Each child uses a separate local server.
// TEST_UNTIL_ERROR=1 repeats with deterministic wall/stair dimensions until a
// case fails; TEST_SEED selects the sequence and TEST_START_CASE replays from
// a numbered case. A failure can be a bad fixture (e.g. the character missed a
// wall), so inspect the child error before classifying it as network desync.
// The movement test reports matched positions and the last server report
// separately: the latter also exposes missing reports during a server stall.
'use strict';
const { spawn } = require('child_process');
const path = require('path');

const candidate=process.argv[2];
if (!candidate) throw new Error('Pass the candidate build directory');
let state=(Number(process.env.TEST_SEED)||20261210) >>> 0;
const seed=state;
const startCase=Math.max(1,Math.floor(Number(process.env.TEST_START_CASE)||1));
function random() { state=(Math.imul(state,1664525)+1013904223)>>>0; return state/4294967296; }
async function main() {
  console.log(`Obstacle seed ${seed}`);
  for(let i=0;process.env.TEST_UNTIL_ERROR || i<Math.max(4,startCase);i++) {
    const c={stairs:i%2===1, width:Math.round(64+random()*16),
      offset:Math.round(random()*10-5), rise:(0.6+random()*0.3).toFixed(2), stall:i%4===2};
    if(i+1<startCase) continue;
    console.log(`Obstacle ${i+1}: ${JSON.stringify(c)}`);
    const env={...process.env, TEST_CANDIDATE_SERVER:'1', TEST_PILLAR:'1',
      TEST_PILLAR_WIDTH:String(c.width), TEST_PILLAR_OFFSET:String(c.offset)};
    delete env.TEST_STAIRS; delete env.TEST_NO_STALL; delete env.TEST_STAIR_RISE;
    if(c.stairs) { env.TEST_STAIRS='1'; env.TEST_STAIR_RISE=c.rise; }
    if(!c.stall) env.TEST_NO_STALL='1';
    const result=await new Promise((resolve,reject)=>{
      const child=spawn(process.execPath,[path.join(__dirname,'test_mp_player_desync.cjs'),candidate],{env,stdio:'inherit'});
      child.once('error',reject); child.once('exit',(code,signal)=>resolve({code,signal}));
    });
    if(result.code!==0) throw new Error(`Obstacle ${i+1} failed: ${JSON.stringify(result)}`);
  }
  console.log('MP_RANDOM_OBSTACLES_PASS');
}
main().catch(e=>{console.error(e.stack || e);process.exitCode=1;});
