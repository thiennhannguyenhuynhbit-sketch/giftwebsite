<!doctype html>
<html lang="vi">
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<title>Surprise — You're in BIT!</title>
<style>
  :root{--bg:#05031a;--card:#0f1226;--accent:#ffb84d;--muted:#cfcfe0}
  html,body{height:100%;margin:0;font-family:Inter,system-ui,Segoe UI,Roboto,"Helvetica Neue",Arial;}
  body{background:radial-gradient(ellipse at center,#0b0630 0%, #03020a 60%), var(--bg); color:#fff; display:flex;align-items:center;justify-content:center;padding:20px;}
  .stage{width:920px;max-width:100%;height:560px;max-height:80vh;border-radius:18px;position:relative;overflow:hidden;box-shadow:0 10px 40px rgba(2,6,23,.6);background:linear-gradient(180deg, rgba(255,255,255,0.02), transparent);}
  canvas#stars{position:absolute;inset:0;display:block;}
  .overlay{position:absolute;inset:0;pointer-events:none;}
  .card{position:absolute;left:50%;top:50%;transform:translate(-50%,-50%);width:78%;max-width:720px;background:linear-gradient(180deg, rgba(255,255,255,0.03), rgba(255,255,255,0.01));border-radius:14px;padding:28px 30px;text-align:center;backdrop-filter:blur(6px);pointer-events:auto;}
  h1{margin:0 0 8px;font-size:22px;color:var(--accent);letter-spacing:0.6px}
  .lines{font-size:16px;color:var(--muted);line-height:1.45;min-height:120px;display:flex;flex-direction:column;gap:8px;align-items:center;justify-content:center;padding:6px 12px;}
  .line{opacity:0;transform:translateY(6px);transition:all .45s cubic-bezier(.2,.9,.2,1);white-space:nowrap;}
  .line.show{opacity:1;transform:none;}
  .controls{margin-top:18px;display:flex;gap:12px;justify-content:center;align-items:center;}
  .btn{background:transparent;border:1px solid rgba(255,255,255,0.08);padding:10px 14px;border-radius:10px;color:#fff;cursor:pointer;backdrop-filter:blur(4px);}
  .btn.primary{background:linear-gradient(90deg, rgba(255,184,77,0.12), rgba(255,133,90,0.06));border:1px solid rgba(255,184,77,0.18);color:var(--accent)}
  .small-hint{font-size:12px;color:#aaa;margin-top:8px}
  /* heart */
  .heart{position:absolute;width:32px;height:32px;pointer-events:none;transform:translate(-50%,-50%);opacity:0;transition:transform .45s, opacity .6s;}
  .heart svg{width:100%;height:100%}
  /* confetti pieces */
  .confetti{position:absolute;width:10px;height:14px;opacity:0.95;will-change:transform,opacity}
  @media (max-width:600px){ .card{width:92%;padding:18px} h1{font-size:18px} .lines{font-size:14px} }
</style>
</head>
<body>
  <div class="stage" id="stage" aria-live="polite">
    <canvas id="stars"></canvas>
    <div class="overlay">
      <div class="card" id="card" role="dialog" aria-label="Surprise message">
        <h1>🎈 Surpriseee! Welcome to the BIT Family!</h1>
        <div class="lines" id="lines"></div>
        <div class="controls">
          <button class="btn primary" id="revealBtn">Open your gift</button>
          <button class="btn" id="resetBtn">Try again</button>
        </div>
        <div class="small-hint">Double-tap anywhere for a heart • Drag background to tilt</div>
      </div>
    </div>
  </div>

  <script>
  /* ---------- setup stars canvas (simple particle field) ---------- */
  const canvas = document.getElementById('stars');
  const ctx = canvas.getContext('2d');
  let W, H, stars = [], starCount = 180;
  function resize(){ W = canvas.width = stage.clientWidth; H = canvas.height = stage.clientHeight; initStars(); }
  const stage = document.getElementById('stage');
  window.addEventListener('resize', resize);
  function rnd(a,b){return Math.random()*(b-a)+a}
  function initStars(){
    stars = [];
    for(let i=0;i<starCount;i++){
      stars.push({
        x: rnd(0,W), y: rnd(0,H),
        r: Math.random()*1.8+0.2,
        a: Math.random()*Math.PI*2,
        speed: rnd(0.0005,0.002)
      });
    }
  }
  function draw(t){
    ctx.clearRect(0,0,W,H);
    // subtle gradient nebula
    let g = ctx.createRadialGradient(W*0.7, H*0.2, 30, W*0.5, H*0.6, Math.max(W,H));
    g.addColorStop(0,'rgba(120,80,200,0.06)'); g.addColorStop(0.4,'rgba(60,40,120,0.03)'); g.addColorStop(1,'transparent');
    ctx.fillStyle = g; ctx.fillRect(0,0,W,H);
    // stars
    for(let s of stars){
      s.x += Math.cos(s.a)*s.speed*W;
      s.y += Math.sin(s.a)*s.speed*H;
      s.a += 0.0002;
      // wrap
      if(s.x < -10) s.x = W+10;
      if(s.x > W+10) s.x = -10;
      if(s.y < -10) s.y = H+10;
      if(s.y > H+10) s.y = -10;
      ctx.beginPath();
      ctx.globalAlpha = 0.9;
      ctx.fillStyle = 'white';
      ctx.arc(s.x, s.y, s.r, 0, Math.PI*2);
      ctx.fill();
    }
    requestAnimationFrame(draw);
  }
  resize(); requestAnimationFrame(draw);

  /* ---------- interactive tilt via drag (rotate container) ---------- */
  let isDown=false, startX=0, startY=0, rotX=0, rotY=0;
  stage.addEventListener('pointerdown', e=>{ isDown=true; startX=e.clientX; startY=e.clientY; stage.setPointerCapture(e.pointerId); });
  stage.addEventListener('pointerup', e=>{ isDown=false; stage.releasePointerCapture(e.pointerId); });
  stage.addEventListener('pointermove', e=>{
    if(!isDown) return;
    const dx = (e.clientX - startX);
    const dy = (e.clientY - startY);
    rotY = dx * 0.03; rotX = -dy * 0.03;
    stage.style.transform = `perspective(900px) rotateX(${rotX}deg) rotateY(${rotY}deg)`;
  });

  /* ---------- messages (many short lines) ---------- */
  const messages = [
    "🌟 Cánh cửa BIT chính thức mở ra — bạn đã ở đây rồi!",
    "💌 Bạn không còn là 'ứng viên' nữa — bạn là BITer chính thức.",
    "🧡 Cảm ơn vì bạn đã dám tin và dám bắt đầu.",
    "🌈 Ở đây, chúng mình cùng cười, cùng làm, cùng lớn lên.",
    "✨ Mỗi ý tưởng của bạn đều có chỗ để nảy mầm.",
    "🔥 Chào mừng đến với gia đình BIT — Welcome home."
  ];
  const linesEl = document.getElementById('lines');

  function clearLines(){ linesEl.innerHTML=''; for(let m of messages){ const d=document.createElement('div'); d.className='line'; d.textContent = m; linesEl.appendChild(d);} }
  clearLines();

  /* reveal logic */
  const revealBtn = document.getElementById('revealBtn');
  const resetBtn = document.getElementById('resetBtn');
  let revealInProgress=false;
  function showLinesSequentially(){
    if(revealInProgress) return;
    revealInProgress=true;
    // confetti burst
    spawnConfetti(30);
    const nodes = Array.from(document.querySelectorAll('.line'));
    nodes.forEach((n,i)=>{
      setTimeout(()=>{ n.classList.add('show'); }, i*420);
    });
    // subtle pulse on title
    revealBtn.disabled=true;
    setTimeout(()=>{ revealInProgress=false; revealBtn.disabled=false; }, nodes.length*420 + 600);
  }

  revealBtn.addEventListener('click', showLinesSequentially);
  resetBtn.addEventListener('click', ()=>{
    document.querySelectorAll('.line').forEach(n=>n.classList.remove('show'));
  });

  /* ---------- simple confetti (DOM) ---------- */
  function spawnConfetti(n){
    for(let i=0;i<n;i++){
      const c = document.createElement('div');
      c.className='confetti';
      c.style.left = (50 + (Math.random()-0.5)*60) + '%';
      c.style.top = (-10 + Math.random()*10) + '%';
      c.style.background = `linear-gradient(180deg, rgba(${rnd(200,255)|0},${rnd(120,200)|0},${rnd(60,200)|0},1), rgba(255,255,255,0.06))`;
      c.style.transform = `translateY(0) rotate(${Math.random()*360}deg)`;
      document.body.appendChild(c);
      const dx = (Math.random()-0.5)*120;
      const dur = 1200 + Math.random()*900;
      c.animate([
        { transform:`translate(${dx}px,0) rotate(${Math.random()*360}deg)`, opacity:1 },
        { transform:`translate(${dx*1.2}px, ${window.innerHeight*0.7}px) rotate(${Math.random()*1080}deg)`, opacity:0.1 }
      ], { duration: dur, easing:'cubic-bezier(.2,.7,.2,1)' });
      setTimeout(()=>c.remove(), dur+80);
    }
  }

  /* ---------- double-tap / double-click creates heart ---------- */
  let lastTap = 0;
  stage.addEventListener('pointerup', (e)=>{
    const now = Date.now();
    if(now - lastTap < 400){
      createHeart(e.clientX, e.clientY);
    }
    lastTap = now;
  });
  function createHeart(x,y){
    const heart = document.createElement('div'); heart.className='heart'; heart.style.left = x + 'px'; heart.style.top = y + 'px';
    heart.innerHTML = `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor"><path d="M12 21s-7-4.5-9-7c-2-2.5-1-6 2-7 3-1 5 1 7 3 2-2 4-4 7-3 3 1 4.5 4.5 2 7-2 2.5-9 7-9 7z" fill="rgba(255,90,120,0.95)" stroke="rgba(255,20,90,0.9)"/></svg>`;
    document.body.appendChild(heart);
    requestAnimationFrame(()=>{ heart.style.opacity=1; heart.style.transform='translate(-50%,-50%) scale(1.15)'; });
    setTimeout(()=>{ heart.style.transform='translate(-50%,-50%) scale(0.8)'; heart.style.opacity='0'; }, 900);
    setTimeout(()=>heart.remove(), 1400);
  }

  /* ---------- accessibility: reveal on Enter key ---------- */
  document.addEventListener('keydown', e=>{ if(e.key==='Enter') showLinesSequentially(); });

  /* ---------- init small: show first line after load a bit ---------- */
  setTimeout(()=>{ document.querySelectorAll('.line')[0].classList.add('show'); }, 700);
  </script>
</body>
</html>
