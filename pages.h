#pragma once
// =====================================================
//  صفحات الموقع — متعدلش هنا
// =====================================================

// ================= الصفحة الرئيسية =================
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Smart Control</title>
<style>
.wrap{max-width:860px}
header{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;margin-bottom:22px;gap:12px}
.brand{display:flex;align-items:center;gap:12px}
.logo{width:44px;height:44px;border-radius:14px;background:linear-gradient(135deg,#f43f5e,#f59e0b);display:grid;place-items:center;flex-shrink:0}
.logo svg{width:24px;height:24px;stroke:#fff;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
h1.t{font-size:19px;margin:0}
.hr{display:flex;align-items:center;gap:8px}
.conn{display:flex;align-items:center;gap:6px;font-size:12px;color:var(--muted);background:var(--card);border:1px solid var(--line);padding:6px 12px;border-radius:20px;white-space:nowrap}
.gear{width:34px;height:34px;border-radius:50%;background:var(--card);border:1px solid var(--line);display:grid;place-items:center;text-decoration:none}
.gear svg{width:18px;height:18px;stroke:var(--muted);fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.dot{width:8px;height:8px;border-radius:50%;background:#ef4444}
.dot.ok{background:#22c55e;box-shadow:0 0 8px #22c55e}
.summary{display:flex;justify-content:space-between;align-items:center;background:var(--card);border:1px solid var(--line);border-radius:16px;padding:14px 18px;margin-bottom:16px;box-shadow:var(--shadow)}
.summary .sub{margin:0}
.summary b{font-size:24px;color:#22c55e}
.alloff{display:flex;align-items:center;gap:8px;background:#ef444422;color:var(--badt);border:1px solid #ef444455;padding:10px 14px;border-radius:12px;cursor:pointer;font-weight:700}
.alloff svg{width:18px;height:18px;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:14px}
.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:16px 14px 12px;cursor:pointer;transition:.25s;user-select:none;box-shadow:var(--shadow)}
.card:active{transform:scale(.97)}
.card.on{border-color:#22c55e;box-shadow:0 0 22px #22c55e33}
.ic{width:48px;height:48px;border-radius:14px;background:var(--chip);display:grid;place-items:center;margin-bottom:14px;transition:.25s}
.ic svg{width:26px;height:26px;stroke:var(--muted);fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.on .ic{background:#22c55e}
.on .ic svg{stroke:#fff;fill:#fff}
.name{font-weight:700;font-size:15px;letter-spacing:.5px}
.row{display:flex;justify-content:space-between;align-items:center;margin-top:10px}
.pill{font-size:11px;font-weight:700;padding:4px 10px;border-radius:20px;background:var(--chip);color:var(--muted)}
.on .pill{background:#22c55e22;color:var(--okt)}
.sw{width:42px;height:24px;border-radius:12px;background:var(--track);position:relative;transition:.25s}
.sw::after{content:'';position:absolute;top:3px;left:3px;width:18px;height:18px;border-radius:50%;background:#fff;transition:.25s}
.on .sw{background:#22c55e}
.on .sw::after{left:21px}
.tbar{display:grid;grid-template-columns:minmax(0,1fr) 42px 34px;gap:4px;margin-top:12px;padding-top:10px;border-top:1px solid var(--line);cursor:default}
.tbar input,.tbar select{padding:7px 3px;border-radius:8px;font-size:13px;text-align:center;min-width:0}
.tbar select{-webkit-appearance:none;appearance:none;text-align-last:center;cursor:pointer}
.tbar .ok{padding:0;border-radius:8px;background:#22c55e;color:#0f172a;font-size:12px}
.trun{display:none;grid-template-columns:minmax(0,1fr) 34px;gap:4px;margin-top:12px;padding-top:10px;border-top:1px solid var(--line);align-items:center;cursor:default}
.trun span{font-size:12px;font-weight:700;color:var(--warnt)}
.trun .cx{padding:5px 0;border-radius:8px;background:#ef444422;color:var(--badt);border:1px solid #ef444455;font-size:15px}
.has-t .tbar{display:none}
.has-t .trun{display:grid}
.lock{margin-top:16px;background:var(--card);border:1px solid var(--line);border-radius:18px;padding:20px;display:flex;align-items:center;gap:16px;flex-wrap:wrap;transition:.25s;box-shadow:var(--shadow)}
.lock .ic{margin:0;width:64px;height:64px;border-radius:18px}
.lock .ic svg{width:34px;height:34px}
.lock.locked{border-color:#f59e0b;box-shadow:0 0 22px #f59e0b33}
.lock.locked .ic{background:#f59e0b}
.lock.open{border-color:#38bdf8;box-shadow:0 0 22px #38bdf833}
.lock.open .ic{background:#38bdf8}
.lock.locked .ic svg,.lock.open .ic svg{stroke:#fff}
.lock .tbar,.lock .trun{flex-basis:100%;margin-top:0}
.lock .tbar{grid-template-columns:minmax(0,1fr) 70px 60px}
.lock .trun{grid-template-columns:minmax(0,1fr) 60px}
.lock .tbar input,.lock .tbar select,.lock .trun span{font-size:14px}
.linfo{flex:1;min-width:140px}
.lstate{font-size:13px;color:var(--muted);margin-top:4px}
.btns{display:flex;gap:10px;flex-wrap:wrap}
.btn{display:flex;align-items:center;gap:6px;padding:12px 18px;border-radius:12px;border:1px solid var(--fline);background:var(--field);color:var(--text);font-weight:700;cursor:pointer;transition:.2s}
.btn:active{transform:scale(.95)}
.btn svg{width:18px;height:18px;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.btn.act-open{background:#38bdf8;border-color:#38bdf8;color:#0f172a}
.btn.act-lock{background:#f59e0b;border-color:#f59e0b;color:#0f172a}
footer{text-align:center;color:var(--dim);font-size:11px;margin-top:24px;line-height:1.6}
</style></head><body><div class="wrap">
<header>
 <div class="brand">
  <div class="logo"><svg viewBox="0 0 24 24"><path d="M3 11l9-7 9 7"/><path d="M5 10v10h14V10"/><path d="M10 20v-5h4v5"/></svg></div>
  <div><h1 class="t" id="dev">Smart Control</h1><div class="sub" style="margin:0">ESP32 Control Panel</div></div>
 </div>
 <div class="hr">
  <div class="conn"><span class="dot" id="dot"></span><span id="ctext">Connecting</span></div>
  <a class="gear" href="/hardware" title="Relays, servos &amp; buttons"><svg viewBox="0 0 24 24"><rect x="7" y="7" width="10" height="10" rx="1"/><path d="M9 3v4M15 3v4M9 17v4M15 17v4M3 9h4M3 15h4M17 9h4M17 15h4"/></svg></a>
  <a class="gear" href="/ir" title="IR Remote"><svg viewBox="0 0 24 24"><rect x="6" y="2" width="12" height="20" rx="2"/><circle cx="9" cy="6" r="1"/><circle cx="15" cy="6" r="1"/><circle cx="9" cy="10" r="1"/><circle cx="15" cy="10" r="1"/><circle cx="9" cy="14" r="1"/><circle cx="15" cy="14" r="1"/></svg></a>
  <a class="gear" href="/wifi" title="Settings"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.820l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.830-2.83l.06-.06A1.65 1.65 0 0 0 4.6 15a1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06A1.65 1.65 0 0 0 9 4.6a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06A1.65 1.65 0 0 0 19.4 9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 1 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg></a>
 </div>
</header>
<div class="summary">
 <div><div class="sub">Active relays</div><b id="cnt">0/0</b></div>
 <div class="alloff" onclick="api('/api/all?state=0')"><svg viewBox="0 0 24 24"><path d="M18.36 6.64a9 9 0 1 1-12.73 0"/><path d="M12 2v10"/></svg>ALL OFF</div>
</div>
<div class="grid" id="grid"></div>
<div id="locks"></div>
<footer id="ft"></footer>
</div>
<script>
const BOLT='<svg viewBox="0 0 24 24"><path d="M13 2L3 14h9l-1 8 10-12h-9l1-8z"/></svg>';
const LOCKED='<svg viewBox="0 0 24 24"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>';
const OPENED='<svg viewBox="0 0 24 24"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 9.9-1"/></svg>';
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
let sig='',ends={},tg={},last=null;
function fmt(t){const h=Math.floor(t/3600),m=Math.floor(t%3600/60),s=t%60;
 return (h?h+':'+String(m).padStart(2,'0'):m)+':'+String(s).padStart(2,'0');}
function tbar(id){
 return '<div class="tbar" onclick="event.stopPropagation()">'+
  '<input type="number" min="0" step="any" inputmode="decimal" placeholder="Timer" id="tv'+id+'" onkeydown="if(event.key===\'Enter\')setT('+id+')">'+
  '<select id="tu'+id+'"><option value="1">sec</option><option value="60" selected>min</option><option value="3600">hr</option></select>'+
  '<button type="button" class="ok" onclick="setT('+id+')">OK</button></div>'+
  '<div class="trun" onclick="event.stopPropagation()"><span id="tl'+id+'"></span>'+
  '<button type="button" class="cx" title="Cancel timer" onclick="api(\'/api/timer?id='+id+'&sec=0\')">&times;</button></div>';
}
function setT(id){
 const i=document.getElementById('tv'+id),v=parseFloat(i.value),u=+document.getElementById('tu'+id).value;
 if(!(v>0)){alert('Write the time first');i.focus();return;}
 const sec=Math.round(v*u);
 if(sec<1||sec>604800){alert('Timer: from 1 second up to 7 days');return;}
 i.value='';i.blur();
 api('/api/timer?id='+id+'&sec='+sec);
}
function build(s){
 ends={};tg={};
 let h='';
 s.names.forEach((n,i)=>{
  h+='<div class="card" id="r'+i+'" onclick="api(\'/api/relay?id='+i+'&state=toggle\')">'+
     '<div class="ic">'+BOLT+'</div><div class="name">'+esc(n)+'</div>'+
     '<div class="row"><span class="pill">OFF</span><span class="sw"></span></div>'+tbar(i)+'</div>';
 });
 document.getElementById('grid').innerHTML=h;
 let L='';
 s.servos.forEach((v,k)=>{
  L+='<div class="lock" id="s'+k+'"><div class="ic"></div>'+
     '<div class="linfo"><div class="name">'+esc(v.n)+'</div><div class="lstate">--</div></div>'+
     '<div class="btns">'+
     '<div class="btn bo" onclick="api(\'/api/servo?id='+k+'&state=open\')">'+OPENED+'OPEN</div>'+
     '<div class="btn bl" onclick="api(\'/api/servo?id='+k+'&state=lock\')">'+LOCKED+'LOCK</div>'+
     '</div>'+tbar(s.sb+k)+'</div>';
 });
 document.getElementById('locks').innerHTML=L;
}
function tick(){
 const now=Date.now(),sb=last?last.sb:100;
 for(const id in ends){
  const el=document.getElementById('tl'+id);
  if(!el)continue;
  const left=ends[id]?Math.max(0,Math.ceil((ends[id]-now)/1000)):0;
  const on=tg[id];
  el.textContent=(+id>=sb?(on?'Opens in ':'Locks in '):(on?'ON in ':'OFF in '))+fmt(left);
 }
}
function render(s){
 last=s;
 const key=s.names.join('|')+'#'+s.servos.map(v=>v.n).join('|');
 if(key!==sig){sig=key;build(s);}
 const now=Date.now();
 let c=0;
 s.relays.forEach((on,i)=>{
  const e=document.getElementById('r'+i);
  if(!e)return;
  const t=(s.timers||[])[i]||0;
  e.classList.toggle('on',on);
  e.classList.toggle('has-t',t>0);
  e.querySelector('.pill').textContent=on?'ON':'OFF';
  ends[i]=t?now+t*1000:0;
  tg[i]=!!(s.tt&&s.tt[i]);
  if(on)c++;
 });
 s.servos.forEach((v,k)=>{
  const e=document.getElementById('s'+k);
  if(!e)return;
  e.className='lock '+(v.on?'open':'locked')+(v.t?' has-t':'');
  e.querySelector('.ic').innerHTML=v.on?OPENED:LOCKED;
  e.querySelector('.lstate').textContent=(v.on?'OPEN':'LOCKED')+' ('+v.a+'\u00B0)';
  e.querySelector('.bo').className='btn bo'+(v.on?' act-open':'');
  e.querySelector('.bl').className='btn bl'+(v.on?'':' act-lock');
  ends[s.sb+k]=v.t?now+v.t*1000:0;
  tg[s.sb+k]=!!v.tt;
 });
 tick();
 document.getElementById('cnt').textContent=c+'/'+s.relays.length;
 document.getElementById('dev').textContent=s.dev;
 document.title=s.dev;
 document.getElementById('ft').textContent=s.dev+' '+s.fw+' | '+
   (s.ip?('Home: '+s.ip+' | '+s.host+'.local'):'Home WiFi: not connected')+
   ' | AP: 192.168.4.1 | Google: '+(s.cloud?'ON':'OFF');
}
function conn(ok){
 document.getElementById('dot').className='dot'+(ok?' ok':'');
 document.getElementById('ctext').textContent=ok?'Connected':'Offline';
}
async function api(u){
 try{const r=await fetch(u);
  if(!r.ok){alert(await r.text());return;}
  render(await r.json());conn(true);}
 catch(e){conn(false);}
}
api('/api/state');
setInterval(()=>api('/api/state'),2000);
setInterval(tick,1000);
</script></body></html>
)rawliteral";


// ================= الإعدادات (الواي فاي) =================
const char WIFI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Settings</title>
<style>
.net{display:flex;justify-content:space-between;padding:10px 12px;border-radius:10px;background:var(--field);margin-top:8px;cursor:pointer;font-size:14px}
.net:active{transform:scale(.98)}
</style></head><body><div class="wrap">
<a class="back" href="/">&larr; Back</a>
<h1>Settings</h1>
<div class="box"><div class="sub">Home router</div><div class="st" id="st">Loading...</div><div class="sub" id="det" style="margin:6px 0 0"></div></div>
<div class="box"><div class="head"><div><div class="sub">Name &amp; passwords</div><div class="st" id="dv">--</div></div><a class="b2" href="/device">Edit</a></div></div>
<div class="box"><div class="head"><div><div class="sub">Relays, servos &amp; buttons</div><div class="st" id="hw">--</div></div><a class="b2" href="/hardware">Edit</a></div></div>
<div class="box"><div class="head"><div><div class="sub">IR remote</div><div class="st" id="ir">--</div></div><a class="b2" href="/ir">Edit</a></div></div>
<div class="box"><div class="head"><div><div class="sub">Google (Sinric Pro)</div><div class="st" id="gc">--</div></div><a class="b2" href="/google">Edit</a></div></div>
<div class="box"><div class="head"><div><div class="sub">Firmware</div><div class="st" id="fw">--</div></div><a class="b2" href="/update">Update</a></div></div>
<div class="box"><div class="head"><b>Networks</b><button type="button" class="b2" onclick="scan()">Scan</button></div><div id="list" class="sub" style="margin-top:8px">Press Scan</div></div>
<form class="box" method="POST" action="/wifi/save">
<div class="sub">Connect to a router</div>
<label>Network name (SSID)</label><input name="ssid" id="ssid" required maxlength="32">
<label>Password</label><input name="pass" type="password" maxlength="64">
<button class="main" type="submit">Save &amp; Restart</button>
</form>
<div class="box"><button class="danger" style="margin:0" onclick="if(confirm('Forget home router?'))location.href='/wifi/forget'">Forget router</button></div>
</div>
<script>
async function status(){
 try{
  const s=await (await fetch('/api/wifi')).json();
  const st=document.getElementById('st'),det=document.getElementById('det'),gc=document.getElementById('gc');
  document.getElementById('fw').textContent=s.fw;
  document.getElementById('dv').textContent=s.dev+'  |  '+s.host+'.local';
  document.getElementById('hw').textContent=s.relays+' relays, '+s.servos+' servos, '+s.buttons+' buttons';
  document.getElementById('ir').textContent='GPIO '+s.irPin+'  |  '+s.irCount+' buttons saved';
  if(!s.ssid){st.textContent='Not configured';st.className='st bad';det.textContent='';}
  else if(s.connected){st.textContent='Connected to '+s.ssid;st.className='st ok';
   det.textContent='IP: '+s.ip+'  |  http://'+s.host+'.local  |  Signal: '+s.rssi+' dBm';}
  else{st.textContent='Trying to connect to '+s.ssid+' ...';st.className='st bad';det.textContent='';}
  if(!s.cloudSet){gc.textContent='Not configured (press Edit)';gc.className='st bad';}
  else if(s.cloud){gc.textContent='Connected';gc.className='st ok';}
  else{gc.textContent='Connecting... (needs internet)';gc.className='st bad';}
 }catch(e){}
}
async function scan(){
 const l=document.getElementById('list');l.textContent='Scanning...';
 try{
  const a=await (await fetch('/api/scan')).json();
  if(!a.length){l.textContent='No networks found, try again';return;}
  l.innerHTML='';
  a.forEach(n=>{
   const d=document.createElement('div');d.className='net';
   const nm=document.createElement('span');nm.textContent=n.s;
   const sg=document.createElement('span');sg.textContent=n.r+' dBm';
   d.appendChild(nm);d.appendChild(sg);
   d.onclick=()=>{document.getElementById('ssid').value=n.s;};
   l.appendChild(d);
  });
 }catch(e){l.textContent='Scan failed, try again';}
}
status();setInterval(status,3000);
</script></body></html>
)rawliteral";


// ================= الاسم والباسوردات =================
const char DEVICE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Device</title>
<style>
.addr{display:flex;align-items:center;gap:8px}
.addr span{color:var(--muted);font-size:14px}
.sec{margin-top:18px;font-weight:700}
</style></head><body><div class="wrap">
<a class="back" href="/wifi">&larr; Back</a>
<h1>Name &amp; passwords</h1>
<form class="box" method="POST" action="/device/save" onsubmit="return check()">
<div class="sub" style="font-weight:700">NAME</div>
<label>Device name (backup WiFi name + page title)</label>
<input name="name" id="name" maxlength="24" required>
<label>Web address</label>
<div class="addr"><span>http://</span><input name="host" id="host" maxlength="24" required><span>.local</span></div>
<div class="hint" style="margin:6px 0 0">Small English letters, numbers and - only.</div>

<div class="sub sec">ADMIN LOGIN (settings pages)</div>
<label>Username</label><input name="user" id="user" maxlength="20" required autocomplete="off">
<label>New password</label><input name="pass" id="pass" type="password" maxlength="32" placeholder="Leave empty = keep current" autocomplete="new-password">
<label>Repeat new password</label><input id="pass2" type="password" maxlength="32" autocomplete="new-password">

<div class="sub sec">BACKUP WIFI</div>
<label>Backup WiFi password</label><input name="ap" id="ap" type="password" maxlength="63" placeholder="Leave empty = keep current" autocomplete="new-password">
<div class="hint" style="margin:6px 0 0">At least 8 characters.</div>

<button class="main" type="submit">Save &amp; Restart</button>
</form>

<div class="box">
<div class="sub" style="font-weight:700">THEME (this browser only)</div>
<select id="th" onchange="setTh(this.value)">
<option value="">Auto (follow phone)</option><option value="light">Light</option><option value="dark">Dark</option>
</select>
</div>

<div class="box">
<div class="sub" style="font-weight:700">FACTORY RESET</div>
<div class="hint" style="margin:0">Erases everything saved on the ESP32: WiFi, relays, servos, buttons, IR, Google, name and passwords. The values from config.h come back.</div>
<button class="danger" type="button" onclick="reset()">Factory reset</button>
</div>
</div>
<script>
async function load(){
 try{
  const s=await (await fetch('/api/device')).json();
  document.getElementById('name').value=s.name;
  document.getElementById('host').value=s.host;
  document.getElementById('user').value=s.user;
 }catch(e){}
 let t='';try{t=localStorage.getItem('rose-theme')||'';}catch(e){}
 document.getElementById('th').value=t;
}
function check(){
 const h=document.getElementById('host');h.value=h.value.trim().toLowerCase();
 if(!/^[a-z0-9]([a-z0-9-]*[a-z0-9])?$/.test(h.value)){alert('Web address: small English letters, numbers and - only');return false;}
 const p=document.getElementById('pass').value,p2=document.getElementById('pass2').value;
 if(p!==p2){alert('The two passwords are not the same');return false;}
 if(p&&p.length<4){alert('Admin password: at least 4 characters');return false;}
 const a=document.getElementById('ap').value;
 if(a&&a.length<8){alert('Backup WiFi password: at least 8 characters');return false;}
 return confirm('Save and restart ESP32?');
}
function setTh(v){
 try{
  if(v){localStorage.setItem('rose-theme',v);}
  else{localStorage.removeItem('rose-theme');}
 }catch(e){}
 location.reload();
}
function reset(){
 if(confirm('Erase EVERYTHING saved on the ESP32?')&&confirm('Sure? This cannot be undone.'))location.href='/device/reset';
}
load();
</script></body></html>
)rawliteral";


// ================= الريلايات والسيرفوهات والزراير =================
const char HW_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Relays, servos &amp; buttons</title>
<style>
.wrap{max-width:760px}
.sub b{font-weight:700}
.row2{display:grid;grid-template-columns:1fr 120px 40px;gap:8px;margin-bottom:8px;align-items:center}
.row3{display:grid;grid-template-columns:110px 1fr 110px 40px;gap:8px;margin-bottom:8px;align-items:center}
.row2 input,.row2 select,.row3 select,.srv input,.srv select{padding:10px;font-size:13px}
.srv{border:1px solid var(--line);border-radius:12px;padding:10px;margin-bottom:10px}
.srv .top{display:grid;grid-template-columns:1fr 120px 40px;gap:8px;align-items:center}
.ang{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:8px}
.ang label{margin:0 0 4px;font-size:12px}
.tr{display:grid;grid-template-columns:minmax(0,1fr) 60px;gap:6px}
.tr button{padding:8px 0;border-radius:10px;border:1px solid var(--fline);background:var(--field);color:var(--text);font-size:13px}
.x{background:#ef444422;color:var(--badt);border:1px solid #ef444455;border-radius:10px;font-size:16px;padding:8px 0}
button.add{width:100%;padding:11px;border:1px dashed var(--fline);background:transparent;color:var(--muted);margin-top:6px}
.note{font-size:11px;color:var(--warnt);line-height:1.7;margin-top:10px}
@media(max-width:560px){
 .row3{grid-template-columns:1fr 1fr;padding-bottom:8px;border-bottom:1px solid var(--line)}
 .ang{grid-template-columns:1fr}
}
</style></head><body><div class="wrap">
<a class="back" href="/">&larr; Back</a>
<h1>Relays, servos &amp; buttons</h1>
<div class="hint">Change names and pins, add or remove anything. Press Save and the ESP32 restarts with the new setup. All relays go OFF after saving. Google IDs are on the Google page now.</div>
<form method="POST" action="/hardware/save" onsubmit="return collect()">
<input type="hidden" name="rcount" id="rcount"><input type="hidden" name="scount" id="scount"><input type="hidden" name="bcount" id="bcount">
<div class="box">
 <div class="sub"><b>RELAYS (max 10)</b></div>
 <div id="relays"></div>
 <button type="button" class="add" onclick="newRelay()">+ Add relay</button>
</div>
<div class="box">
 <div class="sub"><b>SERVOS (max 4)</b></div>
 <div id="servos"></div>
 <button type="button" class="add" onclick="newServo()">+ Add servo</button>
</div>
<div class="box">
 <div class="sub"><b>ESP BUTTONS (max 6)</b></div>
 <div id="buttons"></div>
 <button type="button" class="add" onclick="newButton()">+ Add button</button>
 <div class="note">Latching = wall switch, stays ON/OFF. Push = spring button, fires on press. Wire the button between the pin and GND.</div>
</div>
<button class="main" type="submit">Save &amp; Restart</button>
</form>
</div>
<script>
let RP=[],BP=[],SB=100,uid=0;
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const $$=s=>[...document.querySelectorAll(s)];
function opts(list,val){return list.map(p=>'<option value="'+p+'"'+(p==val?' selected':'')+'>GPIO '+p+'</option>').join('');}
function items(){
 const a=[];
 $$('#relays .row2').forEach((d,i)=>a.push({k:d.dataset.k,n:d.querySelector('.rn').value.trim()||('Relay '+(i+1))}));
 $$('#servos .srv').forEach((d,i)=>a.push({k:d.dataset.k,n:(d.querySelector('.sn').value.trim()||('Servo '+(i+1)))+' (servo)'}));
 return a;
}
function tOpts(val){
 const a=items();
 const o=a.some(x=>x.k==val)?'':'<option value="" selected>-- choose --</option>';
 return o+a.map(x=>'<option value="'+x.k+'"'+(x.k==val?' selected':'')+'>'+esc(x.n)+'</option>').join('');
}
function refresh(){$$('select.tg').forEach(s=>{const v=s.value;s.innerHTML=tOpts(v);});}
function usedPins(){return new Set($$('#relays select.rp,#servos select.sp,#buttons select.pin').map(s=>+s.value));}
function freePin(list){const u=usedPins();const f=list.find(p=>!u.has(p));return f===undefined?list[0]:f;}
function del(b,cls){b.closest('.'+cls).remove();refresh();}
function addRelay(name,pin,orig){
 const d=document.createElement('div');d.className='row2';d.dataset.k='k'+(uid++);d.dataset.o=orig;
 d.innerHTML='<input class="rn" maxlength="20" placeholder="Name" value="'+esc(name)+'">'+
  '<select class="rp">'+opts(RP,pin)+'</select>'+
  '<button type="button" class="x" onclick="del(this,\'row2\')">&times;</button>';
 document.getElementById('relays').appendChild(d);
 refresh();
}
function newRelay(){
 if($$('#relays .row2').length>=10){alert('Max 10 relays');return;}
 addRelay('',freePin(RP),-1);
}
function addServo(name,pin,open,lock,orig){
 const d=document.createElement('div');d.className='srv';d.dataset.k='k'+(uid++);d.dataset.o=orig;d.dataset.p=pin;
 d.innerHTML='<div class="top"><input class="sn" maxlength="20" placeholder="Name, e.g. Door" value="'+esc(name)+'">'+
  '<select class="sp">'+opts(RP,pin)+'</select>'+
  '<button type="button" class="x" onclick="del(this,\'srv\')">&times;</button></div>'+
  '<div class="ang">'+
  '<div><label>OPEN angle = ON (0-180)</label><div class="tr"><input class="sa" type="number" min="0" max="180" value="'+open+'"><button type="button" onclick="tryA(this,\'sa\')">Try</button></div></div>'+
  '<div><label>LOCK angle = OFF (0-180)</label><div class="tr"><input class="sb" type="number" min="0" max="180" value="'+lock+'"><button type="button" onclick="tryA(this,\'sb\')">Try</button></div></div>'+
  '</div>';
 document.getElementById('servos').appendChild(d);
 refresh();
}
function newServo(){
 if($$('#servos .srv').length>=4){alert('Max 4 servos');return;}
 addServo('',freePin(RP),90,0,-1);
}
async function tryA(b,c){
 const d=b.closest('.srv'),o=+d.dataset.o;
 if(o<0||d.querySelector('.sp').value!=d.dataset.p){alert('This servo is new or its GPIO changed. Press Save first, then Try.');return;}
 const v=d.querySelector('.'+c).value,a=parseInt(v,10);
 if(v===''||isNaN(a)||a<0||a>180){alert('Angle must be 0 - 180');return;}
 try{
  const r=await fetch('/api/servo/test?id='+o+'&angle='+a);
  if(!r.ok)alert(await r.text());
 }catch(e){alert('The ESP32 did not answer');}
}
function addButton(pin,key,latching){
 const d=document.createElement('div');d.className='row3';
 d.innerHTML='<select class="pin">'+opts(BP,pin)+'</select>'+
  '<select class="tg">'+tOpts(key)+'</select>'+
  '<select class="lt"><option value="1"'+(latching?' selected':'')+'>Latching</option>'+
  '<option value="0"'+(!latching?' selected':'')+'>Push</option></select>'+
  '<button type="button" class="x" onclick="del(this,\'row3\')">&times;</button>';
 document.getElementById('buttons').appendChild(d);
}
function newButton(){
 if($$('#buttons .row3').length>=6){alert('Max 6 buttons');return;}
 const a=items();
 addButton(freePin(BP),a.length?a[0].k:'',true);
}
function hid(d,n,v){
 let h=d.querySelector('input.h');
 if(!h){h=document.createElement('input');h.type='hidden';h.className='h';d.appendChild(h);}
 h.name=n;h.value=v;
}
function collect(){
 const R=$$('#relays .row2'),S=$$('#servos .srv'),B=$$('#buttons .row3');
 if(R.length<1){alert('You need at least one relay');return false;}
 const pins=new Set();
 for(const s of $$('#relays select.rp,#servos select.sp,#buttons select.pin')){
  if(pins.has(s.value)){alert('GPIO '+s.value+' is used twice');return false;}
  pins.add(s.value);
 }
 for(const d of S){
  for(const c of ['.sa','.sb']){
   const v=d.querySelector(c).value,a=parseInt(v,10);
   if(v===''||isNaN(a)||a<0||a>180){alert('Servo angles must be 0 - 180');return false;}
  }
 }
 const idx={};
 R.forEach((d,i)=>{idx[d.dataset.k]=i;});
 S.forEach((d,k)=>{idx[d.dataset.k]=SB+k;});
 for(let i=0;i<B.length;i++){
  if(!(B[i].querySelector('.tg').value in idx)){alert('Button '+(i+1)+': choose what it controls');return false;}
 }
 R.forEach((d,i)=>{
  d.querySelector('.rn').name='rn'+i;d.querySelector('.rp').name='rp'+i;hid(d,'ro'+i,d.dataset.o);
 });
 S.forEach((d,i)=>{
  d.querySelector('.sn').name='sn'+i;d.querySelector('.sp').name='sp'+i;
  d.querySelector('.sa').name='sa'+i;d.querySelector('.sb').name='sb'+i;hid(d,'so'+i,d.dataset.o);
 });
 B.forEach((d,i)=>{
  d.querySelector('.pin').name='bp'+i;d.querySelector('.lt').name='bl'+i;
  hid(d,'bt'+i,idx[d.querySelector('.tg').value]);
 });
 document.getElementById('rcount').value=R.length;
 document.getElementById('scount').value=S.length;
 document.getElementById('bcount').value=B.length;
 return confirm('Save and restart ESP32? All relays will turn OFF.');
}
document.getElementById('relays').addEventListener('input',refresh);
document.getElementById('servos').addEventListener('input',refresh);
(async()=>{
 try{
  const s=await (await fetch('/api/hardware')).json();
  RP=s.rpins;BP=s.bpins;SB=s.sb;
  s.relays.forEach((r,i)=>addRelay(r.name,r.pin,i));
  s.servos.forEach((v,k)=>addServo(v.name,v.pin,v.open,v.lock,k));
  if(!s.relays.length)addRelay('Relay 1',RP[0],-1);
  const R=$$('#relays .row2'),S=$$('#servos .srv');
  s.buttons.forEach(b=>{
   let key='';
   if(b.target>=0&&b.target<s.relays.length)key=R[b.target].dataset.k;
   else if(b.target>=SB&&b.target-SB<S.length)key=S[b.target-SB].dataset.k;
   addButton(b.pin,key,b.latching);
  });
 }catch(e){alert('Could not load the settings. Refresh the page.');}
})();
</script></body></html>
)rawliteral";


// ================= الريموت =================
const char IR_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>IR Remote</title>
<style>
.map{display:flex;justify-content:space-between;align-items:center;background:var(--field);border-radius:10px;padding:11px 13px;margin-bottom:8px;font-size:13px}
.map code{color:var(--link);font-size:11px}
.del{background:#ef444422;color:var(--badt);border:1px solid #ef444455;border-radius:8px;padding:6px 11px;font-size:12px}
select{margin-bottom:4px}
.pinrow{display:grid;grid-template-columns:1fr 120px;gap:8px;margin-top:12px;align-items:center}
.pinrow select{margin:0}
</style></head><body><div class="wrap">
<a class="back" href="/">&larr; Back</a>
<h1>IR Remote</h1>
<div class="hint">Point the remote at the receiver and press a button while the page is listening.</div>
<div class="box">
 <div class="sub">RECEIVER</div><div class="st" id="st">--</div>
 <form class="pinrow" method="POST" action="/ir/pin" onsubmit="return confirm('Save the new pin and restart ESP32?')">
  <select name="pin" id="ipin"></select>
  <button class="b2" type="submit">Save pin</button>
 </form>
 <div class="hint" style="margin:8px 0 0">Pins used by relays, servos, buttons and the buzzer are not in the list. GPIO 12 is not in the list because the receiver can stop the ESP32 from starting.</div>
</div>
<div class="box">
 <div class="sub">LEARN A NEW BUTTON</div>
 <button class="main" style="margin-top:4px" onclick="listen()">Listen</button>
 <div class="st sub" id="lr" style="margin-top:10px">Not listening</div>
</div>
<div class="box" id="addBox" style="display:none">
 <div class="sub">CODE FOUND</div>
 <div class="st" id="code" style="margin-bottom:12px"></div>
 <select id="tgt"></select>
 <button class="main" onclick="save()">Save this button</button>
</div>
<div class="box">
 <div class="sub">SAVED BUTTONS</div>
 <div id="list"></div>
 <button class="danger" onclick="clearAll()">Delete all</button>
</div>
</div>
<script>
let learned=null,timer=null,pinsSet=false;
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
async function refresh(){
 try{
  const s=await (await fetch('/api/ir')).json();
  const st=document.getElementById('st');
  st.textContent='Ready on GPIO '+s.pin;st.className='st ok';
  if(!pinsSet){
   document.getElementById('ipin').innerHTML=s.pins.map(p=>'<option value="'+p+'"'+(p==s.pin?' selected':'')+'>GPIO '+p+'</option>').join('');
   pinsSet=true;
  }
  const l=document.getElementById('list');
  if(!s.maps.length){l.innerHTML='<div class="sub" style="margin:0 0 4px">No buttons saved yet</div>';}
  else{
   l.innerHTML=s.maps.map(m=>'<div class="map"><div><div>'+esc(m.name)+'</div>'+
    '<code>'+m.cmd+' / '+m.addr+' / '+m.proto+'</code></div>'+
    '<button class="del" onclick="del('+m.id+')">Delete</button></div>').join('');
  }
  document.getElementById('tgt').innerHTML=s.targets.map(t=>'<option value="'+t.v+'">'+esc(t.n)+(t.k=='servo'?' (servo)':'')+'</option>').join('');
  return s;
 }catch(e){return null;}
}
async function listen(){
 const lr=document.getElementById('lr');
 lr.textContent='Listening... press a button on the remote';
 lr.className='st warn';
 document.getElementById('addBox').style.display='none';
 await fetch('/ir/learn');
 clearTimeout(timer);
 timer=setTimeout(()=>{lr.textContent='Nothing received. Try again closer.';lr.className='st bad';},20000);
 poll();
}
async function poll(){
 try{
  const s=await (await fetch('/api/ir')).json();
  if(s.learned){
   clearTimeout(timer);
   learned=s;
   const lr=document.getElementById('lr');
   lr.textContent='Code received';lr.className='st ok';
   document.getElementById('code').textContent='CMD '+s.cmd+'  |  ADDR '+s.addr+'  |  PROTO '+s.proto;
   document.getElementById('addBox').style.display='block';
   return;
  }
 }catch(e){}
 timer=setTimeout(poll,600);
}
async function save(){
 if(!learned)return;
 const r=await fetch('/ir/add?proto='+learned.proto+'&addr='+learned.addr+'&cmd='+learned.cmd+
   '&target='+document.getElementById('tgt').value);
 if(!r.ok){alert(await r.text());return;}
 document.getElementById('addBox').style.display='none';
 const lr=document.getElementById('lr');
 lr.textContent='Saved. Press Listen to add another.';lr.className='st ok';
 refresh();
}
async function del(id){await fetch('/ir/del?id='+id);refresh();}
async function clearAll(){
 if(!confirm('Delete all IR buttons?'))return;
 await fetch('/ir/clear');refresh();
}
refresh();
</script></body></html>
)rawliteral";


// ================= جوجل =================
const char GOOGLE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Google Settings</title>
<style>
input{font-family:monospace}
.grow{display:grid;grid-template-columns:1fr 170px 40px;grid-template-areas:"id tg x";gap:8px;margin-bottom:8px;align-items:center}
.grow input{grid-area:id;padding:10px;font-size:13px}
.grow select{grid-area:tg;padding:10px;font-size:13px}
.grow .x{grid-area:x}
.x{background:#ef444422;color:var(--badt);border:1px solid #ef444455;border-radius:10px;font-size:16px;padding:8px 0}
button.add{width:100%;padding:11px;border:1px dashed var(--fline);background:transparent;color:var(--muted);margin-top:6px}
@media(max-width:560px){
 .grow{grid-template-columns:1fr 40px;grid-template-areas:"id x" "tg tg";padding-bottom:8px;border-bottom:1px solid var(--line)}
}
</style></head><body><div class="wrap">
<a class="back" href="/wifi">&larr; Back</a>
<h1>Google (Sinric Pro)</h1>
<div class="box"><div class="sub">Status</div><div class="st" id="gs">Loading...</div></div>
<form class="box" method="POST" action="/google/save" onsubmit="return collect()">
<div class="sub" style="font-weight:700">CREDENTIALS</div>
<label>App Key</label><input name="key" id="key" maxlength="40" autocomplete="off">
<label>App Secret <span id="sh"></span></label><input name="secret" type="password" maxlength="100" autocomplete="off" placeholder="Leave empty = keep current">
<div class="sub" style="margin-top:18px;font-weight:700">DEVICES</div>
<div class="hint" style="margin:0 0 10px">For a relay, make a <b>Switch</b> in Sinric Pro. For a servo, make a <b>Smart Lock</b>. Paste its Device ID here and choose what it controls.</div>
<div id="devs"></div>
<button type="button" class="add" onclick="newDev()">+ Add Google device</button>
<input type="hidden" name="gcount" id="gcount">
<button class="main" type="submit">Save &amp; Restart</button>
</form>
<div class="box"><button class="danger" style="margin:0" type="button" onclick="if(confirm('Reset keys and devices to the values in config.h?'))location.href='/google/reset'">Reset to config.h values</button></div>
</div>
<script>
let T=[];
const esc=s=>String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const $$=s=>[...document.querySelectorAll(s)];
function tOpts(v){
 return T.map(t=>'<option value="'+t.v+'"'+(t.v==v?' selected':'')+'>'+esc(t.n)+(t.k=='servo'?' (Lock)':' (Switch)')+'</option>').join('');
}
function addDev(id,t){
 const d=document.createElement('div');d.className='grow';
 d.innerHTML='<input maxlength="24" placeholder="Device ID (24 characters)" value="'+esc(id)+'">'+
  '<select>'+tOpts(t)+'</select>'+
  '<button type="button" class="x" onclick="this.parentNode.remove()">&times;</button>';
 document.getElementById('devs').appendChild(d);
}
function newDev(){
 if(!T.length){alert('Add a relay or a servo first');return;}
 if($$('#devs .grow').length>=14){alert('Max 14 devices');return;}
 const used=new Set($$('#devs select').map(s=>s.value));
 const f=T.find(t=>!used.has(String(t.v)));
 addDev('',f?f.v:T[0].v);
}
function collect(){
 const D=$$('#devs .grow');
 const ids=new Set(),tg=new Set();
 for(const d of D){
  const i=d.querySelector('input');i.value=i.value.trim();
  if(!/^[0-9a-fA-F]{24}$/.test(i.value)){alert('Device ID must be 24 characters (0-9 and a-f)');i.focus();return false;}
  if(ids.has(i.value)){alert('The same Device ID is written twice');return false;}
  ids.add(i.value);
  const t=d.querySelector('select').value;
  if(tg.has(t)){alert('Each relay or servo can have only one Google device');return false;}
  tg.add(t);
 }
 D.forEach((d,i)=>{d.querySelector('input').name='gi'+i;d.querySelector('select').name='gt'+i;});
 document.getElementById('gcount').value=D.length;
 return confirm('Save and restart ESP32?');
}
async function load(){
 try{
  const s=await (await fetch('/api/google')).json();
  T=s.targets;
  document.getElementById('key').value=s.key;
  document.getElementById('sh').textContent=s.secretHint?('(saved: ****'+s.secretHint+')'):'(not set)';
  s.devices.forEach(d=>addDev(d.id,d.t));
  const g=document.getElementById('gs');
  if(!s.key){g.textContent='Not configured';g.className='st bad';}
  else if(s.cloud){g.textContent='Connected - '+s.count+' devices';g.className='st ok';}
  else{g.textContent='Connecting... ('+s.count+' devices)';g.className='st bad';}
 }catch(e){}
}
load();
</script></body></html>
)rawliteral";


// ================= التحديث من الموقع =================
const char UPDATE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="stylesheet" href="/theme.css"><script src="/theme.js"></script>
<title>Firmware Update</title>
<style>
button:disabled{opacity:.5}
.bar{height:12px;background:var(--field);border:1px solid var(--line);border-radius:6px;overflow:hidden;margin-top:14px}
.fill{height:100%;width:0;background:#22c55e;transition:.2s}
.warnline{font-size:12px;color:var(--badt);line-height:1.6}
</style></head><body><div class="wrap">
<a class="back" href="/wifi">&larr; Back</a>
<h1>Firmware Update</h1>
<div class="box"><div class="sub">Current version</div><div class="st" id="ver">--</div></div>
<div class="box">
<div class="sub">Choose the .bin file (Arduino IDE &rarr; Sketch &rarr; Export Compiled Binary)</div>
<input type="file" id="f" accept=".bin">
<button class="main" id="go" onclick="up()">Upload &amp; Install</button>
<div class="bar"><div class="fill" id="fill"></div></div>
<div class="sub" id="msg" style="margin-top:8px"></div>
</div>
<div class="warnline">Do not close this page or unplug the ESP32 during the update.</div>
</div>
<script>
fetch('/api/state').then(r=>r.json()).then(s=>{document.getElementById('ver').textContent=s.fw;});
function up(){
 const f=document.getElementById('f').files[0],m=document.getElementById('msg'),b=document.getElementById('go');
 if(!f){m.textContent='Choose a .bin file first';return;}
 if(!f.name.toLowerCase().endsWith('.bin')){m.textContent='File must end with .bin';return;}
 if(!confirm('Install '+f.name+' ?'))return;
 b.disabled=true;
 const fd=new FormData();fd.append('update',f,f.name);
 const x=new XMLHttpRequest();
 x.upload.onprogress=e=>{if(e.lengthComputable){const p=Math.round(e.loaded*100/e.total);
  document.getElementById('fill').style.width=p+'%';m.textContent='Uploading '+p+'%';}};
 x.onload=()=>{
  if(x.status==200){m.textContent='Done! Restarting... the page will reload in 15 seconds';
   setTimeout(()=>{location.href='/';},15000);}
  else{m.textContent=x.responseText||'Update failed';b.disabled=false;}
 };
 x.onerror=()=>{m.textContent='Upload failed, try again';b.disabled=false;};
 x.open('POST','/update');x.send(fd);
}
</script></body></html>
)rawliteral";