#pragma once
// =====================================================
//  ألوان اللايت مود والدارك مود — متعدلش هنا
// =====================================================

const char THEME_CSS[] PROGMEM = R"rawliteral(
:root{--bg1:#1e293b;--bg2:#0b1120;--card:#1e293b;--line:#334155;--field:#0f172a;--fline:#475569;--text:#e2e8f0;--muted:#94a3b8;--dim:#64748b;--chip:#334155;--track:#475569;--okt:#4ade80;--badt:#fca5a5;--warnt:#f59e0b;--link:#38bdf8;--shadow:none;color-scheme:dark}
@media (prefers-color-scheme:light){:root:not([data-theme=dark]){--bg1:#ffffff;--bg2:#e2e8f0;--card:#ffffff;--line:#cbd5e1;--field:#f1f5f9;--fline:#cbd5e1;--text:#0f172a;--muted:#475569;--dim:#64748b;--chip:#e2e8f0;--track:#cbd5e1;--okt:#15803d;--badt:#b91c1c;--warnt:#b45309;--link:#0284c7;--shadow:0 1px 4px #0f172a1a;color-scheme:light}}
:root[data-theme=light]{--bg1:#ffffff;--bg2:#e2e8f0;--card:#ffffff;--line:#cbd5e1;--field:#f1f5f9;--fline:#cbd5e1;--text:#0f172a;--muted:#475569;--dim:#64748b;--chip:#e2e8f0;--track:#cbd5e1;--okt:#15803d;--badt:#b91c1c;--warnt:#b45309;--link:#0284c7;--shadow:0 1px 4px #0f172a1a;color-scheme:light}
*{box-sizing:border-box;margin:0;padding:0;font-family:-apple-system,Segoe UI,Roboto,sans-serif}
body{background:radial-gradient(circle at top,var(--bg1),var(--bg2) 70%);background-attachment:fixed;color:var(--text);min-height:100vh;padding:20px 20px 80px;transition:background .3s,color .3s}
.wrap{max-width:560px;margin:auto}
a{color:var(--link)}
a.back{color:var(--muted);text-decoration:none;font-size:14px}
h1{font-size:20px;margin:14px 0 18px}
.hint{font-size:12px;color:var(--dim);line-height:1.7;margin-bottom:14px}
.box{background:var(--card);border:1px solid var(--line);border-radius:16px;padding:16px;margin-bottom:14px;box-shadow:var(--shadow)}
.msg{line-height:1.8}
.sub{font-size:12px;color:var(--muted);margin-bottom:6px}
.st{font-weight:700}
.ok{color:var(--okt)}.bad{color:var(--badt)}.warn{color:var(--warnt)}
.head{display:flex;justify-content:space-between;align-items:center;gap:8px}
label{display:block;font-size:13px;color:var(--muted);margin:10px 0 6px}
input,select{width:100%;padding:12px;border-radius:10px;border:1px solid var(--fline);background:var(--field);color:var(--text);font-size:14px}
input[type=checkbox]{width:20px;height:20px;padding:0;accent-color:#22c55e;flex-shrink:0}
.chk{display:flex;align-items:center;gap:10px;font-size:14px;color:var(--text);margin:4px 0 12px;cursor:pointer}
button,.b2{padding:12px 16px;border-radius:12px;border:0;font-weight:700;cursor:pointer;font-size:14px}
button.main{width:100%;margin-top:14px;background:#22c55e;color:#0f172a}
button.alt{width:100%;margin-top:8px;border:1px solid var(--fline);background:var(--field);color:var(--text)}
button.danger{width:100%;margin-top:8px;background:#ef444422;color:var(--badt);border:1px solid #ef444455}
.b2{background:var(--chip);color:var(--text);text-decoration:none;display:inline-block}
.themebtn{position:fixed;right:16px;bottom:16px;width:46px;height:46px;border-radius:50%;border:1px solid var(--line);background:var(--card);color:var(--text);font-size:20px;padding:0;box-shadow:0 4px 14px #0005;z-index:9}
)rawliteral";

const char THEME_JS[] PROGMEM = R"rawliteral(
(function(){
 var d=document.documentElement,K='rose-theme';
 try{var t=localStorage.getItem(K);if(t)d.setAttribute('data-theme',t);}catch(e){}
 function cur(){
  var a=d.getAttribute('data-theme');if(a)return a;
  return (window.matchMedia&&matchMedia('(prefers-color-scheme: light)').matches)?'light':'dark';
 }
 document.addEventListener('DOMContentLoaded',function(){
  var b=document.createElement('button');b.type='button';b.className='themebtn';
  function ic(){var l=cur()==='light';b.textContent=l?'\u263E':'\u2600';b.title=l?'Dark mode':'Light mode';}
  b.onclick=function(){
   var n=cur()==='light'?'dark':'light';
   d.setAttribute('data-theme',n);
   try{localStorage.setItem(K,n);}catch(e){}
   ic();
  };
  ic();document.body.appendChild(b);
  if(window.matchMedia){var m=matchMedia('(prefers-color-scheme: light)');if(m.addEventListener)m.addEventListener('change',ic);}
 });
})();
)rawliteral";