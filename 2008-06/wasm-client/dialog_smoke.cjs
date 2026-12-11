const {chromium} = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const js = fs.readFileSync(path.resolve(__dirname, '../../../work/wasm-client/datamodel-probe/dialog-smoke.js'));
const server = http.createServer((req, res) => {
  if (req.url === '/dialog-smoke.js') { res.writeHead(200, {'Content-Type': 'text/javascript; charset=utf-8'}); res.end(js); }
  else { res.writeHead(200, {'Content-Type': 'text/html; charset=utf-8'}); res.end('<script>var Module={onRuntimeInitialized:()=>window.ready=true}</script><script src="/dialog-smoke.js"></script>'); }
});
(async () => {
  let browser;
  try {
    await new Promise(resolve => server.listen(0, '127.0.0.1', resolve));
    browser = await chromium.launch({executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true});
    const page = await browser.newPage();
    const errors = [];
    page.on('pageerror', error => errors.push(error.message));
    page.on('console', message => { if (message.type() === 'error') errors.push(message.text()); });
    await page.goto(`http://127.0.0.1:${server.address().port}/`);
    try { await page.waitForFunction(() => window.ready === true, null, {timeout: 5000}); }
    catch (error) { throw new Error(`Wasm initialization failed: ${errors.join('; ')}; ${error.message}`); }
    for (const accept of [true, false]) {
      const prompt = page.waitForEvent('dialog');
      const result = page.evaluate(() => Module._dialog_smoke());
      const dialog = await prompt;
      if (dialog.type() !== 'confirm' || !dialog.message().includes('starter pack')) throw new Error('Wrong dialog');
      if (accept) await dialog.accept(); else await dialog.dismiss();
      if (await result !== Number(accept)) throw new Error('Wrong confirmation result');
    }
    if (errors.length) throw new Error(errors.join('\n'));
    console.log('Wasm browser confirmation: PASS');
  } catch (error) { console.error(error); process.exitCode = 1; }
  finally { if (browser) await browser.close(); server.close(); }
})();
