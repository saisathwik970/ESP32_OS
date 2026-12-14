// ESP32 Mobile OS - web UI (served from flash, no filesystem needed)
#pragma once
#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0b1020">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>ESP32 OS</title>
<style>
:root{--bg:#0b1020;--card:#161d33;--card2:#1e2745;--fg:#e8ecf8;--mut:#8b95b8;--acc:#5b8cff;--ok:#34d399;--bad:#f87171}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0;height:100%;background:#05070f;color:var(--fg);font:15px/1.4 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
#phone{position:relative;width:100%;max-width:430px;height:100vh;height:100dvh;max-height:930px;margin:0 auto;overflow:hidden;background:radial-gradient(120% 80% at 20% 0%,#27346b 0,#0b1020 55%),#0b1020}
@media(min-width:500px){#phone{margin:12px auto;border-radius:36px;height:calc(100dvh - 24px);box-shadow:0 0 0 8px #151a2e,0 20px 60px #000}}
#sb{position:absolute;top:0;left:0;right:0;height:34px;padding:0 22px;display:flex;justify-content:space-between;align-items:center;font-weight:600;font-size:13px;z-index:30;pointer-events:none}
#home{position:absolute;inset:0;padding-top:44px;overflow:auto}
#hc{font-size:64px;font-weight:200;text-align:center;margin-top:18px;letter-spacing:-2px}
#hd{text-align:center;color:var(--mut);margin-bottom:26px}
#grid{display:grid;grid-template-columns:repeat(4,1fr);gap:20px 6px;padding:10px 16px}
.ic{text-align:center;font-size:11px;cursor:pointer}
.ic b{display:flex;width:58px;height:58px;margin:0 auto 5px;border-radius:15px;align-items:center;justify-content:center;font-size:28px;box-shadow:0 4px 12px #0006}
#app{position:absolute;inset:0;background:var(--bg);z-index:10;transform:translateY(100%);transition:transform .28s ease;display:flex;flex-direction:column;padding-top:34px}
#app.on{transform:none}
#ah{display:flex;align-items:center;gap:8px;padding:6px 12px 10px;font-size:18px;font-weight:700}
#back{background:none;font-size:30px;padding:0 10px 4px;color:var(--acc)}
#ab{flex:1;overflow:auto;padding:4px 14px 40px}
#hbar{position:absolute;bottom:6px;left:50%;width:130px;height:5px;margin-left:-65px;border-radius:3px;background:#fff9;z-index:40;cursor:pointer}
#hbar::before{content:"";position:absolute;inset:-12px -10px}
#lock{position:absolute;inset:0;z-index:20;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:10px;background:radial-gradient(120% 80% at 20% 0%,#2e3d85 0,#0b1020 60%);transition:transform .35s ease}
#lock.hide{transform:translateY(-100%);pointer-events:none}
#lc{font-size:68px;font-weight:200;letter-spacing:-2px}
#dots{height:28px;letter-spacing:6px;font-size:18px}
#lm{height:20px;color:var(--bad);font-size:13px}
.kp{display:grid;grid-template-columns:repeat(3,72px);gap:14px}
.kp button{height:72px;border-radius:50%;font-size:24px;background:#ffffff1a;padding:0}
.card{background:var(--card);border-radius:16px;padding:12px;margin-bottom:10px}
.card h3{margin:0 0 8px;font-size:12px;color:var(--mut);text-transform:uppercase;letter-spacing:.07em}
.row{display:flex;align-items:center;gap:8px;justify-content:space-between}
.mut{color:var(--mut);font-size:13px}
button{background:var(--acc);color:#fff;border:0;border-radius:12px;padding:10px 14px;font:inherit;font-weight:600;cursor:pointer}
button:active{opacity:.7}
button.danger{background:#b91c1c}
button.tg{background:#374151;min-width:70px}
button.tg.on{background:var(--ok);color:#022}
input,select,textarea{background:var(--card2);color:var(--fg);border:1px solid #2b3560;border-radius:10px;padding:10px;font:inherit;width:100%;margin:4px 0}
select{width:auto;margin:0}
input[type=range]{padding:0;border:0;background:none}
.row input[type=range]{width:140px;margin:0}
textarea{resize:none;font-family:ui-monospace,Menlo,monospace;font-size:13px}
.term{flex:1;overflow:auto;background:#05070f;border-radius:12px;padding:10px;margin:0 0 8px;font:12px/1.4 ui-monospace,Menlo,monospace;white-space:pre-wrap}
.tf{display:flex;gap:6px}.tf input{margin:0}
.pill{background:var(--card2);border-radius:20px;padding:3px 12px;font-weight:700}
.bar{height:8px;background:var(--card2);border-radius:4px;margin-top:10px;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--acc)}
.bulb{width:180px;height:180px;margin:26px auto;border-radius:50%;background:#fde68a;opacity:.15;transition:.2s;cursor:pointer}
.cd{font-size:44px;text-align:right;padding:20px 8px;min-height:90px;word-break:break-all}
.ck{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.ck button{padding:18px 0;font-size:20px;background:var(--card2)}
.ck button:nth-child(4n){background:#f59e0b}
.net{padding:10px 4px;border-bottom:1px solid #2b3560;display:flex;justify-content:space-between;cursor:pointer}
.big{font-size:54px;font-weight:200;text-align:center;margin:30px 0 4px}
</style></head><body>
<div id="phone">
  <div id="sb"><span id="clk">--:--</span><span id="sbr"></span></div>

  <div id="home">
    <div id="hc">--:--</div><div id="hd"></div>
    <div id="grid"></div>
  </div>

  <div id="app">
    <div id="ah"><button id="back">&#8249;</button><span id="at"></span></div>
    <div id="ab"></div>
  </div>

  <div id="lock">
    <div id="lc">--:--</div>
    <div class="mut">ESP32 OS &middot; enter PIN</div>
    <div id="dots">&nbsp;</div>
    <div id="lm"></div>
    <div class="kp" id="kp"></div>
  </div>
  <div id="hbar"></div>
</div>

<script>
const $=s=>document.querySelector(s);
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const kb=n=>n>=1048576?(n/1048576).toFixed(1)+' MB':Math.round(n/1024)+' KB';
const upt=s=>{const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return(d?d+'d ':'')+h+'h '+m+'m '+(s%60)+'s'};
let tok=localStorage.getItem('tok')||'',timer=null,cleanup=null,sys={},pin='';

async function api(p,o={}){o.headers=Object.assign({'X-Auth':tok},o.headers||{});const r=await fetch(p,o);if(r.status==401){lockIt();throw 'auth'}return r}
const jget=async p=>(await api(p)).json();
const post=(p,d)=>api(p,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(d)});

/* ---------- lock screen ---------- */
const keys=['1','2','3','4','5','6','7','8','9','C','0','OK'];
$('#kp').innerHTML=keys.map(k=>'<button data-k="'+k+'">'+(k=='C'?'&#9003;':k=='OK'?'&#10003;':k)+'</button>').join('');
$('#kp').onclick=e=>{const k=e.target.dataset&&e.target.dataset.k;if(k)key(k)};
document.addEventListener('keydown',e=>{if($('#lock').classList.contains('hide'))return;if(/^[0-9]$/.test(e.key))key(e.key);else if(e.key=='Backspace')key('C');else if(e.key=='Enter')key('OK')});
function dots(){$('#dots').textContent=pin.replace(/./g,'\u25CF ')||'\u00A0'}
async function key(k){
  if(k=='C')pin=pin.slice(0,-1);
  else if(k=='OK'){
    $('#lm').textContent='';
    try{
      const r=await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({pin})});
      if(r.ok){tok=(await r.json()).tok;localStorage.setItem('tok',tok);pin='';dots();await refresh();unlock();return}
      if(r.status==429){const j=await r.json();$('#lm').textContent='Too many tries. Wait '+j.wait+'s'}
      else $('#lm').textContent='Wrong PIN';
    }catch(e){$('#lm').textContent='Cannot reach device'}
    pin='';
  }else if(pin.length<8)pin+=k;
  dots();
}
function lockIt(){closeApp();$('#lock').classList.remove('hide');pin='';dots();clearInterval(timer)}
function unlock(){$('#lock').classList.add('hide');clearInterval(timer);timer=setInterval(()=>refresh().catch(()=>{$('#sbr').textContent='offline'}),3000)}

/* ---------- status / clock ---------- */
async function refresh(){
  sys=await jget('/api/sys');
  const d=new Date(),t=sys.t||d.toTimeString().slice(0,5);
  $('#clk').textContent=t;$('#hc').textContent=t;$('#hd').textContent=sys.d||d.toDateString();
  const r=sys.rssi;
  $('#sbr').textContent=r?((r>-60?'\u2582\u2584\u2586\u2588':r>-72?'\u2582\u2584\u2586':r>-85?'\u2582\u2584':'\u2582')+' '+sys.ssid):'AP mode';
}
setInterval(()=>{const t=new Date().toTimeString().slice(0,5);$('#lc').textContent=t},1000);
$('#lc').textContent=new Date().toTimeString().slice(0,5);

/* ---------- app launcher ---------- */
const APPS=[
 {n:'Monitor',i:'\u{1F4CA}',c:'#6366f1',r:appMon},
 {n:'GPIO',i:'\u{1F50C}',c:'#10b981',r:appGpio},
 {n:'Terminal',i:'\u2328\uFE0F',c:'#334155',r:appTerm},
 {n:'Files',i:'\u{1F4C1}',c:'#f59e0b',r:appFiles},
 {n:'Notes',i:'\u{1F4DD}',c:'#ca8a04',r:appNotes},
 {n:'Torch',i:'\u{1F526}',c:'#f97316',r:appTorch},
 {n:'Clock',i:'\u{1F552}',c:'#0ea5e9',r:appClock},
 {n:'Calc',i:'\u{1F9EE}',c:'#ef4444',r:appCalc},
 {n:'Update',i:'\u2B06\uFE0F',c:'#8b5cf6',r:appUpd},
 {n:'Settings',i:'\u2699\uFE0F',c:'#64748b',r:appSet}
];
$('#grid').innerHTML=APPS.map((a,i)=>'<div class="ic" data-i="'+i+'"><b style="background:'+a.c+'">'+a.i+'</b>'+a.n+'</div>').join('');
$('#grid').onclick=e=>{const el=e.target.closest('.ic');if(el)openApp(APPS[el.dataset.i])};
function openApp(a){
  if(cleanup){try{cleanup()}catch(e){}cleanup=null}
  const b=$('#ab');b.innerHTML='';b.style.cssText='';$('#at').textContent=a.n;
  $('#app').classList.add('on');
  cleanup=a.r(b)||null;
}
function closeApp(){$('#app').classList.remove('on');if(cleanup){try{cleanup()}catch(e){}cleanup=null}}
$('#back').onclick=closeApp;$('#hbar').onclick=closeApp;

/* ---------- Monitor ---------- */
function appMon(b){
  const H=[],R=[],T=[];
  b.innerHTML='<div class=card><h3>Free memory</h3><div id=m1></div><div id=s1></div></div><div class=card><h3>Wi-Fi signal</h3><div id=m2></div><div id=s2></div></div><div class=card><h3>Chip temperature</h3><div id=m3></div><div id=s3></div></div><div class=card id=inf></div>';
  const spark=(a,lo,hi)=>{const w=300,h=50;if(a.length<2)return'';const p=a.map((v,i)=>(i*w/(a.length-1)).toFixed(1)+','+(h-(v-lo)/((hi-lo)||1)*h).toFixed(1)).join(' ');return '<svg viewBox="0 0 '+w+' '+h+'" width="100%" height="50" preserveAspectRatio="none"><polyline fill="none" stroke="#5b8cff" stroke-width="2" points="'+p+'"/></svg>'};
  const tick=async()=>{try{
    const s=await jget('/api/sys');sys=s;
    H.push(s.heap);R.push(s.rssi);T.push(s.temp);[H,R,T].forEach(a=>{if(a.length>60)a.shift()});
    $('#m1').textContent=kb(s.heap)+' / '+kb(s.heapTotal);$('#s1').innerHTML=spark(H,Math.min(...H)-1000,Math.max(...H)+1000);
    $('#m2').textContent=s.rssi?s.rssi+' dBm':'AP mode (no uplink)';$('#s2').innerHTML=spark(R,-100,-30);
    $('#m3').textContent=s.temp.toFixed(1)+' \u00B0C';$('#s3').innerHTML=spark(T,Math.min(...T)-2,Math.max(...T)+2);
    $('#inf').innerHTML='<h3>Device</h3>'+[['Chip',s.chip+' rev '+s.rev+', '+s.cores+' cores @ '+s.mhz+' MHz'],['Flash',kb(s.flash)+' (sketch '+kb(s.sketch)+')'],['Storage',kb(s.fsUsed)+' / '+kb(s.fsTotal)],['IP',s.ip],['MAC',s.mac],['Uptime',upt(s.up)]].map(x=>'<div class=row><span class=mut>'+x[0]+'</span><span>'+esc(x[1])+'</span></div>').join('');
  }catch(e){}};
  tick();const id=setInterval(tick,1500);return()=>clearInterval(id);
}

/* ---------- GPIO ---------- */
function appGpio(b){
  const ctl=x=>x.m=='out'?'<button class="tg '+(x.v?'on':'')+'" data-v="'+x.v+'">'+(x.v?'HIGH':'LOW')+'</button>':x.m=='pwm'?'<input type=range min=0 max=255 value="'+x.v+'">':x.m=='in'?'<span class="pill inb">'+x.v+'</span>':'<span class=mut>unset</span>';
  const draw=async()=>{
    const l=await jget('/api/gpio');
    b.innerHTML='<div class=mut style="margin-bottom:8px">Flash and strapping pins are hidden for safety. GPIO 34-39 are input-only.</div>'+l.map(x=>'<div class="card row" data-p="'+x.p+'"><b style="width:66px">GPIO'+x.p+'</b><select>'+(x.m=='-'?['-']:[]).concat(['in'],x.i?[]:['out','pwm']).map(m=>'<option '+(m==x.m?'selected':'')+'>'+m+'</option>').join('')+'</select><span>'+ctl(x)+'</span></div>').join('');
    b.querySelectorAll('.row[data-p]').forEach(r=>{
      const p=r.dataset.p,sel=r.querySelector('select');
      sel.onchange=async()=>{if(sel.value!='-')await post('/api/gpio',{p:p,m:sel.value,v:0});draw()};
      const t=r.querySelector('.tg');if(t)t.onclick=async()=>{await post('/api/gpio',{p:p,m:'out',v:t.dataset.v==1?0:1});draw()};
      const g=r.querySelector('input[type=range]');if(g)g.onchange=()=>post('/api/gpio',{p:p,m:'pwm',v:g.value});
    });
  };
  draw();
  const id=setInterval(async()=>{try{(await jget('/api/gpio')).forEach(x=>{if(x.m=='in'){const e=b.querySelector('.row[data-p="'+x.p+'"] .inb');if(e)e.textContent=x.v}})}catch(e){}},1000);
  return()=>clearInterval(id);
}

/* ---------- Terminal ---------- */
function appTerm(b){
  b.style.cssText='display:flex;flex-direction:column;height:100%';
  b.innerHTML='<pre id=to class=term>ESP32 OS terminal. Type "help".\n</pre><form id=tf class=tf><input id=tc autocomplete=off autocapitalize=off autocorrect=off placeholder="command"><button>&#9166;</button></form>';
  $('#tf').onsubmit=async e=>{e.preventDefault();const c=$('#tc').value.trim();if(!c)return;$('#tc').value='';
    const o=$('#to');o.textContent+='$ '+c+'\n';
    try{o.textContent+=await (await post('/api/term',{c:c})).text()+'\n'}catch(x){}
    o.scrollTop=o.scrollHeight};
}

/* ---------- Files ---------- */
function appFiles(b){
  const list=async()=>{
    const l=await jget('/api/fs');
    b.innerHTML='<button id=nf>+ New file</button><div style="height:10px"></div>'+(l.length?l.map(f=>'<div class="card row fl" data-n="'+esc(f.n)+'"><span>\u{1F4C4} '+esc(f.n)+'</span><span class=mut>'+f.z+' B</span></div>').join(''):'<p class=mut>No files yet.</p>')+'<p class=mut>Storage: '+kb(sys.fsUsed||0)+' / '+kb(sys.fsTotal||0)+'</p>';
    $('#nf').onclick=()=>{const n=prompt('File name','/new.txt');if(n)edit(n.startsWith('/')?n:'/'+n,'')};
    b.querySelectorAll('.fl').forEach(e=>e.onclick=async()=>{const r=await api('/api/fs/read?path='+encodeURIComponent(e.dataset.n));edit(e.dataset.n,r.ok?await r.text():'')});
  };
  const edit=(n,t)=>{
    b.innerHTML='<div class=row><b>'+esc(n)+'</b></div><textarea id=ft style="height:50vh"></textarea><div class=row><button id=fsv>Save</button><button id=fd class=danger>Delete</button><button id=fb style="background:#374151">Back</button></div>';
    $('#ft').value=t;
    $('#fsv').onclick=async()=>{await post('/api/fs/write',{path:n,data:$('#ft').value});$('#fsv').textContent='Saved \u2713'};
    $('#fd').onclick=async()=>{if(confirm('Delete '+n+'?')){await post('/api/fs/del',{path:n});list()}};
    $('#fb').onclick=list;
  };
  list();
}

/* ---------- Notes ---------- */
function appNotes(b){
  b.innerHTML='<textarea id=nt style="height:60vh" placeholder="Write something... (auto-saves to /notes.txt)"></textarea><div id=ns class=mut></div>';
  let t=null;
  api('/api/fs/read?path=/notes.txt').then(async r=>{if(r.ok)$('#nt').value=await r.text()});
  $('#nt').oninput=()=>{$('#ns').textContent='Typing...';clearTimeout(t);t=setTimeout(async()=>{await post('/api/fs/write',{path:'/notes.txt',data:$('#nt').value});$('#ns').textContent='Saved \u2713'},1200)};
}

/* ---------- Torch ---------- */
function appTorch(b){
  b.innerHTML='<div style="text-align:center"><div id=tb class=bulb></div><input id=tr type=range min=1 max=255 value=255 style="width:80%"><p class=mut>Tap the bulb. Uses the on-board LED (GPIO2) with PWM brightness.</p></div>';
  let on=false;
  const set=async v=>{await post('/api/gpio',{p:2,m:'pwm',v:v});$('#tb').style.opacity=v?(.3+v/255*.7):.15;$('#tb').style.boxShadow=v?'0 0 '+(v/3)+'px #fde68a':'none'};
  $('#tb').onclick=()=>{on=!on;set(on?$('#tr').value:0)};
  $('#tr').onchange=()=>{if(on)set($('#tr').value)};
  return()=>{if(on)post('/api/gpio',{p:2,m:'pwm',v:0})};
}

/* ---------- Clock ---------- */
function appClock(b){
  b.innerHTML='<div class=big id=ck>--:--</div><div style="text-align:center" class=mut id=cd2></div><div class=card style="margin-top:30px"><div class=row><span class=mut>Uptime</span><span id=cu></span></div><div class=row><span class=mut>Time source</span><span id=cs></span></div></div>';
  const t=async()=>{try{const s=await jget('/api/sys');$('#ck').textContent=s.t||new Date().toTimeString().slice(0,5);$('#cd2').textContent=s.d||'';$('#cu').textContent=upt(s.up);$('#cs').textContent=s.t?'NTP (internet)':'Browser (no NTP yet)'}catch(e){}};
  t();const id=setInterval(t,1000);return()=>clearInterval(id);
}

/* ---------- Calculator ---------- */
function appCalc(b){
  b.innerHTML='<div id=cdp class=cd>0</div><div class=ck>'+['C','\u00B1','%','\u00F7','7','8','9','\u00D7','4','5','6','\u2212','1','2','3','+','0','.','\u232B','='].map(k=>'<button data-k="'+k+'">'+k+'</button>').join('')+'</div>';
  let e='';const map={'\u00F7':'/','\u00D7':'*','\u2212':'-'};
  b.querySelectorAll('.ck button').forEach(x=>x.onclick=()=>{
    const k=x.dataset.k;if(e=='Error')e='';
    if(k=='C')e='';
    else if(k=='\u232B')e=e.slice(0,-1);
    else if(k=='='){try{if(/^[0-9+\-*\/.() %]+$/.test(e))e=String(+Function('"use strict";return ('+e.replace(/%/g,'/100')+')')().toFixed(10))}catch(_){e='Error'}}
    else if(k=='\u00B1')e=e.startsWith('-')?e.slice(1):'-'+e;
    else e+=map[k]||k;
    $('#cdp').textContent=e.replace(/\*/g,'\u00D7').replace(/\//g,'\u00F7')||'0';
  });
}

/* ---------- OTA update ---------- */
function appUpd(b){
  b.innerHTML='<div class=card><h3>Firmware update (OTA)</h3><p class=mut>Choose a compiled .bin (Arduino IDE: Sketch &rarr; Export Compiled Binary). The device reboots after flashing.</p><input type=file id=uf accept=".bin"><button id=ub style="margin-top:8px">Upload &amp; install</button><div class=bar><i id=up></i></div><div id=us class=mut style="margin-top:8px"></div></div>';
  $('#ub').onclick=()=>{
    const f=$('#uf').files[0];if(!f)return;
    const x=new XMLHttpRequest();x.open('POST','/api/update');x.setRequestHeader('X-Auth',tok);
    x.upload.onprogress=e=>{$('#up').style.width=(e.loaded/e.total*100)+'%'};
    x.onload=()=>{if(x.status==200&&x.responseText.indexOf('true')>0){$('#us').textContent='Installed. Rebooting...';setTimeout(()=>location.reload(),9000)}else $('#us').textContent='Update failed ('+x.status+')'};
    x.onerror=()=>{$('#us').textContent='Connection lost (device may be rebooting)'};
    const fd=new FormData();fd.append('fw',f);x.send(fd);$('#us').textContent='Uploading...';
  };
}

/* ---------- Settings ---------- */
function appSet(b){
  b.innerHTML='<div class=card><h3>Wi-Fi</h3><div class=row><span id=wi></span></div><button id=sc style="margin-top:8px">Scan networks</button><div id=nets></div></div><div class=card><h3>Security</h3><input id=np type=password inputmode=numeric placeholder="New PIN (4-8 digits)"><button id=sp>Change PIN</button></div><div class=card><h3>About</h3><div id=ab2 class=mut></div></div><div class=card><div class=row><button id=lk>Lock</button><button id=rb class=danger>Reboot</button></div></div>';
  $('#wi').textContent=(sys.ssid||'Not connected')+' \u00B7 '+(sys.ip||'');
  $('#ab2').innerHTML='ESP32 OS 1.0<br>Open: http://esp32os.local or http://'+esc(sys.ip||'')+'<br>Hotspot fallback: ESP32-OS (192.168.4.1)';
  $('#sc').onclick=async()=>{
    $('#nets').innerHTML='<p class=mut>Scanning...</p>';
    try{const l=await jget('/api/scan');
      $('#nets').innerHTML=l.map((n,i)=>'<div class=net data-i="'+i+'"><span>'+(n.e?'\u{1F512} ':'')+esc(n.s)+'</span><span class=mut>'+n.r+' dBm</span></div>').join('')||'<p class=mut>No networks found.</p>';
      $('#nets').onclick=async e=>{const el=e.target.closest('.net');if(!el)return;const n=l[el.dataset.i];const pw=n.e?prompt('Password for '+n.s):'';if(pw===null)return;
        await post('/api/wifi',{ssid:n.s,pass:pw});alert('Saved. The device is rebooting and will join '+n.s+'. Reconnect to the new IP (or http://esp32os.local).')};
    }catch(e){}
  };
  $('#sp').onclick=async()=>{const p=$('#np').value;if(!/^[0-9]{4,8}$/.test(p)){alert('PIN must be 4-8 digits');return}await post('/api/pin',{pin:p});alert('PIN changed');$('#np').value=''};
  $('#lk').onclick=()=>{localStorage.removeItem('tok');tok='';lockIt()};
  $('#rb').onclick=async()=>{if(confirm('Reboot device?')){await post('/api/reboot',{});setTimeout(()=>location.reload(),6000)}};
}

/* ---------- boot ---------- */
dots();
(async()=>{if(tok){try{await refresh();unlock();return}catch(e){}}lockIt()})();
</script></body></html>)rawliteral";
