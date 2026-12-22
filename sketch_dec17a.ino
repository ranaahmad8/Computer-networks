#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "250901052";
const char* AP_PASS = "12345678";

WebServer server(80);

const char PAGE[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<link rel="icon" href="data:,">
<title>6G - The Future of Wireless</title>
<style>
:root{--bg:#050816;--c1:#22d3ee;--c2:#8b5cf6;--c3:#f472b6;--tx:#e6ecff;--mu:#93a0c8;--card:rgba(255,255,255,.06);--bd:rgba(255,255,255,.12)}
*{box-sizing:border-box;margin:0;padding:0}
html{scroll-behavior:smooth}
body{background:var(--bg);color:var(--tx);font:16px/1.6 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;overflow-x:hidden}
#bg{position:fixed;inset:0;z-index:-1}
nav{position:sticky;top:0;z-index:9;display:flex;justify-content:space-between;align-items:center;padding:12px 5%;background:rgba(5,8,22,.75);backdrop-filter:blur(10px);border-bottom:1px solid var(--bd)}
.logo{font-weight:800;letter-spacing:1px}.logo b{color:var(--c1)}
nav div a{color:var(--mu);text-decoration:none;margin-left:18px;font-size:14px;transition:.2s}nav div a:hover{color:var(--c1)}
section,header{max-width:1050px;margin:auto;padding:80px 5%}
.hero{min-height:90vh;display:flex;flex-direction:column;justify-content:center;text-align:center;align-items:center}
.tag{padding:6px 14px;border:1px solid var(--bd);border-radius:99px;color:var(--c1);font-size:13px;margin-bottom:18px;background:var(--card)}
h1{font-size:clamp(40px,9vw,88px);line-height:1.05;font-weight:900}
.g{background:linear-gradient(90deg,var(--c1),var(--c2),var(--c3),var(--c1));background-size:300%;-webkit-background-clip:text;background-clip:text;color:transparent;animation:flow 6s linear infinite}
@keyframes flow{to{background-position:300%}}
.hero p{max-width:620px;margin:18px auto 26px;color:var(--mu)}
.btn{display:inline-block;padding:12px 26px;margin:4px;border-radius:99px;border:0;cursor:pointer;font-weight:700;font-size:15px;color:#04101f;background:linear-gradient(90deg,var(--c1),var(--c2));text-decoration:none;box-shadow:0 0 24px rgba(34,211,238,.35);transition:.2s}
.btn:hover{transform:translateY(-2px) scale(1.03)}
h2{font-size:clamp(26px,5vw,40px);margin-bottom:8px}
.sub{color:var(--mu);margin-bottom:26px}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(230px,1fr));gap:16px}
.card{background:var(--card);border:1px solid var(--bd);border-radius:16px;padding:20px;backdrop-filter:blur(6px);transition:.25s}
.card:hover{transform:translateY(-4px);border-color:var(--c1)}
.num{font-size:38px;font-weight:900;color:var(--c1)}
.rv{opacity:0;transform:translateY(30px);transition:opacity .8s,transform .8s}.rv.in{opacity:1;transform:none}
.tabs{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:16px}
.tabs button{padding:8px 16px;border-radius:99px;border:1px solid var(--bd);background:var(--card);color:var(--tx);cursor:pointer;font-size:14px}
.tabs button.on{background:linear-gradient(90deg,var(--c1),var(--c2));color:#04101f;font-weight:700}
.row{display:flex;align-items:center;gap:12px;margin:14px 0}
.row span:first-child{width:44px;font-weight:700}
.bar{flex:1;height:22px;background:rgba(255,255,255,.08);border-radius:99px;overflow:hidden}
.bar i{display:block;height:100%;width:0;border-radius:99px;background:linear-gradient(90deg,var(--c1),var(--c2));transition:width 1s cubic-bezier(.2,.8,.2,1)}
.row:last-child .bar i{background:linear-gradient(90deg,var(--c2),var(--c3))}
.val{min-width:110px;text-align:right;color:var(--mu);font-size:14px}
input[type=range]{width:100%;accent-color:var(--c1);margin:8px 0 14px}
.tc{cursor:pointer}.tc h3 span{font-size:28px;display:block}
.tc p{max-height:0;overflow:hidden;color:var(--mu);transition:max-height .4s}
.tc.open p{max-height:160px;margin-top:8px}.tc small{color:var(--c1)}
footer{text-align:center;padding:40px 5%;color:var(--mu);border-top:1px solid var(--bd);font-size:14px}
.live:before{content:"";display:inline-block;width:9px;height:9px;margin-right:8px;border-radius:50%;background:#34d399;animation:p 1.4s infinite}
@keyframes p{0%{box-shadow:0 0 0 0 rgba(52,211,153,.7)}100%{box-shadow:0 0 0 9px rgba(52,211,153,0)}}
@media(max-width:600px){nav div a:nth-child(n+4){display:none}.val{min-width:84px}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
</style></head><body>
<canvas id="bg"></canvas>
<nav><div class="logo"><b>6G</b> Network</div>
<div><a href="#about">About</a><a href="#compare">Compare</a><a href="#speed">Speed Lab</a><a href="#tech">Technology</a><a href="#uses">Uses</a></div></nav>

<header class="hero" id="home">
<span class="tag">Hosted live on an ESP32 &middot; WiFi 251201017</span>
<h1>Welcome to <span class="g">6G</span></h1>
<p>The next generation of wireless: terahertz speeds, near-zero latency and AI built into the network itself.</p>
<div><a class="btn" href="#about">Explore 6G</a><a class="btn" href="#speed">Try the Speed Lab</a></div>
</header>

<section id="about"><div class="rv"><h2>What is 6G?</h2>
<p class="sub">6G is the planned successor to 5G. It aims to connect people, machines and AI seamlessly, using much higher frequencies, smarter antennas and networks that can sense and learn. Standards are still being defined, so all figures are targets.</p>
<div class="grid">
<div class="card"><div class="num" data-to="1000" data-s=" Gbps">0</div>Target peak speed (up to 1 Tbps)</div>
<div class="card"><div class="num" data-to="0.1" data-d="1" data-s=" ms">0</div>Target latency, under a tenth of a millisecond</div>
<div class="card"><div class="num" data-to="2030">0</div>Expected first commercial rollout (approx.)</div>
</div></div></section>

<section id="compare"><div class="rv" data-go="initCmp"><h2>4G vs 5G vs 6G</h2>
<p class="sub" id="note"></p>
<div class="tabs" id="tabs"><button data-k="speed">Peak speed</button><button data-k="lat">Latency</button><button data-k="den">Devices per km&sup2;</button></div>
<div id="cmp">
<div class="row"><span>4G</span><div class="bar"><i></i></div><span class="val"></span></div>
<div class="row"><span>5G</span><div class="bar"><i></i></div><span class="val"></span></div>
<div class="row"><span>6G</span><div class="bar"><i></i></div><span class="val"></span></div>
</div></div></section>

<section id="speed"><div class="rv"><h2>Speed Lab</h2>
<p class="sub">Pick a file size and race the three generations (theoretical peak speeds). Bars play at a scaled speed, labels show the real time.</p>
<div class="card">
<div>File size: <b id="gbv">10 GB</b></div>
<input type="range" id="gb" min="1" max="100" value="10">
<div id="sim">
<div class="row"><span>4G</span><div class="bar"><i></i></div><span class="val"></span></div>
<div class="row"><span>5G</span><div class="bar"><i></i></div><span class="val"></span></div>
<div class="row"><span>6G</span><div class="bar"><i></i></div><span class="val"></span></div>
</div>
<button class="btn" id="go">Start download</button>
</div></div></section>

<section id="tech"><div class="rv"><h2>Key Technologies</h2>
<p class="sub">Tap a card to learn more.</p>
<div class="grid">
<div class="card tc"><h3><span>&#128225;</span>Terahertz Waves</h3><small>Tap to open</small><p>Frequencies of 0.1 to 10 THz give huge bandwidth for extreme speeds, but the signal travels a shorter distance.</p></div>
<div class="card tc"><h3><span>&#129504;</span>AI-Native Network</h3><small>Tap to open</small><p>AI tunes routing, power and spectrum in real time, so the network learns and heals itself.</p></div>
<div class="card tc"><h3><span>&#129694;</span>Smart Surfaces</h3><small>Tap to open</small><p>Reconfigurable intelligent surfaces turn walls into mirrors that steer signals around obstacles.</p></div>
<div class="card tc"><h3><span>&#128752;</span>Satellite + Ground</h3><small>Tap to open</small><p>Non-terrestrial networks add satellites and drones to cover oceans, mountains and remote villages.</p></div>
<div class="card tc"><h3><span>&#128065;</span>Sensing + Comms</h3><small>Tap to open</small><p>The network also works like radar, detecting motion and position while it carries data.</p></div>
<div class="card tc"><h3><span>&#128274;</span>Quantum-Safe Security</h3><small>Tap to open</small><p>New encryption methods are designed to stay secure even against future quantum computers.</p></div>
</div></div></section>

<section id="uses"><div class="rv"><h2>What 6G Will Enable</h2>
<p class="sub">Applications that need more than 5G can give.</p>
<div class="grid">
<div class="card"><h3>&#128126; Holographic calls</h3><p class="sub">Life-size 3D telepresence.</p></div>
<div class="card"><h3>&#129657; Remote surgery</h3><p class="sub">Surgeons operate across continents with instant feedback.</p></div>
<div class="card"><h3>&#127961; Digital-twin cities</h3><p class="sub">Live virtual copies of traffic, energy and buildings.</p></div>
<div class="card"><h3>&#128663; Self-driving traffic</h3><p class="sub">Cars and roads talk to each other in under a millisecond.</p></div>
</div></div></section>

<footer>Computer Networks &middot; Assignment 2 &middot; Served by an ESP32 Access Point<br>
<span class="live" id="st">connecting...</span><br>
<small>Figures are research targets; 6G standards are not final.</small></footer>

<script>
const $=(s,r=document)=>r.querySelector(s),$$=(s,r=document)=>[...r.querySelectorAll(s)];
const cv=$('#bg'),cx=cv.getContext('2d');let W,H,P=[];
function rs(){W=cv.width=innerWidth;H=cv.height=innerHeight;P=Array.from({length:W<700?35:65},()=>({x:Math.random()*W,y:Math.random()*H,vx:(Math.random()-.5)*.6,vy:(Math.random()-.5)*.6}))}
rs();addEventListener('resize',rs);
(function a(){cx.clearRect(0,0,W,H);P.forEach((p,i)=>{p.x=(p.x+p.vx+W)%W;p.y=(p.y+p.vy+H)%H;cx.fillStyle='#22d3ee';cx.fillRect(p.x,p.y,2,2);
for(let j=i+1;j<P.length;j++){const q=P[j],d=Math.hypot(p.x-q.x,p.y-q.y);if(d<110){cx.strokeStyle='rgba(139,92,246,'+(1-d/110)*.5+')';cx.beginPath();cx.moveTo(p.x,p.y);cx.lineTo(q.x,q.y);cx.stroke()}}});requestAnimationFrame(a)})();
function cnt(el){const to=+el.dataset.to,dec=+el.dataset.d||0,suf=el.dataset.s||'',t0=performance.now();
(function f(t){const k=Math.min((t-t0)/1500,1),v=to*(1-Math.pow(1-k,3));el.textContent=v.toFixed(dec)+suf;if(k<1)requestAnimationFrame(f)})(t0)}
const io=new IntersectionObserver(es=>es.forEach(e=>{if(e.isIntersecting){e.target.classList.add('in');$$('.num',e.target).forEach(cnt);if(e.target.dataset.go)window[e.target.dataset.go]();io.unobserve(e.target)}}),{threshold:.15});
$$('.rv').forEach(e=>io.observe(e));
const M={speed:{l:['1 Gbps','20 Gbps','1 Tbps'],w:[28,62,100],n:'Higher is better (bars not to scale)'},
lat:{l:['~10 ms','~1 ms','<0.1 ms'],w:[100,45,12],n:'Lower is better (shorter bar = faster)'},
den:{l:['100 thousand','1 million','10 million'],w:[30,65,100],n:'Higher is better (bars not to scale)'}};
function show(k,b){$$('#tabs button').forEach(x=>x.classList.toggle('on',x===b));$('#note').textContent=M[k].n;
$$('#cmp .row').forEach((r,i)=>{$('i',r).style.width=M[k].w[i]+'%';$('.val',r).textContent=M[k].l[i]})}
$$('#tabs button').forEach(b=>b.onclick=()=>show(b.dataset.k,b));
function initCmp(){show('speed',$('#tabs button'))}
const R=[1,20,1000];
function fmt(s){return s<1?(s*1000).toFixed(s<.01?1:0)+' ms':s<60?s.toFixed(1)+' s':(s/60).toFixed(1)+' min'}
function lab(run){const g=+$('#gb').value;$('#gbv').textContent=g+' GB';const t=R.map(r=>g*8/r);
$$('#sim .row').forEach((r,i)=>{$('.val',r).textContent=fmt(t[i]);const b=$('i',r);b.style.transition='none';b.style.width='0';
if(run){void b.offsetWidth;b.style.transition='width '+Math.max(.15,t[i]/t[0]*4)+'s linear';b.style.width='100%'}})}
$('#gb').oninput=()=>lab(0);$('#go').onclick=()=>lab(1);lab(0);
$$('.tc').forEach(c=>c.onclick=()=>{c.classList.toggle('open');$('small',c).textContent=c.classList.contains('open')?'Tap to close':'Tap to open'});
function st(){fetch('/status').then(r=>r.json()).then(d=>{$('#st').textContent='Live from ESP32 \u00b7 '+d.clients+' device(s) connected \u00b7 up '+d.uptime+' s'}).catch(()=>{$('#st').textContent='ESP32 offline (preview)'})}
st();setInterval(st,6000);
</script></body></html>)rawliteral";

void handleRoot() {
  server.sendHeader("Cache-Control", "max-age=300");
  server.send_P(200, "text/html", PAGE);
}

void handleStatus() {
  String j = "{\"clients\":" + String(WiFi.softAPgetStationNum()) +
             ",\"uptime\":" + String(millis() / 1000) + "}";
  server.send(200, "application/json", j);
}

void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 8);
  delay(100);
  Serial.print("AP name: ");  Serial.println(AP_SSID);
  Serial.print("AP IP  : ");  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}