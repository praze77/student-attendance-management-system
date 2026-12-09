const { chromium } = require('C:/Program Files/WindowsApps/OpenAI.CodexPrimaryRuntime.v26-1207-868-0_26.1207.868.0_x64__3k8sg7r9htsxt/dependencies/node/node_modules/playwright');
const path = require('path');
(async () => {
  const browser = await chromium.launch({channel:'msedge',headless:true});
  const page = await browser.newPage({viewport:{width:1280,height:900}});
  const errors=[];page.on('pageerror',e=>errors.push(e.message));
  await page.addInitScript(() => { window.fetch=async()=>({ok:true,json:async()=>({students:[],requests:[],alerts:[],sessions:0})}); });
  await page.goto('file:///'+path.resolve('ui/index.html').replaceAll('\\','/'));
  await page.locator('.hero-wordmark').waitFor();
  await page.screenshot({path:'homepage-preview.png',fullPage:true,animations:'disabled'});
  const result=await page.evaluate(()=>{const h=document.querySelector('.hero'),w=document.querySelector('.hero-wordmark');return {heroCenter:h.getBoundingClientRect().x+h.clientWidth/2,wordmarkCenter:w.getBoundingClientRect().x+w.clientWidth/2,stampCount:document.querySelectorAll('.stamp').length,tagline:document.querySelector('#tagline').textContent};});
  for(const id of ['students','attendance','summary','companion','requests','leaderboard','activity']){await page.evaluate(id=>location.hash=id,id);await page.waitForTimeout(60);}
  await page.setViewportSize({width:600,height:850});await page.evaluate(()=>location.hash='home');await page.waitForTimeout(100);
  result.mobileOverflow=await page.evaluate(()=>document.documentElement.scrollWidth>innerWidth);
  console.log(JSON.stringify({result,errors}));await browser.close();
})();
