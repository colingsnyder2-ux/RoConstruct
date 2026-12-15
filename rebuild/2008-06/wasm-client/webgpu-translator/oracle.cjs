// WebGL1 oracle capture: render oracle.html, readPixels -> out2/oracle.png (960x640, rows flipped).
// usage: node oracle.cjs [port]
const path = require('path'); const http = require('http'); const fs = require('fs');
const ROOT = path.resolve(__dirname, '../../../..');
const DIR = __dirname;
const PORT = parseInt(process.argv[2] || '18768', 10);
const MIME = { '.html':'text/html', '.js':'text/javascript' };
const server = http.createServer((req,res)=>{
  let p = decodeURIComponent(req.url.split('?')[0]); if(p==='/') p='/oracle.html';
  const file = path.join(DIR,p);
  if(!file.startsWith(DIR)||!fs.existsSync(file)){res.writeHead(404);return res.end('nf');}
  res.writeHead(200,{'Content-Type':MIME[path.extname(file)]||'application/octet-stream'});
  fs.createReadStream(file).pipe(res);
});
(async()=>{
  await new Promise(r=>server.listen(PORT,'127.0.0.1',r));
  let pw=null;
  for(const p of [process.env.PLAYWRIGHT_PATH, path.join(ROOT,'work/codejock-wasm/browser-test/node_modules/playwright'),'playwright'].filter(Boolean)){
    try{pw=require(p);break;}catch(e){}
  }
  if(!pw) throw new Error('playwright not found');
  const browser = await pw.chromium.launch({
    executablePath: process.env.EDGE_PATH||'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
    headless:true, args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
  const page = await browser.newPage({viewport:{width:1000,height:700}});
  const logs=[];
  page.on('console',m=>logs.push(`[console.${m.type()}] ${m.text()}`));
  page.on('pageerror',e=>logs.push(`[pageerror] ${e.message}`));
  await page.goto(`http://127.0.0.1:${PORT}/oracle.html`,{waitUntil:'load',timeout:60000});
  await page.waitForFunction(()=>window.__oracleReady===true,{timeout:30000});
  const url = await page.evaluate(()=>{
    const c=document.getElementById('c'); const gl=c.getContext('webgl');
    const w=c.width,h=c.height,a=new Uint8Array(w*h*4);
    gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_BYTE,a);
    const o=document.createElement('canvas'); o.width=w; o.height=h;
    const x=o.getContext('2d'), im=x.createImageData(w,h);
    for(let y=0;y<h;y++)for(let i=0;i<w*4;i++) im.data[y*w*4+i]=(i%4===3)?255:a[(h-1-y)*w*4+i];
    x.putImageData(im,0,0); return o.toDataURL('image/png');
  });
  const out=path.join(DIR,'out2','oracle.png');
  fs.writeFileSync(out, Buffer.from(url.split(',')[1],'base64'));
  console.log('oracle png:', out, fs.statSync(out).size);
  for(const l of logs) console.log(l);
  await browser.close(); server.close();
})().catch(e=>{console.error('ORACLE FAILED:', e&&e.stack||e); try{server.close();}catch(_){} process.exit(1);});
