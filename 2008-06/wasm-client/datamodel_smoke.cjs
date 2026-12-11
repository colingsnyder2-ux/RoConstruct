const {chromium} = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const js = fs.readFileSync(process.env.WASM_SMOKE_JS || path.resolve(__dirname, '../../../work/wasm-client/datamodel-probe/datamodel-browser.js'));
const expected = process.env.WASM_SMOKE_PASS || 'DATAMODEL_CREATE_PASS';
const server = http.createServer((req, res) => {
  res.setHeader('Cross-Origin-Opener-Policy', 'same-origin');
  res.setHeader('Cross-Origin-Embedder-Policy', 'require-corp');
  if (req.url === '/datamodel.js') { res.writeHead(200, {'Content-Type': 'text/javascript; charset=utf-8'}); res.end(js); }
  else {
    res.writeHead(200, {'Content-Type': 'text/html; charset=utf-8'});
    res.end('<script src="/datamodel.js"></script><script>createDataModelModule().catch(function (e) { console.error("DATAMODEL_SMOKE_LOAD_FAIL " + e); });</script>');
  }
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
    const pass = page.waitForEvent('console', {predicate: message => message.text() === expected, timeout: 30000});
    await page.goto(`http://127.0.0.1:${server.address().port}/`);
    try { await pass; } catch (error) { throw new Error(`DataModel browser test failed: ${errors.join('; ')}; ${error.message}`); }
    if (errors.length) throw new Error(errors.join('\n'));
    console.log(`Wasm browser ${expected}: PASS`);
  } catch (error) { console.error(error); process.exitCode = 1; }
  finally { if (browser) await browser.close(); server.close(); }
})();
