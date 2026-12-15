// Screenshot the T1 gate with Playwright + Edge (swiftshader), like spike.
// Usage: node capture.cjs [port] [waitMs]  -> out/t1.png (+ t1_a.png, t1_b.png)
const path = require('path');
const http = require('http');
const fs = require('fs');
const ROOT = path.resolve(__dirname, '../../../..');
const MODE = process.argv[4] || 't1';
const OUT = path.join(__dirname, MODE === 't2' ? 'out2' : MODE === 't3' ? 'out3' : 'out');
const PORT = parseInt(process.argv[2] || '18766', 10);
const WAIT = parseInt(process.argv[3] || '8000', 10);
const MIME = { '.html':'text/html', '.js':'text/javascript', '.wasm':'application/wasm', '.png':'image/png' };
const server = http.createServer((req,res)=>{
  let p = decodeURIComponent(req.url.split('?')[0]);
  if (p==='/') p='/index.html';
  const file = path.join(OUT,p);
  if (!file.startsWith(OUT)||!fs.existsSync(file)){res.writeHead(404);return res.end('nf');}
  res.writeHead(200,{'Content-Type':MIME[path.extname(file)]||'application/octet-stream'});
  fs.createReadStream(file).pipe(res);
});
(async()=>{
  await new Promise(r=>server.listen(PORT,'127.0.0.1',r));
  const url=`http://127.0.0.1:${PORT}/index.html`;
  console.log('serving',url);
  let pw=null;
  for (const p of [process.env.PLAYWRIGHT_PATH,
    path.join(ROOT,'work/codejock-wasm/browser-test/node_modules/playwright'),'playwright'].filter(Boolean)){
    try{pw=require(p);break;}catch(e){}
  }
  if(!pw) throw new Error('playwright not found');
  const gpuArgs = process.env.REAL_GPU
    ? ['--enable-unsafe-webgpu']
    : ['--enable-unsafe-webgpu','--enable-features=Vulkan,WebGPUDeveloperFeatures',
       '--use-vulkan=swiftshader','--disable-vulkan-surface'];
  const browser = await pw.chromium.launch({
    executablePath: process.env.EDGE_PATH||'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
    headless:true,
    args:gpuArgs});
  const page = await browser.newPage({viewport:{width:1280,height:900}});
  const logs=[];
  page.on('console',m=>logs.push(`[console.${m.type()}] ${m.text()}`));
  page.on('pageerror',e=>logs.push(`[pageerror] ${e.message}`));
  page.on('requestfailed',r=>logs.push(`[reqfail] ${r.url()} ${r.failure()&&r.failure().errorText}`));
  await page.goto(url,{waitUntil:'load',timeout:60000});
  console.log('navigator.gpu:', JSON.stringify(await page.evaluate(()=>({gpu:!!navigator.gpu,ua:navigator.userAgent})).catch(e=>({err:String(e)}))));
  let status=''; const t0=Date.now();
  while(Date.now()-t0<WAIT){
    status=await page.evaluate(()=>{const el=document.getElementById('status');return el?el.textContent:'';}).catch(()=>'');
    if(/ready|failed|lost/i.test(status)) break;
    await page.waitForTimeout(400);
  }
  console.log('status at ready:',status);
  await page.waitForTimeout(1200);
  const stem = MODE === 't2' ? 't2' : MODE === 't3' ? 't3' : 't1';
  await page.screenshot({path:path.join(OUT,stem+'_a.png'),type:'png'});
  await page.waitForTimeout(2500);
  await page.screenshot({path:path.join(OUT,stem+'_b.png'),type:'png'});
  if (MODE === 't2' || MODE === 't3') {
    // canvas-only capture for the region diff (exact backing-store coordinates)
    const c = await page.$('#canvas');
    await c.screenshot({path:path.join(OUT,'canvas_'+MODE+'.png'),type:'png'});
  }
  const png=path.join(OUT,stem+'.png');
  await page.screenshot({path:png,type:'png'});
  status=await page.evaluate(()=>{const el=document.getElementById('status');return el?el.textContent:'';}).catch(()=>'');
  console.log('final #status:',status);
  console.log('screenshot:',png,fs.statSync(png).size,'bytes');
  console.log('--- console/page logs ---');
  for(const l of logs) console.log(l);
  if(!logs.length) console.log('(none)');
  await browser.close(); server.close();
})().catch(e=>{console.error('CAPTURE FAILED:',e&&e.stack||e);try{server.close();}catch(_){}process.exit(1);});
