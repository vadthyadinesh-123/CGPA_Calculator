# CGPA_Calculator_
CGPA Calculator is a simple, user-friendly tool that calculates a student's Cumulative Grade Point Average from semester-wise SGPA and credits. It uses the credit-weighted formula CGPA = Σ(SGPA × credits) ÷ Σ(credits), validates the inputs, and also shows an approximate percentage. The project has a C program for the console and a responsive web interface that works on phones and computers
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<title>CGPA Calculator · Dinesh Vadthya</title>
<style>
:root{--bg:#f4f5fb;--card:#fff;--text:#1b1f2a;--muted:#667085;--accent:#6366f1;--accent2:#8b5cf6;--accent-text:#fff;--border:#e4e7f0;--shadow:0 10px 30px rgba(79,70,229,.12);
box-sizing:border-box;padding-top:env(safe-area-inset-top,0px);padding-bottom:env(safe-area-inset-bottom,0px)}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#0f111a;--card:#1a1d2a;--text:#eef0f8;--muted:#9aa1b8;--accent:#818cf8;--accent2:#a78bfa;--accent-text:#0f111a;--border:#2a2e42;--shadow:0 10px 30px rgba(0,0,0,.4)}}
:root[data-theme="dark"]{--bg:#0f111a;--card:#1a1d2a;--text:#eef0f8;--muted:#9aa1b8;--accent:#818cf8;--accent2:#a78bfa;--accent-text:#0f111a;--border:#2a2e42;--shadow:0 10px 30px rgba(0,0,0,.4)}
html{scroll-padding-top:env(safe-area-inset-top,0px)}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--text);font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;line-height:1.5}
.hero{background:linear-gradient(135deg,#4f46e5,#7c3aed 60%,#c026d3);color:#fff;text-align:center;padding:48px 20px 90px;border-radius:0 0 36px 36px}
.avatar{width:84px;height:84px;margin:0 auto 14px;border-radius:50%;background:rgba(255,255,255,.18);border:2px solid rgba(255,255,255,.55);display:flex;align-items:center;justify-content:center;font-size:1.9rem;font-weight:700;letter-spacing:1px;backdrop-filter:blur(6px)}
.hero h1{margin:0;font-size:clamp(1.7rem,6vw,2.5rem);letter-spacing:.3px}
.chip{display:inline-block;margin-top:10px;padding:6px 16px;border-radius:999px;background:rgba(255,255,255,.18);border:1px solid rgba(255,255,255,.35);font-size:.92rem}
.hero p{margin:16px auto 0;max-width:420px;opacity:.9}
main{max-width:560px;margin:-56px auto 0;padding:0 16px 40px}
.card{background:var(--card);border:1px solid var(--border);border-radius:20px;padding:22px;box-shadow:var(--shadow)}
.card h2{margin:0 0 14px;font-size:1.15rem}
.row{display:grid;grid-template-columns:1fr 1fr 36px;gap:8px;margin-bottom:10px;align-items:center}
.row.head{color:var(--muted);font-size:.8rem;margin-bottom:4px}
input{width:100%;padding:11px;border:1px solid var(--border);border-radius:12px;background:var(--bg);color:var(--text);font-size:1rem}
input:focus{outline:2px solid var(--accent);border-color:transparent}
button{cursor:pointer;border:0;border-radius:12px;font-size:1rem;padding:11px 14px}
.x{background:transparent;color:var(--muted);padding:6px}
.add{background:transparent;color:var(--accent);border:1px dashed var(--accent);width:100%;margin:6px 0 14px}
.calc{background:linear-gradient(135deg,var(--accent),var(--accent2));color:var(--accent-text);width:100%;font-weight:600}
#result{margin-top:20px;display:none;text-align:center;padding:18px;border-radius:16px;background:var(--bg);border:1px solid var(--border)}
#result .big{font-size:3rem;font-weight:800;background:linear-gradient(135deg,var(--accent),var(--accent2));-webkit-background-clip:text;background-clip:text;color:transparent}
#result .sub{color:var(--muted)}
#err{color:#d92d20;text-align:center;margin-top:12px;min-height:1.2em}
footer{text-align:center;color:var(--muted);font-size:.85rem;margin-top:22px}
footer b{color:var(--text)}
</style>
</head>
<body>
<section class="hero">
<div class="avatar">DV</div>
<h1>Dinesh Vadthya</h1>
<span class="chip">Scholar No: 26U010136</span>
<p>Welcome to my CGPA Calculator. Add your semesters below and see your result instantly.</p>
</section>
<main>
<div class="card">
<h2>🎓 Calculate your CGPA</h2>
<div class="row head"><span>SGPA</span><span>Credits</span><span></span></div>
<div id="rows"></div>
<button class="add" onclick="addRow()">+ Add semester</button>
<button class="calc" onclick="calc()">Calculate CGPA</button>
<div id="err"></div>
<div id="result">
<div class="big" id="cgpa">0.00</div>
<div class="sub">CGPA · <span id="credits">0</span> credits</div>
<div class="sub">≈ <span id="pct">0</span>% (CGPA × 9.5)</div>
</div>
</div>
<footer>CGPA = Σ(SGPA × credits) ÷ Σ(credits)<br>Made by <b>Dinesh Vadthya</b> · 26U010136</footer>
</main>
<script>
function addRow(){
  var d=document.createElement('div');d.className='row';
  d.innerHTML='<input type="number" step="0.01" min="0" max="10" placeholder="e.g. 8.5" inputmode="decimal">'+
  '<input type="number" step="0.5" min="0" placeholder="e.g. 22" inputmode="decimal">'+
  '<button class="x" aria-label="Remove" onclick="this.parentNode.remove()">✕</button>';
  document.getElementById('rows').appendChild(d);
}
function calc(){
  var rows=document.querySelectorAll('#rows .row'),pts=0,cr=0,err=document.getElementById('err');
  err.textContent='';
  for(var i=0;i<rows.length;i++){
    var v=rows[i].querySelectorAll('input'),s=parseFloat(v[0].value),c=parseFloat(v[1].value);
    if(isNaN(s)&&isNaN(c))continue;
    if(isNaN(s)||isNaN(c)||s<0||s>10||c<=0){err.textContent='Check semester '+(i+1)+': SGPA must be 0–10 and credits above 0.';return}
    pts+=s*c;cr+=c;
  }
  if(!cr){err.textContent='Add at least one semester.';return}
  var g=pts/cr;
  document.getElementById('cgpa').textContent=g.toFixed(2);
  document.getElementById('credits').textContent=cr;
  document.getElementById('pct').textContent=(g*9.5).toFixed(2);
  document.getElementById('result').style.display='block';
}
addRow();addRow();
</script>
</body>
</html>    printf("Approx. percentage: %.2f%%\n", cgpa * 9.5);    return 0;}
